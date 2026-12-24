/* ps1_ui_constants.h: names for the numbers the menus, the HUD and the VMU screens share.
 * Pads, characters, stages, slots and the play modes are in ps1_constants.h, which this header includes.
 * Only #defines: an enum or a retyped field would change the code SHC generates. */
#ifndef PS1_UI_CONSTANTS_H
#define PS1_UI_CONSTANTS_H

#include "../include/ps1_constants.h"

/* Further button masks: g_pad_state[].held / trig and, with the key configuration applied, g_pad_buttons[]. */
#define BTN_C 0x1
#define BTN_AB 0x6
#define BTN_AXY 0x604 /* skips a screen or a countdown second */
#define BTN_ANY 0x3060E /* everything but the directions and C */

/* First or second argument of the *_pad_pressed helpers: which word of the pad to test. */
#define PAD_HELD 0
#define PAD_PREV 1
#define PAD_TRIG 2

/* g_game_state.vs_mode and .last_vs_mode with nobody playing; the other values are SLOT_MASK_*. */
#define SLOT_MASK_NONE 0

/* More bits of GameObject.flags and ObjPart.flags (DRAW_*), read by draw_object_classes. */
#define DRAW_HIDDEN 0x80 /* the draw pass skips the object */
#define DRAW_IN_VIEW 0x100 /* already in view space: the camera is not applied */
#define DRAW_ENV_MAP 0x800 /* the part's texture coordinates are computed as a reflection */
#define DRAW_CULL_RADIUS 0x1000 /* the part's own size scales the culling radius */
#define DRAW_HAS_MATRIX 0x1BF /* any bit that makes mdl_setup_part_matrices build a matrix */

/* The screen in pixels, and the camera of the 3D scene (draw_frame_scene.c). */
#ifndef SCREEN_W
#define SCREEN_W 640.0f
#define SCREEN_H 480.0f
#endif
#ifndef VIEW_FOV
#define VIEW_FOV 7464 /* 41 degrees */
#define VIEW_ASPECT 1.3333333f
#define VIEW_ASPECT_HALF 2.6666665f /* one half of the split screen */
#define VIEW_NEAR 0.29999998f
#define VIEW_FAR 12000.0f
#endif

/* fxslot_setup_scene_lights(mode, stage) */
#ifndef SCENE_LIGHTS_MATCH
#define SCENE_LIGHTS_DEBUG 0
#define SCENE_LIGHTS_SELECT 1 /* character and stage select */
#define SCENE_LIGHTS_MATCH 2 /* the stage's own lights and fog */
#define SCENE_LIGHTS_MENU 3 /* title, options, rankings, ending */
#endif

/* cam_request_mode(mode, target, priority) in the menus: a camera with one fixed key. */
#ifndef CAM_MODE_FIXED
#define CAM_MODE_FIXED 28
#define CAM_PRIORITY_MENU 240
#endif

/* sizeof an entry of g_spr_bank_player_fx: the effect models of one player's character. */
#ifndef SPR_BANK_SIZE
#define SPR_BANK_SIZE 24
#endif

/* The last arguments of dbg_print_at, and the width of one player's half of the debug screens in characters. */
#ifndef DBG_COLOR_TEXT
#define DBG_COLOR_TEXT 7
#define DBG_CHAR_W 8.0f
#define DBG_CHAR_H 8.0f
#define DBG_WIDE_W 16.0f
#define DBG_PANEL_COLS 30
#endif

/* g_game_work.step[1] in the stage select mode; any other value leaves for the match. */
#define SSEL_PHASE_START 0
#define SSEL_PHASE_VERSUS 1 /* either player picks */
#define SSEL_PHASE_SINGLE 2 /* one player picks, or the computer's next opponent decides */
#define SSEL_PHASE_VS_SCREEN 3
#define SELECT_PHASE_SKIP 99 /* START was pressed: straight to the finish step */

/* g_game_work.step[0] and step[1] in the attract scene. */
#define ATTRACT_MODE_SCREENS 0
#define ATTRACT_MODE_PRESS_START 1
#define ATTRACT_MODE_LEAVE 2
#define ATTRACT_SCREEN_RESTART 0
#define ATTRACT_SCREEN_CAPCOM 1
#define ATTRACT_SCREEN_TITLE 2
#define ATTRACT_SCREEN_LOGO 3
#define ATTRACT_SCREEN_URLS 4
#define ATTRACT_SCREEN_ADX 5

