# Engine

How Power Stone's executable works, as the C in [`src/`](src) shows it. Names are symbols in [`functions.txt`](functions.txt) or [`symbols.txt`](symbols.txt). The game's own code is in [`src/game/`](src/game). The libraries it links are in [`src/lib/`](src/lib): the Katana SDK (Shinobi, Kamui), the NAOMI-style `nl` 3D library, CRI ADX and the C runtime.

`FUN_<address>` and `data_<address>` are things nobody has named yet. Struct fields called `f<offset>` are read by the code, but their meaning is open. The evidence behind the names is in [`docs/modules.md`](docs/modules.md) and [`docs/structs.md`](docs/structs.md).

## Memory map

The disc loads `1ST_READ.BIN` (3,414,344 bytes) at `0x8C010000`. The repo writes the same address as `0x0C010000` ([`BASE`](BASE)). Both name the same 16 MB of main RAM.

| Address | What |
|---|---|
| `0x0C010000` to `0x0C351948` | The executable: boot stub, code with its literal pools, data tables |
| `0x0C351948` to `0x0C857E40` | BSS. The startup code clears it |
| `0x0C361BF0` | `g_pad_state`: the pads as the library reports them |
| `0x0C366F40` | `g_ai_slots`: one CPU-fighter record per player, `0x254` bytes each |
| `0x0C664B50` | `g_pl_motion_data`: motion data, `0xB5EC8` bytes per player slot |
| `0x0C7D0980` | `g_obj_pool`: 100 game objects of `0x31C` bytes |
| `0x0C7E4070`, `0x0C7E4098` | `g_obj_class_head`, `g_obj_class_tail`: the ten object lists |
| `0x0C7E40C4` | `g_players[2]`: the two fighters, `0x72D0` bytes each |
| `0x0C7F2664` | `g_item_state`: the item director |
| `0x0C7F29F8` | `g_cam_records[2]`: the cameras, `0x1FC` bytes each |
| `0x0C7F2EE0` | `g_game_work`: the scene machine and the settings |
| `0x0C7F302C` | `g_game_state`: the running match |
| `0x0C7F4750` | `g_save_options`: options and unlocks kept on the VMU |
| `0x0CA00000`, `0x0CC00000` | Work buffers of the file loader: packed and unpacked |
| `0x0CE00000` | The vertex buffer handed to the renderer |

Everything up to the end of BSS can move: [`docs/shift-relocatability.md`](docs/shift-relocatability.md) shows the image linked at `+0x20` and `+0x40`.

## Startup and the main loop

[`sys_main_loop`](src/game/system/system_boot_main.c) is the game's `main`. It runs once:

1. It masks interrupts, sets the exception stack and calls `syHwInit`.
2. `sys_set_boot_state` turns the video standard into a display mode (`g_game_work.boot_state`): 0 for standard 1, 19 for standard 2, otherwise 9.
3. It sets up a 512 KiB heap (`syMallocInit`), then calls `syHwInit2`.
4. `sys_init_all` brings up the rest:
   - pads (`pdInitPeripheral`)
   - the GD-ROM file system (`gdFsInit`). After more than 256 failed tries, or error -23 or -33, it exits to the BIOS
   - the clock and the console's sound mode (`syCfgGetSoundMode`)
   - ADX sound (`ADXT_Init`)
   - the renderer: vertex buffer, texture and sprite tables, matrix stacks, fog and the default projection, `nlPerspective(7464, 1.3333333f, 0.3f, 12000.0f)`

Then it loops until `g_game_work.running` is cleared:

```c
do {
    ...
    sys_main_loop_step();
    ...
    gfx_flip_frame_buffer();
    ...
} while (g_game_work.running);
sys_shutdown_all();
```

With video standard 2, every fifth frame runs `sys_main_loop_step` twice, and the first of the two isn't drawn (`draw_frame_should_skip`). The game speed therefore stays the same on a 50 Hz display. The vertical-blank handler, `sys_vsync_handler`, counts frames and runs `ADXT_ExecServer`.

### Scenes

`sys_main_loop_step` polls the pads (`pad_poll_all`, `game_pad_update`), then runs one scene. Flags in `g_game_work` choose it, in this order:

