#!/usr/bin/env python3
"""Run one Power Stone runtime scenario in Flycast and summarise its telemetry.

flycast_verify.py --flycast FLYCAST --gdi DISC.gdi --out DIR [--scenario battle|menus|boot|attract|port|lockstep|opening]
                  [--choice N] [--combat SECONDS] [--max SECONDS] [--shots] [--timeout SECONDS]

Copies tools/9-runtime/flycast_verify.lua next to the Flycast executable under a
unique name (Flycast loads LuaFileName from its own directory), starts Flycast on
the disc with that script, waits for the script to call flycast.emulator.exit(),
then removes the copied script.  The Flycast executable may be a Linux binary or,
from WSL, a Windows flycast.exe: paths are then converted with wslpath and passed
through WSLENV, and the disc and --out directory must be on a Windows drive.

A run that outlives --timeout, or a Flycast still running 20 s after the script
logged END, is killed; on Windows the process is found by the script name in its
command line, so other Flycast instances are left alone.

--shots enables rend.EmulateFramebuffer so rendered frames reach VRAM; the Lua
script dumps the displayed framebuffer at milestones and this tool converts the
dumps to PNG (out/screenshots/*.png) and reports how much of each is non-black.

Writes out/<scenario>.log (raw telemetry), out/<scenario>.json (summary).
Exit status: 0 = the scenario's checks passed, 1 = a check failed, 2 = bad input.
"""
import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import time
import zlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
LUA = HERE / 'flycast_verify.lua'
POWERSHELL = '/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe'
RETAIL_MAIN = 0x0C0615B0   # sys_main_loop
RETAIL_TABLE = 0x0C08C4CA  # g_obj_phase_handler_tab[0] (0c3383b8)
EXIT_GRACE = 20  # seconds between the END line and terminating a Flycast that has not exited


def windows_exe(path):
    return str(path).lower().endswith('.exe')


def winpath(path):
    return subprocess.run(['wslpath', '-w', str(path)], check=True, capture_output=True,
                          text=True).stdout.strip()


def windows_processes(tag):
    """PIDs of flycast.exe processes whose command line names our script."""
    cmd = ("Get-CimInstance Win32_Process -Filter \"Name='flycast.exe'\" | "
           "Where-Object { $_.CommandLine -like '*%s*' } | ForEach-Object { $_.ProcessId }" % tag)
    out = subprocess.run([POWERSHELL, '-NoProfile', '-Command', cmd], capture_output=True, text=True,
                         cwd='/mnt/c').stdout
    return [int(x) for x in out.split() if x.isdigit()]


def finished(log):
    """Has the script written its END line? A Windows drive can refuse a read while the log grows: then not yet."""
    try:
        with open(log, 'rb') as f:
            f.seek(max(0, os.path.getsize(log) - 4096))
            return b'\nEND ' in f.read()
    except OSError:
        return False


def kill_windows(tag):
    """Close our Flycast: first a normal close request, so it can write back
    emulated storage such as VMU images, then a forced kill after 10 s."""
    pids = windows_processes(tag)
    for pid in pids:
        subprocess.run(['/mnt/c/Windows/System32/taskkill.exe', '/PID', str(pid)],
                       capture_output=True, cwd='/mnt/c')
    for _ in range(10):
        if not windows_processes(tag):
            return pids
        time.sleep(1)
    for pid in windows_processes(tag):
        subprocess.run(['/mnt/c/Windows/System32/taskkill.exe', '/F', '/PID', str(pid)],
                       capture_output=True, cwd='/mnt/c')
    return pids


# Framebuffer dumps -----------------------------------------------------------

def fb_to_rgb(path):
    data = Path(path).read_bytes()
    header, body = data.split(b'\n', 1)
    fields = dict(kv.split('=') for kv in header.decode().split()[1:])
    ctrl = int(fields['ctrl'], 16)
    words, lines, nfields = int(fields['words']), int(fields['lines']), int(fields['fields'])
    depth = (ctrl >> 2) & 3
    bpp = (2, 2, 3, 4)[depth]
    width = words * 4 // bpp
    line_bytes = words * 4
    rows_by_field = [[body[(f * lines + y) * line_bytes:(f * lines + y + 1) * line_bytes]
                      for y in range(lines)] for f in range(nfields)]
    rows = []
    for y in range(lines):
        for f in range(nfields):
            rows.append(rows_by_field[f][y])
    out = []
    for raw in rows:
        line = bytearray()
        for x in range(width):
            if bpp == 2:
                v = raw[2 * x] | raw[2 * x + 1] << 8
                if depth == 0:
                    r, g, b = (v >> 10) & 31, (v >> 5) & 31, v & 31
                    line += bytes((r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2))
                else:
                    r, g, b = (v >> 11) & 31, (v >> 5) & 63, v & 31
                    line += bytes((r << 3 | r >> 2, g << 2 | g >> 4, b << 3 | b >> 2))
            else:
                p = raw[bpp * x:bpp * x + 3]
                line += bytes((p[2], p[1], p[0]))
        out.append(bytes(line))
    return width, len(rows), out, header.decode()