/* res_switch_scene(): the set of files to keep in memory. */
#define RES_SCENE_BOOT 0
#define RES_SCENE_TEST_MODE 1
#define RES_SCENE_TITLE 2
#define RES_SCENE_CAPCOM_LOGO 3
#define RES_SCENE_SELECT_OPENING 4
#define RES_SCENE_PLAYER_SELECT 5
#define RES_SCENE_STAGE_SELECT 6
#define RES_SCENE_MATCH 7
#define RES_SCENE_RELEASE_MATCH 8
#define RES_SCENE_ENDING 9
#define RES_SCENE_DEMO 10
#define RES_SCENE_VMU_CHECK 11
#define RES_SCENE_OMAKE 12
#define RES_SCENE_OPTION 13
#define RES_SCENE_ART_MODEL 14
#define RES_SCENE_ART 15

/* ui_fade_start(colour, mode, dir, frames). FADE_IN starts at the colour and clears it,
 * FADE_OUT ends at the colour. */
#define FADE_BLACK 0xFF000000
#define FADE_WHITE (-1)
#define FADE_FLAT 0
#define FADE_IN 0
#define FADE_OUT 1

/* snd_play_side_se(side, id): the sounds of the menus. */
#define SE_SELECT_MOVE 65
#define SE_SELECT_DECIDE 66
#define SE_JOIN 67 /* START on the title, or a player joining */
#define SE_NAME_MOVE 68
#define SE_NAME_DECIDE 69
#define SE_NAME_BACK 70
#define SE_MENU_MOVE 75
#define SE_MENU_CHANGE 76
#define SE_MENU_CONFIRM 77
#define SE_MENU_CANCEL 78
#define SE_OMAKE_TURN 79 /* the item panel of the omake menu turning over */

/* snd_play_announcer(side, id): 0-10 are the characters' names. */
#define ANNOUNCE_VERSUS 22

/* g_menu_option_work.st[0] and st[1]: the title menu. */
#define TITLE_MODE_INIT 0
#define TITLE_MODE_RUN 1
#define TITLE_MODE_LEAVE 2
#define TITLE_PHASE_START 0
#define TITLE_PHASE_INTRO 1
#define TITLE_PHASE_OPEN 2
#define TITLE_PHASE_SELECT 3
#define TITLE_PHASE_RUN_ITEM 4

/* g_menu_option_work.cursor: the index into g_tbl_menu_option_item_handlers. */
#define TITLE_ITEM_ONE_PLAYER 0
#define TITLE_ITEM_VERSUS 1
#define TITLE_ITEM_SYSTEM 2 /* difficulty, sound, key configuration */
#define TITLE_ITEM_GAME_OPTIONS 3 /* skipped until unlocked */
#define TITLE_ITEM_VMU 4
#define TITLE_ITEM_OMAKE 5
#define TITLE_ITEM_SAVE_PROMPT 6 /* not on the wheel: shown when settings changed */

/* WinRecord.step[0]: what one player's corner of the screen is doing. */
#define ENTRY_BEGIN 0
#define ENTRY_WAIT_START 1
#define ENTRY_PLAYING 2
#define ENTRY_CONTINUE 3
#define ENTRY_NAME 4
#define ENTRY_GAME_OVER 5

/* WinRecord.step[3] while entering a name: the index into k_name_entry_letters. */
#define NAME_LETTER_SPACE 42
#define NAME_LETTER_END 43
#define NAME_LETTER_BACK 44

/* Rows of the system settings screen (g_keycfg_work.a.row[0]). */
#define SYSCFG_DIFFICULTY 0
#define SYSCFG_ROUND_TIME 1
#define SYSCFG_ROUNDS 2
#define SYSCFG_DAMAGE_LEVEL 3
#define SYSCFG_SOUND_MODE 4
#define SYSCFG_VIBRATION 5
#define SYSCFG_KEY_CONFIG 6
#define SYSCFG_DEFAULTS 7

/* Rows of the pause menu (g_keycfg.row) and results of pause_menu_update. */
#define PAUSE_ROW_RESUME 0
#define PAUSE_ROW_KEY_CONFIG 1
#define PAUSE_ROW_QUIT 2
#define PAUSE_RUNNING 0
#define PAUSE_RESUME 1
#define PAUSE_QUIT 2