| Flag | Scene | Function |
|---|---|---|
| `card_check_done` clear | Memory card check at boot | [`vmu_check_task`](src/game/vmu/vmu_save.c) |
| `boot_active` | Boot screens | [`boot_screens_update`](src/game/demo/boot_warning.c) |
| `card_screen_active` | Memory card screen | [`vmu_autosave_scene_update`](src/game/flow/screen_mode_3.c) |
| `attract_active` | Attract loop: demo fight and rankings | [`attract_mode_update`](src/game/demo/attract_rankings.c) |
| `menu_active` | Mode menu with the options | [`menu_option_scene_update`](src/game/menu/option_menu.c) |
| none | The game | [`game_play_step`](src/game/flow/game_play.c) |

Every scene except the boot screens checks for a reset: Start pressed while A, B, X and Y are held on pad 1 or 2, or a change of the disc drive's state (`sys_poll_disc_tray`). From the game it goes back to the mode menu. From the memory card check, the memory card screen and the attract loop it ends the main loop.

### The game

`game_play_step` handles the pause menu and a pad being pulled out, calls `game_play_dispatch_state`, updates the camera matrices and draws the frame (`game_draw_frame`). The byte at `0x0C7F2EE4` selects the state:

| State | What |
|---:|---|
| 0 | Reset |
| 1 | First menu scene (`menu_scene1_update`) |
| 2 | Character select (`menu_player_select_scene_update`) |
| 3 | Stage select (`menu_stage_select_scene_update`) |
| 4 | The match (`game_frame_update`) |
| 5 | Goes on to state 6 |
| 6, 7 | Game over (`game_play_start_game_over`, `game_play_game_over_update`) |
| 8, 9 | The ending (`ending_main`, `ending_scene_main`) |

Each scene loads its files through [`res_switch_scene(n)`](src/game/resource/resource_groups.c), `n` from 0 to 15. It releases the asset groups the new scene doesn't need and loads the ones it does.

### A match

[`game_frame_update`](src/game/flow/game_mode_frame.c) runs one frame of a match. It calls `g_tab_game_mode_handlers[g_game_state.mode[0]]`, then updates the world.

| `mode[0]` | Phase |
|---:|---|
| 0 | Match setup: fighter records, stage music, rounds to win, clock |
| 1 | Fighter introductions, one after the other; Start skips them |
| 2 | Round setup and the round call |
| 3 | The fight. The clock counts down, and the phase ends when it runs out or a fighter's `hp` goes below 0 |
| 4 | The round call-out after the last blow |
| 5 | Result of the round: next round, or the end of the match |
| 6 to 9 | Leaving the match. Mode 8 switches to game state 6 |

The clock is `g_game_state.clock` in seconds plus a frame counter that reloads with 60. `g_game_state.rounds` is the number of rounds to win.

The world updates in a fixed order:

1. Both fighters: `game_update_fighters`
2. The item director: `item_director_tick`
3. Object classes 2 (items and stage objects), 3, 4 and 1
4. The fighters' matrices (`pl_build_model_matrix`) and the objects' matrices
5. Collision: `hit_world_step`, then the matrices again, now with the corrected positions
6. Classes 5 and 7 (effects), then 6 (delayed sounds)

When `g_game_state.world_mode` is 2 (`WORLD_FIGHTERS_ONLY`), only the fighters and one kind of class 3 object move, and everything else stands still.

## Objects

[`include/ps1_object.h`](include/ps1_object.h) has the types, and [`obj_pool_lists.c`](src/game/actor/object/obj_pool_lists.c) has the manager. Items, stage objects, projectiles and effects are all `GameObject`s from one pool of 100.

```c
GameObject *obj_create(int cls, int where, int count, int type);
```

`obj_create` takes an object from the pool and links it at the head (`where` 0) or tail (1) of the list of its class. It gives the object `count` drawable parts from the part pool `type`. When no object or part is left, it returns 0.

The caller sets the position, the models (`obj_part_set_model`) and `update`. From then on `obj_tick_class(cls)` calls `update` once a frame:

