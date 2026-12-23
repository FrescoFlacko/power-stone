# Ports

The matching build reproduces the retail executable with Hitachi's compiler. The same C also builds a port:

| Port | Runs on | Compiler | Where |
|---|---|---|---|
| [Dreamcast GCC port](#dreamcast-gcc-port) | Dreamcast emulators; meant for the console too, not tested on one here | `sh-elf-gcc` 16.2.0 + SH4ZAM | [`dc/`](dc) |

It doesn't change the matching build. Port code in `src/` sits behind `#ifdef PS1_DC_PORT`, which only `dc/Makefile` defines, so SHC never sees it and `make` still ends in `MATCH`.

## Dreamcast GCC port

All 841 C units compile with open-source tools and link around the parts of your executable that have no C. The result has the retail size and boots from a copy of your disc.

```sh
make setup GDI="path/to/your disc.gdi"      # once: read your disc
make dc-toolchain                           # once: build sh-elf-gcc and fetch SH4ZAM (TOOLCHAIN.md)
make dc                                     # build/dc/1ST_READ.BIN
make dc-disc GDI="path/to/your disc.gdi"    # build/dc/disc/: your disc with that executable on it
FLYCAST_EXE=/path/to/flycast make dc-verify GDI="path/to/your disc.gdi"   # boot it and compare it with your disc
```

`make dc-disc` only reads your disc and writes a complete copy. Never share that copy: it contains the game.

[docs/dc-gcc-port.md](docs/dc-gcc-port.md) explains how the port is put together.

### Controls

Hold both triggers and tap the D-pad on controller 1. It works anywhere in the game, menus included.

| Hold | Tap | What it does |
|---|---|---|
| `L` + `R` | D-pad Right | Switches between 4:3 and 16:9 |
| `L` + `R` | D-pad Up | Steps the frame meter: off, FPS, detailed |

Every boot starts at 4:3 with the meter off, which is the retail picture. A tap counts once, however long you hold it. The game doesn't see that D-pad press until you let go, but it does see the triggers. A direction you were already holding when you pulled the triggers, or a diagonal, does nothing, so running and attacking don't set it off.

### 16:9

The camera sees a third more of the stage, split between left and right. Nothing is stretched and nothing is cut off at the top or bottom.

The Dreamcast still outputs 640×480. The wider picture is squeezed into that frame, and your display has to widen it again:

- **TV or monitor:** choose its 16:9, "Full" or "Wide" mode.
- **Flycast:** set *Settings > Video > Horizontal Stretching* to 133%. Leave Flycast's own *Widescreen* option off, because it widens the view a second time.

| Part of the picture | At 16:9 |
|---|---|
| Stage, fighters, items, effects | Wider view. Culling follows it, so objects don't pop in at the edges |
| Health bars, portraits, text, menus | Same shapes as at 4:3, kept in the middle 4:3 area |
| Fades | Cover the whole picture |

The hooks are short, and [`dc/port/dc_port.c`](dc/port/dc_port.c) lists them all. The main one multiplies the aspect ratio in the game's perspective call; the projection matrix, the frustum planes and the culling scales follow from it.

### Frame meter

```text
 60.0 FPS  16.7 MS  CPU   5.2 MS
FIGHTERS 2  OBJECTS 13  FX 27  16:9
```

The first setting shows only the frame rate and frame time. Readings are averages over 16 frames.

| Reading | What it is |
|---|---|
| `FPS`, `MS` | Time from one game frame to the next, from the SH-4's timer (TMU0) |
| `CPU` | The part of it the game spent working, before it waits for the display |
| `FIGHTERS` | Fighters on stage |
| `OBJECTS` | Objects in the game's lists 1 to 4 |
| `FX` | Objects in the effect lists, 5 and 6 |

It is drawn with the game's debug font over a dark strip. Emulators don't model the SH-4's timing exactly, so read `CPU` on a console if the number matters.

### What has been tested

`make dc-verify` plays the disc in Flycast 2.7 and compares it with your own ([TESTING.md](TESTING.md#in-flycast)). With both options off:

- a match from the same random seed runs like the retail one: position bits, health and states of both fighters, the object lists and the random numbers are equal at all 436 sampled ticks (about 4,400 ticks), and all 32 sampled frames are pixel-identical;
- the 21 sampled frames of the opening are pixel-identical. The port shows most of them one frame earlier or later than the disc.

With the options on, it checks the projection the game computed at each step, that the game never saw the combo's D-pad press, and that fades cover the frame.

The port has not been tested on a console here. Sums of three or more terms can still differ from retail in the last bit, though none did in these runs ([docs/dc-gcc-port.md](docs/dc-gcc-port.md#floating-point)).