def write_png(path, width, height, rows):
    def chunk(kind, payload):
        return (struct.pack('>I', len(payload)) + kind + payload
                + struct.pack('>I', zlib.crc32(kind + payload) & 0xffffffff))
    raw = b''.join(b'\0' + r for r in rows)
    png = (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 2, 0, 0, 0))
           + chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))
    Path(path).write_bytes(png)


def convert_shots(shot_dir):
    results = []
    for fb in sorted(Path(shot_dir).glob('*.fb')):
        width, height, rows, header = fb_to_rgb(fb)
        png = fb.with_suffix('.png')
        write_png(png, width, height, rows)
        pixels = width * height
        lit = sum(1 for r in rows for i in range(0, len(r), 3) if r[i] | r[i + 1] | r[i + 2] > 16)
        colours = len({r[i:i + 3] for r in rows[::4] for i in range(0, len(r), 12)})
        results.append({'png': png.name, 'width': width, 'height': height,
                        'non_black_fraction': round(lit / pixels, 4), 'sampled_colours': colours,
                        'header': header})
        fb.unlink()
    return results


# Telemetry -------------------------------------------------------------------

def parse_log(path):
    samples, events, end = [], [], None
    for line in Path(path).read_text(errors='replace').splitlines():
        kind = line.split(' ', 1)[0]
        if kind in ('S', 'C', 'F'):
            samples.append(dict(kv.split('=', 1) for kv in line.split()[1:] if '=' in kv))
        elif kind == 'E':
            events.append(line[2:])
        elif kind == 'END':
            end = dict(kv.split('=', 1) for kv in line.split()[1:])
    return samples, events, end


def checks_for(scenario, samples, events, end, shots):
    scenes = []
    for s in samples:
        if not scenes or scenes[-1] != s['sc']:
            scenes.append(s['sc'])
    loops = [int(s['loops']) for s in samples]
    delta = int(end['delta']) if end else None
    checks = {
        'script_finished': end is not None,
        'no_lua_errors': not any('LUA_ERROR' in e for e in events),
        'main_loop_monotonic': loops == sorted(loops) and len(set(loops)) > 1,
        'no_stalls': end is not None and end['stalls'] == '0',
    }
    if end is not None and end.get('build') == 'gcc':   # the gcc port: its own code, retail data and BSS addresses
        checks['code_pointers_steady'] = len({(s['main'], s['table']) for s in samples}) == 1
    else:
        # the stub's sys_main_loop literal and a function-pointer table in the image, both moved by the same amount
        checks['image_pointers_moved_alike'] = delta is not None and all(
            int(s['main'], 16) == RETAIL_MAIN + delta and int(s['table'], 16) == RETAIL_TABLE + delta for s in samples)
    if scenario == 'battle':
        hp_min = [int(x) for x in end['hp_min'].split(',')] if end else []
        moved = [float(x) for x in end['moved'].split(',')] if end else []
        checks.update({
            'reached_title_select_match': all(x in scenes for x in ('2', '3', '12', '14')),
            'combat_seconds_ge_60': end is not None and int(end['combat_frames']) >= 3600,
            'full_hp_seen': any(s['hp'] == '240,240' for s in samples if s['sc'] == '14'),
            'real_damage': any(h < 240 for h in hp_min),
            'both_fighters_moved': len(moved) == 2 and all(m > 50 for m in moved),
            'object_pool_live_in_combat': end is not None and 0 < int(end['obj_combat_min'])
                                          <= int(end['obj_combat_max']) < 100,
            'aica_voices_keyed': end is not None and int(end['aica_on_max']) > 0,
            'sound_commands_posted': end is not None and int(end['snd_queue_moves']) > 0,
        })
    elif scenario == 'port':
        checks.update(port_checks(events, shots))
        checks['reached_every_step'] = end is not None and end['reason'] == 'port_done'
    elif scenario == 'lockstep':
        checks['combat_seconds_ge_60'] = end is not None and int(end['combat_frames']) >= 3600
    elif scenario == 'opening':
        checks['reached_every_frame'] = end is not None and end['reason'] == 'opening_done'
    elif scenario == 'boot':
        checks['reached_mode_menu'] = '3' in scenes and end is not None and end['reason'] == 'boot_done'
    elif scenario == 'attract':
        checks['attract_screens_ge_3'] = len({s['step'].split('.')[1] for s in samples if s['sc'] == '2'}) >= 3
    else:
        entered = [e for e in events if 'MENU entered' in e]
        left = [e for e in events if 'MENU left' in e]
        checks.update({
            'menus_entered_ge_2': len(entered) >= 2,
            'menus_left_cleanly': len(left) == len(entered) and entered != [],
        })
    if shots is not None:
        checks['screenshots_non_blank'] = bool(shots) and all(s['non_black_fraction'] > 0.02 for s in shots
                                                                  if 'port_fade' not in s['png'])
    return checks, scenes


