-- Power Stone (USA) runtime verification probe for Flycast (Lua 5.4+).
--
-- Drives the game from cold boot through the logos, title and mode menu into a live match (or the
-- option screens) with scripted pad input, and logs RAM telemetry once per second plus every state
-- change.  Driven by tools/9-runtime/flycast_verify.py; every setting comes from the environment, so
-- the script holds no paths:
--
--   PS1_VERIFY_LOG       telemetry log file (required)
--   PS1_VERIFY_SCENARIO  battle (default) | menus | boot (stop at the mode menu) | attract (no input) |
--                        port (battle, switching the Dreamcast port's options with L+R+D-pad on the way) |
--                        lockstep (battle with a fixed random seed and no input, for comparing two builds) |
--                        opening (dump runs of consecutive frames of the opening, for the same)
--   PS1_VERIFY_CHOICE    mode-menu cursor entry for "battle" (0 = the one-player game)
--   PS1_VERIFY_COMBAT    seconds of live combat to drive before exiting (60)
--   PS1_VERIFY_MAX       hard limit in seconds of emulated time (600)
--   PS1_VERIFY_SHOTS     directory for raw framebuffer dumps (optional; needs
--                        rend.EmulateFramebuffer=yes so frames reach VRAM)
--
-- Power Stone's BSS starts at the image's last byte, so the +0x20 build moves the BSS too.  The boot
-- stub does not move: its literal for sys_main_loop tells the builds apart, and DELTA (that literal
-- minus the retail one) is added to every image and BSS address below.  The Dreamcast gcc port
-- (dc/Makefile) keeps the retail data and BSS addresses (DELTA 0) but has a stub and code of its own.

local LOG = os.getenv("PS1_VERIFY_LOG")
local SCENARIO = os.getenv("PS1_VERIFY_SCENARIO") or "battle"
local CHOICE = tonumber(os.getenv("PS1_VERIFY_CHOICE") or "0")
local COMBAT_FRAMES = tonumber(os.getenv("PS1_VERIFY_COMBAT") or "60") * 60
local MAX_FRAMES = tonumber(os.getenv("PS1_VERIFY_MAX") or "600") * 60
local SHOTS = os.getenv("PS1_VERIFY_SHOTS")

-- Dreamcast controller bits as flycast.input takes them.
local BTN = { B = 0x0002, A = 0x0004, START = 0x0008, UP = 0x0010, DOWN = 0x0020,
              LEFT = 0x0040, RIGHT = 0x0080, Y = 0x0200, X = 0x0400 }

-- RAM map (docs/runtime-verification.md has the source of each address).  Fixed:
local STUB_MAIN      = 0x8C010074 -- boot stub literal: sys_main_loop
local RETAIL_MAIN    = 0x0C0615B0
local KAMUI_NAME     = 0x8C15AAA0 -- the string "KAMUI", behind the code in every build
local SND_RING       = 0xA0800400 -- AICA sound RAM command ring, 64 words; ARM7 clears consumed slots
local AICA_CHANNELS  = 0xA0700000 -- 64 channels x 0x80; word 0 bit 14 = KYONB (key on)
-- Moved by DELTA:
local STATE_TAB      = 0x8C3383B8 -- image: g_obj_phase_handler_tab[0], a function pointer in a table
local GAME_WORK      = 0x8C7F2EE0 -- g_game_work: +0 mode, +4.. step bytes, flow flags +0x23..+0x26, +0x13D
local GAME_STATE     = 0x8C7F302C -- g_game_state: +0/+1 fight phase, +0x25 stage
local FRAME_COUNTER  = 0x8C7F307C -- g_frame_counter: world ticks (reset with g_game_state)
local LOOP_COUNT     = 0x8C386838 -- main-loop pass counter (sys_main_loop)
local VSYNC_COUNT    = 0x8C386828 -- V-blank handler counter (sys_vsync_handler)
local MENU_WORK      = 0x8C7F4724 -- g_menu_option_work: +0..+5 steps, +0x14 cursor, +0x17 cursor moving
local PLAYERS        = 0x8C7E40C4 -- g_players[2], 0x72D0 bytes each: +4 character, +0x20 x/y/z,
local PLAYER_SIZE    = 0x72D0     --   +0x71BA state, +0x71D4 hp (s16, 240 = full, below 0 = KO)
local OBJ_HEADS      = 0x8C7E4070 -- g_obj_class_head[10]; Obj.next at +0x18
local OBJ_FREE       = 0x8C7E40C0 -- g_obj_free_list of the 100-node pool, linked through +0x14
local SND_QUEUE      = 0x8C7FD0E0 -- libsnd: next AICA command ring slot (0xA0800400..0x4FC)
local PAD0           = 0x8C361BF0 -- g_pad_state[0]: +8 buttons and directions as the game sees them
local FADE           = 0x8C7F31BC -- g_screen_fade_rgb: +0xD out/in, +0xF frames left
local RAND_SEED      = 0x8C346A50 -- g_rand_seed
local CULL_SCALES    = 0x8C346AB0 -- projection scales across, up, the larger (in units of the frame)
local SIDE_PLANE     = 0x8C7FCF28 -- the view's side plane (x, y, z)
local CULL_MARGIN    = 0x8C7FCF68 -- g_cf68: margin per unit of radius in the sphere tests
local VMU_SLOTS      = 0x8C361A60 -- g_vmu_port_slots[8], 0x28 bytes: +4 state, +8 status, +0x14 save, +0x20 free
local DELTA = nil
local BUILD = "shc"               -- "gcc" for the Dreamcast gcc port

local r8, r16, r32 = flycast.memory.read8, flycast.memory.read16, flycast.memory.read32

-- readTable32 returns a table keyed by absolute address.
local function read_words(addr, n)
  local t = flycast.memory.readTable32(addr, n)
  local out = {}
  for i = 1, n do out[i] = t[addr + 4 * (i - 1)] or 0 end
  return out
end

local logf = assert(io.open(LOG, "w"))
local function log(fmt, ...)
  logf:write(string.format(fmt, ...), "\n")
end

local function f32(bits) return string.unpack("<f", string.pack("<I4", bits)) end
local function s16(v) return v >= 0x8000 and v - 0x10000 or v end

local vb = 0

-- Find the build once the image is in RAM; until then nothing below may be read.
local function find_delta()
  local main = r32(STUB_MAIN)
  local d = main - RETAIL_MAIN
  if d < 0 or d > 0x100 or d % 4 ~= 0 then
    if r32(KAMUI_NAME) ~= 0x554D414B or r32(STATE_TAB) == 0 then return false end
    d, BUILD = 0, "gcc"
  end
  DELTA = d
  GAME_WORK, GAME_STATE, FRAME_COUNTER = GAME_WORK + d, GAME_STATE + d, FRAME_COUNTER + d
  LOOP_COUNT, VSYNC_COUNT, MENU_WORK = LOOP_COUNT + d, VSYNC_COUNT + d, MENU_WORK + d
  PLAYERS, OBJ_HEADS, OBJ_FREE = PLAYERS + d, OBJ_HEADS + d, OBJ_FREE + d
  SND_QUEUE, VMU_SLOTS, STATE_TAB = SND_QUEUE + d, VMU_SLOTS + d, STATE_TAB + d
  PAD0, FADE, CULL_SCALES, RAND_SEED = PAD0 + d, FADE + d, CULL_SCALES + d, RAND_SEED + d
  SIDE_PLANE, CULL_MARGIN = SIDE_PLANE + d, CULL_MARGIN + d
  log("E vb=%d IMAGE build=%s main=%08X delta=%d table=%08X", vb, BUILD, main, d, r32(STATE_TAB))
  return true
end

-- Buttons are pulses: press(mask, n) holds mask for n frames (default 4), and
-- apply_input() turns the wanted set into press/release edges once per frame.
local held, pulses = 0, {}
local function press(mask, frames)
  pulses[mask] = math.max(pulses[mask] or 0, frames or 4)
end
local function apply_input()
  local want = 0
  for mask, n in pairs(pulses) do
    if n > 0 then want = want | mask; pulses[mask] = n - 1 end
  end
  local up, down = held & ~want, want & ~held
  if up ~= 0 then flycast.input.releaseButtons(1, up) end
  if down ~= 0 then flycast.input.pressButtons(1, down) end
  held = want
end
local function release_all()
  pulses = {}
  apply_input()
end
-- The analog triggers: Flycast axes 5 (L) and 6 (R), 0..65535.
local function triggers(down)
  for _, axis in ipairs({ 5, 6 }) do flycast.input.setAxis(1, axis, down and 65535 or 0) end
end

-- Framebuffer dump: the PVR registers that describe the displayed frame, then
-- each field's lines read from the 32-bit VRAM area.  flycast_verify.py turns
-- the dump into a PNG.
local shots = 0
local function fbdump(tag)
  if not SHOTS then return end
  local ctrl, sof1, sof2 = r32(0xA05F8044), r32(0xA05F8050), r32(0xA05F8054)
  local size, spg = r32(0xA05F805C), r32(0xA05F80D0)
  local words = (size & 0x3FF) + 1
  local lines = ((size >> 10) & 0x3FF) + 1
  local modulus = (size >> 20) & 0x3FF
  local stride = (words + modulus - 1) * 4
  local interlaced = (spg & 0x10) ~= 0
  local name = string.format("%s/%02d_%s.fb", SHOTS, shots, tag)
  local f = io.open(name, "wb")
  if not f then log("E vb=%d shot_failed=%s", vb, tag) return end
  f:write(string.format("PS1FB ctrl=%08X sof1=%08X sof2=%08X size=%08X spg=%08X words=%d lines=%d fields=%d\n",
                        ctrl, sof1, sof2, size, spg, words, lines, interlaced and 2 or 1))
  local fields = interlaced and { sof1, sof2 } or { sof1 }
  for _, sof in ipairs(fields) do
    for y = 0, lines - 1 do
      local t = read_words(0xA5000000 + ((sof + y * stride) & 0x7FFFFF), words)
      local parts = {}
      for i = 1, words do parts[i] = string.pack("<I4", t[i]) end
      f:write(table.concat(parts))
    end
  end
  f:close()
  shots = shots + 1
  log("E vb=%d shot=%s ctrl=%08X sof1=%08X size=%08X spg=%08X", vb, tag, ctrl, sof1, size, spg)
end

local shot_done = {}
local function shot_once(tag)
  if not shot_done[tag] then
    shot_done[tag] = true
    fbdump(tag)
  end
end

-- Game state ----------------------------------------------------------------

-- Scene code, from the flags sys_main_loop_step (0c061724) tests, in its order:
-- 0 memory-card check, 1 boot screens, 4 extras mode, 2 logos / title / attract loop, 3 mode menu
-- and options, 10 + n the game itself, n = game_play_dispatch_state's state (0c0d4c40):
-- 1 opening, 2 character select, 3 stage select, 4 match, 5/6 game over, 7 new challenger, 8/9 ending.
local function scene_code()
  local g = GAME_WORK
  if r8(g + 0x13D) == 0 then return 0 end
  if r8(g + 0x25) ~= 0 then return 1 end
  if r8(g + 0x26) ~= 0 then return 4 end
  if r8(g + 0x23) ~= 0 then return 2 end
  if r8(g + 0x24) ~= 0 then return 3 end
  return 10 + r8(g + 4)
end

local function player(i)
  local p = PLAYERS + (i - 1) * PLAYER_SIZE
  return { hp = s16(r16(p + 0x71D4)), char = r8(p + 4), state = r8(p + 0x71BA), stones = r8(p + 0x7230),
           form = r8(p + 0x71F1), x = f32(r32(p + 0x20)), y = f32(r32(p + 0x24)), z = f32(r32(p + 0x28)) }
end

-- game_is_battle_active: the round is running (g_game_state bytes 0/1 = 3/0).
local function in_combat(scene)
  return scene == 14 and r8(GAME_STATE) == 3 and r8(GAME_STATE + 1) == 0
end

-- Telemetry -----------------------------------------------------------------

local stats = { combat = 0, stalls = 0, max_stall = 0, max_pause = 0, damage = {}, hp_min = { 240, 240 }, kos = { 0, 0 },
                obj_max = 0, obj_min = 100, snd_moves = 0, aica_max = 0, ring_max = 0, moved = { 0, 0 }, rounds = 0,
                states = {}, stages = {}, forms = 0, form_vb = {} }
local last_vs, last_loop, stall, pause = -1, -1, 0, 0
local last_pos, last_hp, last_q, was_combat = {}, {}, nil, false

local function object_scan()
  local live, counts = 0, {}
  for c = 0, 9 do
    local n, o = 0, r32(OBJ_HEADS + c * 4)
    while o ~= 0 and n < 200 do n = n + 1; o = r32(o + 0x18) end
    counts[#counts + 1] = n
    live = live + n
  end
  local free, o = 0, r32(OBJ_FREE)
  while o ~= 0 and free < 200 do free = free + 1; o = r32(o + 0x14) end
  return live, free, table.concat(counts, "/")
end

local function aica_scan()
  local on, pending = 0, 0
  for ch = 0, 63 do
    if (r32(AICA_CHANNELS + ch * 0x80) & 0x4000) ~= 0 then on = on + 1 end
  end
  local ring = read_words(SND_RING, 64)
  for i = 1, 64 do if ring[i] ~= 0 then pending = pending + 1 end end
  return on, pending
end

local function bytes(addr, n)
  local t = {}
  for i = 0, n - 1 do t[#t + 1] = r8(addr + i) end
  return table.concat(t, ".")
end

local function sample(tag)
  local scene = scene_code()
  local combat = in_combat(scene)
  local live, free, lists = object_scan()
  local on, pending = aica_scan()
  local p1, p2 = player(1), player(2)
  stats.aica_max, stats.ring_max = math.max(stats.aica_max, on), math.max(stats.ring_max, pending)
  if combat then
    stats.obj_max, stats.obj_min = math.max(stats.obj_max, live), math.min(stats.obj_min, live)
  end
  local cards = {}
  for i = 0, 1 do
    local c = VMU_SLOTS + i * 0x28
    cards[#cards + 1] = string.format("%d:%08X:%d:%d", r32(c + 4), r32(c + 8), r32(c + 0x14), r32(c + 0x20))
  end
  log("%s vb=%d main=%08X table=%08X sc=%d mode=%s step=%s fight=%s menu=%s cur=%d stage=%d loops=%d vsync=%d tick=%d " ..
      "chars=%d,%d hp=%d,%d st=%d,%d form=%d,%d stones=%d,%d pos=%.3f/%.3f/%.3f;%.3f/%.3f/%.3f objs=%d free=%d lists=%s " ..
      "sndq=%08X aica_on=%d ring=%d cards=%s combat=%d",
      tag, vb, r32(STUB_MAIN), r32(STATE_TAB), scene, bytes(GAME_WORK, 3), bytes(GAME_WORK + 4, 5), bytes(GAME_STATE, 4),
      bytes(MENU_WORK, 6), r8(MENU_WORK + 0x14), r8(GAME_STATE + 0x25), r32(LOOP_COUNT), r32(VSYNC_COUNT),
      r32(FRAME_COUNTER), p1.char, p2.char, p1.hp, p2.hp, p1.state, p2.state, p1.form, p2.form, p1.stones, p2.stones,
      p1.x, p1.y, p1.z, p2.x, p2.y, p2.z, live, free, lists, r32(SND_QUEUE), on, pending, table.concat(cards, ","),
      stats.combat)
end

local function watch(combat)
  -- Liveness.  The main loop stops for as long as a disc load takes; the V-blank handler never does.
  local vs, loop = r32(VSYNC_COUNT), r32(LOOP_COUNT)
  if loop == last_loop and loop ~= 0 then
    pause = pause + 1
    stats.max_pause = math.max(stats.max_pause, pause)
    if pause == 900 then stats.stalls = stats.stalls + 1; log("E vb=%d STALL main loop stopped for 900 frames", vb) end
  else
    pause = 0
  end
  if vs == last_vs and loop == last_loop and loop ~= 0 then
    stall = stall + 1
    stats.max_stall = math.max(stats.max_stall, stall)
    if stall == 120 then stats.stalls = stats.stalls + 1; log("E vb=%d STALL loop and V-blank counters frozen", vb) end
  else
    stall = 0
  end
  last_vs, last_loop = vs, loop
  if combat then
    if not was_combat then
      stats.rounds = stats.rounds + 1
      stats.stages[r8(GAME_STATE + 0x25)] = true
      log("E vb=%d ROUND %d stage=%d chars=%d,%d hp=%d,%d", vb, stats.rounds, r8(GAME_STATE + 0x25),
          player(1).char, player(2).char, player(1).hp, player(2).hp)
    end
    for i = 1, 2 do
      local p = player(i)
      stats.states[p.state] = true
      stats.hp_min[i] = math.min(stats.hp_min[i], p.hp)
      if p.hp < 240 and not stats.damage[i] then
        stats.damage[i] = vb
        log("E vb=%d DAMAGE P%d hp=%d", vb, i, p.hp)
      end
      -- The form byte flickers during the change; count one per 600 frames.
      if p.form ~= 0 and vb - (stats.form_vb[i] or -600) >= 600 then
        stats.forms = stats.forms + 1
        log("E vb=%d POWER_CHANGE P%d", vb, i)
      end
      if p.form ~= 0 then stats.form_vb[i] = vb end
      local q = last_hp[i]
      if q then
        local d = math.abs(p.x - q.x) + math.abs(p.z - q.z)
        if d < 200 then stats.moved[i] = stats.moved[i] + d end
      end
      last_hp[i] = p
    end
  else
    if was_combat then
      local p1, p2 = player(1), player(2)
      if p1.hp < 0 then stats.kos[1] = stats.kos[1] + 1 end
      if p2.hp < 0 then stats.kos[2] = stats.kos[2] + 1 end
      log("E vb=%d ROUND_END hp=%d,%d fight=%s", vb, p1.hp, p2.hp, bytes(GAME_STATE, 4))
    end
    last_hp = {}
  end
  was_combat = combat
  local q = r32(SND_QUEUE)
  if last_q and q ~= last_q then stats.snd_moves = stats.snd_moves + 1 end
  last_q = q
end

local done, exiting = false, false
local function finish(reason)
  if done then return end
  done = true
  release_all()
  sample("F")
  local dmg, states, stages = {}, 0, {}
  for i = 1, 2 do dmg[i] = stats.damage[i] and tostring(stats.damage[i]) or "-" end
  for _ in pairs(stats.states) do states = states + 1 end
  for k in pairs(stats.stages) do stages[#stages + 1] = k end
  table.sort(stages)
  log("END reason=%s vb=%d build=%s delta=%d combat_frames=%d rounds=%d stages=%s stalls=%d max_stall=%d max_loop_pause=%d " ..
      "damage_vb=%s hp_min=%d,%d kos=%d,%d moved=%.0f,%.0f fighter_states=%d power_changes=%d obj_combat_max=%d " ..
      "obj_combat_min=%d snd_queue_moves=%d aica_on_max=%d ring_pending_max=%d shots=%d",
      reason, vb, BUILD, DELTA or -1, stats.combat, stats.rounds, #stages > 0 and table.concat(stages, "/") or "-", stats.stalls,
      stats.max_stall, stats.max_pause, table.concat(dmg, ","), stats.hp_min[1], stats.hp_min[2], stats.kos[1],
      stats.kos[2], stats.moved[1], stats.moved[2], states, stats.forms, stats.obj_max, stats.obj_min, stats.snd_moves,
      stats.aica_max, stats.ring_max, shots)
  logf:close()
end

-- Input scripts -------------------------------------------------------------

-- Frames spent in the current screen, so it can fade in before input or a screenshot.
local state_key, state_frames = "", 0

-- Attract loop: step byte 1 names the screen (1 CAPCOM logo, 2 opening, 3 title, 4 URLs, 5 ADX logo).  Leave
-- the CAPCOM logo and the first 1000 frames of the opening alone, for their screenshots.
local function hold_attract()
  local screen = r8(GAME_WORK + 5)
  return screen ~= 2 or state_frames < 1000
end

-- Mode menu: MENU_WORK +1 is 1 on the title ("press start"), 3 on the list; +0x17 is set while the cursor moves.
local function drive_mode_menu(target, phase)
  local m = MENU_WORK
  local page = r8(m + 1)
  if page == 1 then
    if state_frames > 120 and phase % 30 == 0 then press(BTN.START) end
    return false
  end
  if page ~= 3 or r8(m + 2) ~= 1 or state_frames < 150 then return false end
  if r8(m + 0x17) ~= 0 then return false end
  if r8(m + 0x14) ~= target then
    if phase % 15 == 0 then press(BTN.DOWN) end
    return false
  end
  if phase % 20 == 0 then press(BTN.A) end
  return true
end

local fight = { BTN.RIGHT, BTN.UP, BTN.LEFT, BTN.DOWN }
local function drive_combat()
  local cycle = (vb // 90) % 4 + 1
  local t = vb % 90
  if t < 70 then press(fight[cycle], 1) end
  if t % 10 == 3 then press(BTN.X) end
  if t == 40 then press(BTN.Y) end
  if t == 75 then press(BTN.A) end
  if t == 85 then press(BTN.B) end
end

-- Option screens: visit each mode-menu entry in turn, photograph it, back out with START or B.
-- Entry 1 (two players) needs a second pad and entry 3 stays hidden until it is unlocked.
local MENU_VISITS = { 2, 4, 5 }
local menu = { idx = 1, state = "nav", t = 0 }
local function drive_menus(phase)
  local target = MENU_VISITS[menu.idx]
  if not target then finish("menus_done") return end
  local page = r8(MENU_WORK + 1)
  if menu.state == "nav" then
    drive_mode_menu(target, phase)
    if page == 4 then
      menu.state, menu.t = "inside", vb
      log("E vb=%d MENU entered cursor=%d", vb, r8(MENU_WORK + 0x14))
    end
  elseif menu.state == "inside" then
    local t = vb - menu.t
    if t == 240 then shot_once("menu_" .. target) end
    if t > 60 and t < 200 and t % 40 == 0 then press(BTN.DOWN) end
    if t > 60 and t < 200 and t % 40 == 20 then press(BTN.UP) end
    if t >= 300 then menu.state, menu.t = "leave", vb end
  else
    if page == 3 then
      log("E vb=%d MENU left entry=%d after %d frames", vb, target, vb - menu.t)
      menu.idx, menu.state = menu.idx + 1, "nav"
    elseif vb - menu.t > 1800 then
      log("E vb=%d MENU entry=%d could not leave", vb, target)
      finish("menu_stuck")
    elseif phase == 0 then
      press(BTN.START) -- the option screen's exit
    elseif phase == 30 then
      press(BTN.B)     -- the other screens'
    end
  end
end

-- The Dreamcast port's options (dc/port/dc_port.c). Each step taps a direction with both triggers held, or
-- just waits, then records the projection the game is using and what the game saw of the D-pad, and dumps the
-- frame. `at` is how far the run must have got.
local PORT_STEPS = {
  { at = "menu",   tag = "menu_4x3" },
  { at = "menu",   tag = "menu_16x9", tap = BTN.RIGHT },
  { at = "select", tag = "select_16x9" },
  { at = "stage",  tag = "stage_16x9" },
  { at = "combat", tag = "combat_16x9" },
  { at = "combat", tag = "combat_16x9_fps", tap = BTN.UP },
  { at = "combat", tag = "combat_16x9_detail", tap = BTN.UP },
  { at = "combat", tag = "combat_4x3_detail", tap = BTN.RIGHT },
  { at = "combat", tag = "combat_4x3", tap = BTN.UP },
  { at = "combat", tag = "combat_held", tap = BTN.RIGHT, hold = 90 },  -- one switch however long it is held
  { at = "combat", tag = "fade_16x9", fade = true },
  { at = "combat", tag = "combat_back", tap = BTN.RIGHT },
  { at = "combat", tag = "fade_4x3", fade = true },
}
local port = { step = 1, t = 0, seen = 0 }
-- What ui_fade_start(-1, 0, 1, 15) stores: fade out to white in 15 frames and stay. counter = 0 ends it.
local function start_fade(frames)
  flycast.memory.write32(FADE + 0x0C, (frames << 24) | (15 << 16) | (1 << 8))
  flycast.memory.write32(FADE + 0x10, 0xFFFFFFFF)
end
-- Returns true while a step is running, so the caller leaves the pad alone.
local function drive_port(where)
  local s = PORT_STEPS[port.step]
  if not s or s.at ~= where then return false end
  port.t = port.t + 1
  local t, hold = port.t, s.hold or 6
  if s.fade and t == 1 then start_fade(15) end
  if s.fade and t == 70 + hold then start_fade(0) end
  if s.tap then
    if t == 1 then triggers(true) end
    if t == 12 then press(s.tap, hold) end
    if t >= 12 and t <= 12 + hold then port.seen = port.seen | (r16(PAD0 + 8) & 0xF0) end
    if t == 24 + hold then triggers(false) end
  end
  if t == 70 + hold then
    fbdump("port_" .. s.tag)
    log("E vb=%d PORT step=%s scale_x=%.5f scale_y=%.5f scale_max=%.5f margin=%.5f side_plane=%.5f/%.5f dpad_seen=%04X",
        vb, s.tag, f32(r32(CULL_SCALES)), f32(r32(CULL_SCALES + 4)), f32(r32(CULL_SCALES + 8)),
        f32(r32(CULL_MARGIN)), f32(r32(SIDE_PLANE)), f32(r32(SIDE_PLANE + 8)), port.seen)
    port.step, port.t, port.seen = port.step + 1, 0, 0
  end
  return true
end

-- Two builds reach a match a few frames apart, with different random numbers behind them. From here on nothing
-- may differ: at tick 240 of each round (before anyone moves) both get the same seed and frame count. Nobody touches the pad: the
-- game reads it at V-blank, so a press can land one tick apart in two builds. The CPU's fighter does the fighting.
local lock = { tick = -1 }
local function lockstep()
  local t = r32(FRAME_COUNTER)
  if t == lock.tick then return end
  lock.tick = t
  if t == 240 then
    flycast.memory.write32(RAND_SEED, 0x1234567)
    flycast.memory.write32(GAME_WORK + 0x134, 0)      -- frames since boot: blinking text and effects follow it
  end
  if t % 600 >= 300 and t % 600 < 304 then fbdump(string.format("lockstep_%d_%04d", stats.rounds, t)) end
  if t >= 240 and t % 10 == 0 then
    local bits = {}
    for i = 0, 1 do
      local p = PLAYERS + i * PLAYER_SIZE
      for _, o in ipairs({ 0x20, 0x24, 0x28 }) do bits[#bits + 1] = string.format("%08X", r32(p + o)) end
    end
    local p1, p2 = player(1), player(2)
    local _, _, lists = object_scan()
    log("L round=%d tick=%d seed=%08X stage=%d chars=%d,%d hp=%d,%d st=%d,%d form=%d,%d stones=%d,%d pos=%s lists=%s",
        stats.rounds, t, r32(RAND_SEED), r8(GAME_STATE + 0x25), p1.char, p2.char, p1.hp, p2.hp, p1.state, p2.state,
        p1.form, p2.form, p1.stones, p2.stones, table.concat(bits, "/"), lists)
  end
end

-- Consecutive frames: a build that runs a frame early or late still shows the same pictures.
local OPENING = { { 1, 240, 243 }, { 2, 476, 482 }, { 2, 697, 703 }, { 2, 1500, 1505 } }     -- screen, first, last
local function drive_opening()
  local screen = r8(GAME_WORK + 5)
  for _, s in ipairs(OPENING) do
    if screen == s[1] and state_frames >= s[2] and state_frames <= s[3] then
      fbdump(string.format("opening_%d_%04d", screen, state_frames))
    end
  end
  if screen == 2 and state_frames > 1510 then finish("opening_done") end
end

local last_sig = ""
local function tick()
  vb = vb + 1
  if vb >= MAX_FRAMES then finish("max_frames") return end
  if not DELTA and not find_delta() then return end
  local scene = scene_code()
  local combat = in_combat(scene)
  if combat then stats.combat = stats.combat + 1 end
  watch(combat)
  local key = string.format("%d/%s/%s", scene, scene == 3 and bytes(MENU_WORK, 2) or bytes(GAME_WORK + 4, 2),
                            scene == 14 and bytes(GAME_STATE, 2) or "-")
  if key ~= state_key then state_key, state_frames = key, 0 else state_frames = state_frames + 1 end
  if key ~= last_sig then
    last_sig = key
    sample("C")
  elseif vb % 60 == 0 then
    sample("S")
  end

  if SCENARIO == "opening" then
    if scene == 2 then drive_opening() end
    return
  end

  -- Screenshot milestones.
  if scene == 2 and not shot_done["attract_" .. r8(GAME_WORK + 5) .. "_1800"] then
    for _, f in ipairs({ 240, 480, 700, 1800 }) do
      -- The opening fades in slowly: it is still black at frame 240.
      if state_frames == f and (f > 240 or r8(GAME_WORK + 5) == 1) then
        shot_once(string.format("attract_%d_%d", r8(GAME_WORK + 5), f))
      end
    end
  end
  if scene == 3 and r8(MENU_WORK + 1) == 1 and state_frames == 150 then shot_once("title") end
  if scene == 3 and r8(MENU_WORK + 1) == 3 and state_frames == 120 then shot_once("mode_menu") end
  if scene == 11 and state_frames == 90 then shot_once("opening") end
  if scene == 12 and state_frames == 150 then shot_once("character_select") end
  if scene == 13 and state_frames == 60 then shot_once("stage_select") end
  if combat and (stats.combat == 300 or stats.combat == 900 or stats.combat % 1800 == 0) then
    shot_once("match_" .. stats.combat)
  end

  local phase = vb % 60
  if SCENARIO == "attract" or scene == 0 or scene == 1 then return end
  if scene == 2 then
    if not hold_attract() and phase == 2 then press(BTN.START) end
    return
  end
  if SCENARIO == "boot" then
    if shot_done.mode_menu and state_frames > 150 then finish("boot_done") return end
    if scene == 3 then drive_mode_menu(-1, 1) if r8(MENU_WORK + 1) == 1 and state_frames > 160 and phase == 30 then press(BTN.START) end end
    return
  end
  if SCENARIO == "menus" then
    if scene == 3 then drive_menus(phase) end
    return
  end
  if SCENARIO == "port" then
    if combat and stats.combat > 600 and not PORT_STEPS[port.step] then finish("port_done") return end
    if scene == 3 and r8(MENU_WORK + 1) == 3 and state_frames > 150 and drive_port("menu") then return end
    if scene == 12 and state_frames > 150 and drive_port("select") then return end
    if scene == 13 and state_frames > 60 and drive_port("stage") then return end
    if combat and stats.combat > 300 and drive_port("combat") then return end
  elseif stats.combat >= COMBAT_FRAMES then
    finish("combat_done")
    return
  end
  if SCENARIO == "lockstep" and scene == 14 then
    if state_frames > 5 or combat then lockstep() end
    if not combat and state_frames > 600 and phase == 2 then press(BTN.START) end
  elseif combat then
    drive_combat()
  elseif scene == 3 then
    drive_mode_menu(CHOICE, phase)
  elseif scene == 12 or scene == 13 then
    if state_frames > 200 and (phase == 10 or phase == 40) then press(BTN.A) end
  else
    if state_frames > 120 then
      if phase == 2 then press(BTN.START) elseif phase == 30 then press(BTN.A) end
    end
  end
end

log("BEGIN scenario=%s choice=%d combat=%d max=%d shots=%s lua=%s", SCENARIO, CHOICE, COMBAT_FRAMES // 60,
    MAX_FRAMES // 60, SHOTS and "yes" or "no", _VERSION)

flycast_callbacks = {
  start = function() log("E vb=%d start", vb) end,
  vblank = function()
    if done then
      -- Exit from the frame after the log is closed, outside the tick's pcall.
      if not exiting then exiting = true; flycast.emulator.exit() end
      return
    end
    local ok, err = pcall(tick)
    if not ok then log("E vb=%d LUA_ERROR %s", vb, tostring(err)) end
    if not done then
      apply_input()
      if vb % 60 == 0 then logf:flush() end
    end
  end,
}