/* g_keycfg.st[0] and, while running, st[1]. */
#define PAUSE_STATE_INIT 0
#define PAUSE_STATE_RUN 1
#define PAUSE_STATE_RESUME 2
#define PAUSE_STATE_QUIT 3
#define PAUSE_PAGE_MENU 0
#define PAUSE_PAGE_KEY_CONFIG 1
#define PAUSE_PAGE_HIDDEN 2 /* both triggers hide the menu */

/* g_omake_menu.st[1]: the omake (extras) menu. */
#define OMAKE_PHASE_BROWSE 0
#define OMAKE_PHASE_OPEN_ITEM 1 /* fade out, then the item's own screen */
#define OMAKE_PHASE_PANEL_IN 2
#define OMAKE_PHASE_TURN_BACK 3
#define OMAKE_PHASE_TURN_NEXT 4
#define OMAKE_PHASE_VMGAME 5 /* copying a VMU game to a card */

/* Backup library: the operation of a completion callback, and its results. */
#define BUD_OP_MOUNT 1
#define BUD_OP_UNMOUNT 2
#define BUD_OP_DEFRAGDISK 9
#define BUD_OP_LOADFILE 11
#define BUD_OP_SAVEFILE 12
#define BUD_OP_SAVEEXECFILE 13
#define BUD_OP_LOADFILEEX 14
#define BUD_OP_CONNECT 18
#define BUD_OP_REWRITEEXECFILE 20
#define BUD_ERR_OK 0
#define BUD_ERR_NO_DISK (-255)
#define BUD_ERR_UNFORMAT (-253)
#define BUD_ERR_DISK_FULL (-252)
#define BUD_ERR_FILE_NOT_FOUND (-251)

/* g_vmu_port_slots[]: what a mounted card holds, and a slot whose operation is still running. */
#define VMU_STATUS_BUSY 0xFFFF0000
#define VMU_FILE_UNKNOWN 0
#define VMU_FILE_MISSING 1
#define VMU_FILE_EXISTS 2
#define VMU_EXEC_UNKNOWN 0
#define VMU_EXEC_FREE 1 /* no VMU game on the card, or this game's own */
#define VMU_EXEC_FOREIGN 2 /* another game's VMU game: only one fits */

/* vmu_step_*(): BUSY while running, then OK or an error. */
#define VMU_STEP_BUSY (-1)
#define VMU_STEP_OK 0

/* g_vmu_step_state: every card operation unmounts the last card, mounts the wanted one and works. */
#define VMU_STEP_START 0
#define VMU_STEP_UNMOUNT 1
#define VMU_STEP_MOUNT 2
#define VMU_STEP_RUN 3
#define VMU_STEP_RUN_2 4 /* the second file, or the finish of a one-file operation */
#define VMU_STEP_FINISH 5

/* g_vmu_check_work.st[0] and st[1]: the card check at power-on. */
#define VMU_CHECK_INIT 0
#define VMU_CHECK_REGION_NOTICE 1
#define VMU_CHECK_RESTART 2
#define VMU_CHECK_RUN 3
#define VMU_CHECK_FINISH 4
#define VMU_CHECK_DONE 5
#define VMU_CHECK_MODE_START 0
#define VMU_CHECK_MODE_SCAN 1
#define VMU_CHECK_MODE_NO_CARD 2
#define VMU_CHECK_MODE_NO_SPACE 3
#define VMU_CHECK_MODE_NO_SAVE 4
#define VMU_CHECK_MODE_LOAD 6
#define VMU_CHECK_MODE_LOADED 7
#define VMU_CHECK_MODE_LOAD_FAILED 8
#define VMU_CHECK_MODE_REGION_NOTICE 9

/* VmuMenu.st[0] when the VMU screens close, and st[1], st[2]. */
#define VMU_MENU_EXIT 99
#define VMU_MENU_SAVE 0
#define VMU_MENU_LOAD 1
#define VMU_SLOTS_INIT 0
#define VMU_SLOTS_SCAN 1
#define VMU_SLOTS_NO_CARD 2
#define VMU_SLOTS_NONE_FIT 3 /* slot grid, but no card can be used */
#define VMU_SLOTS_SELECT 4 /* slot grid with a usable card */