def port_checks(events, shots):
    """The Dreamcast port's options, from what the game computed (dc/port/dc_port.c, PORTS.md)."""
    steps = {}
    for e in events:
        if ' PORT step=' in e:
            row = dict(kv.split('=', 1) for kv in e.split() if '=' in kv)
            steps[row['step']] = row
    narrow = steps.get('menu_4x3')
    if narrow is None:
        return {'port_steps_logged': False}

    def view(name, wide):
        """The step's projection is the boot view's: the same vertically; when wide, 4/3 as wide."""
        row = steps.get(name)
        if row is None or abs(float(row['scale_y']) - float(narrow['scale_y'])) > 1e-4:
            return False
        tan = [z / x for x, z in (map(float, r['side_plane'].split('/')) for r in (narrow, row))]
        return abs(abs(tan[1] / tan[0]) - (4 / 3 if wide else 1)) < 0.002

    wide = ('menu_16x9', 'select_16x9', 'stage_16x9', 'combat_16x9', 'combat_16x9_fps', 'combat_16x9_detail',
            'combat_held')
    return {
        'port_steps_logged': True,
        'boots_in_4x3': abs(float(narrow['scale_x']) - 0.5 * (1 + (4 / 3 * 0.37388) ** 2) ** 0.5 / (4 / 3 * 0.37388)) < 0.02,
        'widescreen_view_is_16x9': all(view(n, True) for n in wide),
        'wide_culling_margin_is_the_larger': all(float(steps[n]['margin']) >= float(steps[n]['scale_max']) - 1e-3
                                                 for n in wide if n in steps),
        'back_to_4x3': all(view(n, False) for n in ('combat_4x3_detail', 'combat_4x3', 'combat_back')),
        'combo_hidden_from_game': all(int(s['dpad_seen'], 16) == 0 for s in steps.values()),
        **({} if shots is None else {'fades_cover_the_frame': sorted(
            (s['png'].split('_', 1)[1], s['sampled_colours']) for s in shots if 'port_fade' in s['png'])
            == [('port_fade_16x9.png', 1), ('port_fade_4x3.png', 1)]}),
    }


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--flycast', default=os.environ.get('FLYCAST_EXE'), help='Flycast executable ($FLYCAST_EXE)')
    p.add_argument('--gdi', required=True, type=Path)
    p.add_argument('--out', required=True, type=Path)
    p.add_argument('--scenario', choices=('battle', 'menus', 'boot', 'attract', 'port', 'lockstep', 'opening'), default='battle')
    p.add_argument('--choice', type=int, default=0, help='battle: mode-menu entry (0 = the one-player game)')
    p.add_argument('--combat', type=int, default=60, help='seconds of live combat before exiting')
    p.add_argument('--max', type=int, default=600, help='emulated seconds before giving up')
    p.add_argument('--shots', action='store_true', help='dump framebuffer screenshots (EmulateFramebuffer)')
    p.add_argument('--timeout', type=int, default=900, help='wall-clock seconds before killing Flycast')
    p.add_argument('--name', help='run name for the log/summary files (default: scenario[_choice])')
    args = p.parse_args()
    if not args.flycast or not Path(args.flycast).is_file():
        p.error('--flycast (or $FLYCAST_EXE) must name the Flycast executable')
    if not args.gdi.is_file():
        p.error('--gdi must name a .gdi file')
    flycast = Path(args.flycast).resolve()
    name = args.name or (args.scenario + ('_%d' % args.choice if args.scenario == 'battle' else ''))
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    shot_dir = out / 'screenshots'
    if args.shots:
        shot_dir.mkdir(exist_ok=True)
    log = out / (name + '.log')
    if log.exists():
        log.unlink()

    tag = 'ps1_verify_%d_%d.lua' % (os.getpid(), int(time.time()))
    script = flycast.parent / tag
    shutil.copyfile(LUA, script)
    env = dict(os.environ)
    env.update({'PS1_VERIFY_LOG': str(log), 'PS1_VERIFY_SCENARIO': args.scenario,
                'PS1_VERIFY_CHOICE': str(args.choice), 'PS1_VERIFY_COMBAT': str(args.combat),
                'PS1_VERIFY_MAX': str(args.max)})
    if args.shots:
        env['PS1_VERIFY_SHOTS'] = str(shot_dir)
    is_win = windows_exe(flycast)
    gdi = str(args.gdi.resolve())
    if is_win:
        gdi = winpath(args.gdi.resolve())
        # Plain names pass as-is; /p converts the WSL paths to Windows paths.
        names = ['PS1_VERIFY_SCENARIO', 'PS1_VERIFY_CHOICE', 'PS1_VERIFY_COMBAT', 'PS1_VERIFY_MAX']
        paths = ['PS1_VERIFY_LOG'] + (['PS1_VERIFY_SHOTS'] if args.shots else [])
        env['WSLENV'] = ':'.join(names + [n + '/p' for n in paths])
    cmd = [str(flycast), '-config', 'config:LuaFileName=' + tag, '-config', 'config:rend.vsync=no']
    if args.shots:
        cmd += ['-config', 'config:rend.EmulateFramebuffer=yes']
    cmd.append(gdi)

    started = time.time()
    timed_out = exited_cleanly = False
    ended = proc = None
    try:
        with open(out / (name + '.stdout.txt'), 'w') as stdout:
            proc = subprocess.Popen(cmd, cwd=flycast.parent, env=env, stdout=stdout, stderr=subprocess.STDOUT)
            # The script logs END and then asks Flycast to exit; allow a grace
            # period for that before terminating the process ourselves.
            while proc.poll() is None:
                now = time.time()
                if ended is None and finished(log):
                    ended = now
                if now - started > args.timeout or (ended is not None and now - ended > EXIT_GRACE):
                    timed_out = ended is None
                    break
                time.sleep(2)
            exited_cleanly = proc.poll() is not None
    finally:
        killed = kill_windows(tag) if is_win else []
        if proc is not None and proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(10)
            except subprocess.TimeoutExpired:
                proc.kill()
        time.sleep(1)
        leftover = windows_processes(tag) if is_win else []
        script.unlink(missing_ok=True)
    wall = round(time.time() - started, 1)

    if not log.exists():
        print('no telemetry log: the Lua script did not run', file=sys.stderr)
        return 1
    shots = convert_shots(shot_dir) if args.shots else None
    samples, events, end = parse_log(log)
    checks, scenes = checks_for(args.scenario, samples, events, end, shots)
    checks['no_stray_flycast'] = not leftover
    summary = {'name': name, 'scenario': args.scenario, 'choice': args.choice, 'gdi': str(args.gdi),
               'command': cmd, 'wall_seconds': wall, 'timed_out': timed_out, 'exited_cleanly': exited_cleanly,
               'killed_pids': killed,
               'leftover_pids': leftover, 'end': end, 'scene_sequence': scenes,
               'first_sample': samples[0] if samples else None, 'last_sample': samples[-1] if samples else None,
               'events': events, 'screenshots': shots, 'checks': checks,
               'passed': all(checks.values())}
    (out / (name + '.json')).write_text(json.dumps(summary, indent=2) + '\n')
    for k, v in checks.items():
        print('%-28s %s' % (k, 'PASS' if v else 'FAIL'))
    print('summary: %s' % (out / (name + '.json')))
    return 0 if summary['passed'] else 1


if __name__ == '__main__':
    sys.exit(main())