- Most updates are state machines on `state` and `sub`, with a countdown in `timer`.
- `owner` points to the fighter an object belongs to.
- `obj_destroy` ends an object and gives its parts back.

| Class | What it holds |
|---:|---|
| 1 | Effects, many of them bound to a fighter |
| 2 | Items and stage objects |
| 3 | Shots fired by items, scattered gems |
| 4 | Second objects of the stage gimmicks |
| 5 | Effects, menu parts, screen texts |
| 6 | Objects that act later, such as `snd_spawn_delayed_sound` |

## Fighters

A [`Fighter`](include/ps1_fighter.h) starts with the same `0x31C` bytes as a game object, so object functions accept it. After that come the buttons (`+0x2DC`), the joints for both power forms (`+0x300`), the motion state (`+0x7110`) and the fight state (`+0x71BA`).

Character ids: 0 Falcon, 1 Ryoma, 2 Wang-Tang, 3 Jack, 4 Gunrock, 5 Garuda, 6 Ayame, 7 Rouge, 8 Kraken, 9 and 10 Valgas in his two forms.

[`game_update_fighters`](src/game/actor/fighter_round.c) runs once a frame:

1. It works out the distance between the fighters.
2. For each fighter it takes the buttons from the pad, with the key configuration applied. A fighter with `cpu_controlled` set gets them from the AI instead.
3. It calls `pl_update_frame` for each fighter. The order alternates every frame, so neither player has an advantage.

### States

`state_id` is one of 43 states: standing, walking, attacking, being hit, throwing, carrying an object and so on.

- [`pl_change_state(f, state, sub)`](src/game/actor/state/state_change.c) clears the steps of the old state, sets the flags from `g_pl_state_flags_tbl` and calls the entry in `g_pl_state_enter_tbl`.
- `g_pl_state_update_tbl` holds the function that runs each frame.
- Some states call a table indexed by character: `g_char_attack_update_tab`, and `g_char_state11_update_tab`, `g_char_state21_update_tab`, `g_char_state22_update_tab` and `g_char_state31_update_tab`.
- The shared states are in [`src/game/actor/state/`](src/game/actor/state). Each character has a folder beside it, such as [`src/game/actor/falcon/`](src/game/actor/falcon).

Functions with `special` in their name are mostly throws: `pl_ryoma_special3_phase0` is a step of Ryoma's throw 3. The attacks of the power form are the `attack_kind` functions, run in state 11.

`pl_start_motion(f, bank, motion)` starts an animation and `pl_step_motion` advances it.

### Power stones

- Each fighter starts a round with one stone. The last boss, id 10, has none.
- State 23 is the power change. When it ends with three stones held, the stones are spent and scattered over the stage.
- `pl_set_power_form_on` switches to the second set of joints and sets `power_gauge` to 2,400. Power attacks take 240 or 360 from it.
- `pl_set_power_form_off` switches back.

### Hits and damage

`hit_world_step` ([`hit_world_shapes.c`](src/game/hit/hit_world_shapes.c)) tests the shapes of fighters, objects and stage against each other and fills the contact lists. A hit picks a reaction from `g_hit_reaction_tab`.

[`hit_calc_damage`](src/game/hit/hit_damage_scale.c) scales the damage by these factors:

- an option, `g_game_work.damage_level`: 0.75, 1.0, 1.25 or 1.5
- the CPU level, when a CPU fighter attacks or defends
- the character that is hit
- the length of the combo: full damage while `combo_count` is at most 5, then half as much for each further step
- the health left. The table for this is all 1.0 in the USA version

Damage is at least 1. Full health is 240.

### CPU fighters

[`src/game/ai/`](src/game/ai) is a script interpreter. `ai_think` compares the situation with the last frame and picks a script. `ai_run_script` executes it: 16-bit words, 88 operations in the `ai_op*` functions. The operations read health, distance and form, jump, set a point to walk to, and press buttons. The CPU level is `g_game_state.cpu[0]`, and [`power_gauge.c`](src/game/flow/power_gauge.c) moves it while the match goes on.

## Items

[`item_director_tick`](src/game/item/item_director.c) decides when an item appears: the first when the fight starts, then one every 300 frames while a spot is free. `item_director_pick_spot` chooses the place and `item_director_pick_kind` the kind.