/* VmuMenu.flow: what happens to the chosen card. */
#define VMU_FLOW_CHECK 0
#define VMU_FLOW_NO_CARD 2
#define VMU_FLOW_NO_SPACE 3
#define VMU_FLOW_NO_FILE 4
#define VMU_FLOW_FILE_EXISTS 5
#define VMU_FLOW_SAVING 6
#define VMU_FLOW_SAVED 7
#define VMU_FLOW_SAVE_FAILED 8
#define VMU_FLOW_LOADING 9
#define VMU_FLOW_LOADED 10
#define VMU_FLOW_LOAD_FAILED 11
#define VMU_FLOW_VMGAME_FAILED 13
#define VMU_FLOW_VMGAME_WRITE 14
#define VMU_FLOW_VMGAME_DONE 15
#define VMU_FLOW_VMGAME_REWRITE 16
#define VMU_FLOW_VMGAME_FOREIGN 17

/* vmu_menu_poll_yes_no() */
#define VMU_ANSWER_YES 0
#define VMU_ANSWER_NO 1

/* vmu_menu_spawn_message() */
#define VMU_MSG_NO_CARD_LOAD 0
#define VMU_MSG_NO_CARD_SAVE 1
#define VMU_MSG_NO_CARD_VMGAME 2
#define VMU_MSG_NO_SAVE_FILE 3
#define VMU_MSG_CHOOSE_SLOT 4
#define VMU_MSG_LOADING 5
#define VMU_MSG_LOADED 6
#define VMU_MSG_LOAD_FAILED 7
#define VMU_MSG_NO_SPACE 8
#define VMU_MSG_OVERWRITE 9
#define VMU_MSG_SAVING 10
#define VMU_MSG_SAVED 11
#define VMU_MSG_SAVE_FAILED 12
#define VMU_MSG_SAVE_PROMPT 13
#define VMU_MSG_AUTOSAVE_PROMPT 14
#define VMU_MSG_VMGAME_PROMPT_1 15
#define VMU_MSG_VMGAME_PROMPT_2 16
#define VMU_MSG_VMGAME_FAILED 17
#define VMU_MSG_VMGAME_WRITING 18
#define VMU_MSG_VMGAME_DONE 19
#define VMU_MSG_VMGAME_SPACE_1 20
#define VMU_MSG_VMGAME_SPACE_2 21
#define VMU_MSG_PRESS_BUTTON 22
#define VMU_MSG_VMGAME_FOREIGN_1 24
#define VMU_MSG_VMGAME_FOREIGN_2 25

/* Items of the omake menu that lead to a screen of their own. */
#ifndef OMAKE_ITEM_MODE_1
#define OMAKE_ITEM_MODE_1 4
#endif
#ifndef OMAKE_ITEM_MODE_2
#define OMAKE_ITEM_MODE_2 5
#endif
#ifndef OMAKE_ITEM_VMGAME_1
#define OMAKE_ITEM_VMGAME_1 6
#endif
#ifndef OMAKE_ITEM_VMGAME_2
#define OMAKE_ITEM_VMGAME_2 7
#endif
#ifndef OMAKE_ITEM_VMGAME_3
#define OMAKE_ITEM_VMGAME_3 8
#endif
#ifndef OMAKE_ITEM_ART
#define OMAKE_ITEM_ART 12
#endif
#ifndef OMAKE_ITEM_ENDINGS
#define OMAKE_ITEM_ENDINGS 13
#endif
#ifndef OMAKE_ITEM_SOUND_TEST
#define OMAKE_ITEM_SOUND_TEST 14
#endif

/* Screen that an omake item opens. */
#ifndef OMAKE_SCREEN_ART
#define OMAKE_SCREEN_ART 0
#endif
#ifndef OMAKE_SCREEN_ENDINGS
#define OMAKE_SCREEN_ENDINGS 1
#endif
#ifndef OMAKE_SCREEN_SOUND_TEST
#define OMAKE_SCREEN_SOUND_TEST 2
#endif
#ifndef OMAKE_SCREEN_START_MODE_1
#define OMAKE_SCREEN_START_MODE_1 3
#endif
#ifndef OMAKE_SCREEN_START_MODE_2
#define OMAKE_SCREEN_START_MODE_2 4
#endif
#ifndef OMAKE_SCREEN_MODE_1_PAGE
#define OMAKE_SCREEN_MODE_1_PAGE 5
#endif
#ifndef OMAKE_SCREEN_MODE_2_PAGE
#define OMAKE_SCREEN_MODE_2_PAGE 6
#endif

#endif