`item_create` puts a container at the spot. It grows in, opens after 300 frames, or earlier when a fighter gets at it, and then creates the item. The item is a class 2 object whose `update` is [`item_tick`](src/game/item/item_free_tick.c). It switches on `mode`:

| `mode` | The item is |
|---:|---|
| 0 | lying on the stage; it blinks after 300 frames without contact and goes after 360 |
| 4 | thrown |
| 5, 13 | in a fighter's hand |
| 16 | falling |

## Stages

`g_game_state.stage` selects the stage. `stage_spawn_layout_objects` ([`stage_layout_objects.c`](src/game/stage/stage_layout_objects.c)) walks the stage's placement records (`StageRec` in `g_stage_layout_tbl`) and creates one object for each:

- Types 1, 2, 3, 4, 8, 11 and 12 have their own spawners in [`src/game/stage/`](src/game/stage).
- Types 13 and 15 are the stage's gimmicks. `stage_spawn_gimmick_by_kind` calls the spawner in `g_stage_gimmick_spawn_tbl`. The files in [`src/game/stage/gimmick/`](src/game/stage/gimmick) carry the kind in their name.

## Camera

The code is in [`src/game/camera/`](src/game/camera) and the types are in [`include/ps1_camera.h`](include/ps1_camera.h). There are two camera records, one for each half of a split screen.

The game asks for a mode with `cam_request_mode(mode, target, priority)`, and `cam_force_mode` ignores the priority. `cam_update_by_mode` runs the current one of 29 modes. A mode moves the eye and the look-at point toward their goals (`cam_compute_follow`), either from fixed values or from a keyframe script. `cam_update_view_matrices` builds the matrices that the renderer and the stick directions use.

## Rendering

[`game_draw_frame`](src/game/render/draw_frame_scene.c) draws one frame:

1. The background colour, or the flash after a heavy hit
2. The projection and the camera matrix
3. `draw_world`: the stage, the fighters (`draw_fighter`), then the object classes (`draw_object_classes`)
4. The HUD (`ui_draw_hud`), during a match
5. The light lines (`stage_draw_lights`), the queued sprites and the screen fade (`ui_fade_draw`)

With a split screen, step 3 runs once for each camera, and the models are told which half they belong to.

A model reaches the screen in these layers:

| Layer | Functions | What |
|---|---|---|
| Game | `mdl_setup_part_matrices`, `obj_part_set_model` | One matrix per joint or part |
| `nl` | `nlObjPut`, `nlObjPutUseViewMatrix`, `...Trnsl` | Walks the model, transforms and lights its vertices. `Trnsl` draws it with an alpha value |
| Kamui | `kmFlipFrameBuffer`, vertex and list functions | Fills the PowerVR2's vertex buffer and starts the render |

`nl` keeps several matrix stacks, selected with `nlSelectMatrixStack`: 1 is the model, 2 the view and 3 the projection. Its assembly routines use the SH-4's vector instructions. `draw_set_layer_lighting` sets the lights before each object from its `prio`.

2D drawing goes through one queue: `ui_sprite_queue_add` ([`ui_sprite_queue.c`](src/game/ui/ui_sprite_queue.c)) takes `UiSprite` records during the frame.

## Sound, input and saves

- **Sound.** [`src/game/sound/`](src/game/sound). `snd_play_side_se`, `snd_play_char_voice` and `snd_play_announcer` trigger samples in the sound banks. Music is streamed with ADX, and `bgm_play_stage_theme(stage)` starts a stage's track.
- **Input.** `pad_poll_all` reads the ports into `g_pad_state`. `game_pad_update` maps them to the players in `g_pad_buttons`. The `pl_vib_*` functions drive the vibration pack.
- **Saves.** [`src/game/vmu/`](src/game/vmu) reads and writes the VMU file, installs the mini-games and draws the VMU's display. `save_reset_all_data` holds the defaults.

## Debug code left in

The motion viewer, the attack and hit editors and an arcade-style test menu are still in the executable, in [`src/game/debug/`](src/game/debug). The test menu isn't called from anywhere.
