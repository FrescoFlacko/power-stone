# Power Stone (USA) — Named Function Reference Index

Descriptions for the 2,386 functions renamed from `FUN_*` (plus 14 `thunk_*` wrappers) across Game and SDK code.

| Address | Function | Source | Description |
| :--- | :--- | :--- | :--- |
| `0c0109e4` | `vmu_get_vmgame_space_mask` | `c_body` | Returns the ports that have room for the VMU mini-game (128 free blocks with a save file, 132 without) |
| `0c011a70` | `vmu_apply_vmgame_unlock_flags` | `c_body` | Sets two save-option flags from the play counter of the VMU mini-game image |
| `0c011dec` | `vmu_check_reset_work` | `c_body` | Clears the work area of the boot VMS CHECK task |
| `0c01238c` | `vmu_check_copy_state_to_obj` | `c_body` | Object tick that copies a VMS CHECK state byte into the object |
| `0c0124ce` | `vmu_check_debug_print_stub` | `c_body` | Empty debug print left in the VMS CHECK states |
| `0c01565e` | `testmode_ending_viewer_update` | `c_body` | Test-mode ending viewer: picks a character with left and right, then plays the ending |
| `0c015884` | `testmode_ending_check_exit` | `c_body` | Returns from the ending viewer to the character choice when two buttons are held |
| `0c0158d8` | `eyecatch_finish` | `c_body` | Sets the eyecatch screen to its finished state |
| `0c0158e4` | `eyecatch_reset` | `c_body` | Resets the eyecatch screen state |
| `0c0158ee` | `eyecatch_update` | `c_body` | Runs the between-stages eyecatch: random sprite tiles fly in for 300 frames |
| `0c015ac8` | `eyecatch_draw_tile` | `c_body` | Queues the sprite of one eyecatch object |
| `0c015ba0` | `eyecatch_tick_flying_tile` | `c_body` | Moves one eyecatch tile: random fly-in, wait, then fall out of the screen |
| `0c015fda` | `eyecatch_tick_title_tile` | `c_body` | Fades the eyecatch title sprite in, then drops it out of the screen |
| `0c0161d8` | `eyecatch_init_tiles` | `c_body` | Resets the 21 eyecatch objects (20 tiles and one title) |
| `0c016238` | `eyecatch_update_tiles` | `c_body` | Runs the tick of the 21 eyecatch objects |
| `0c016ac2` | `ending_tick_scene_fade` | `c_body` | Fades a full-screen ending sprite to or from black |
| `0c016b3e` | `ending_spawn_scene_fade` | `c_body` | Spawns the full-screen fade sprite of the ending scene |
| `0c016bd2` | `ending_tick_falling_group` | `c_body` | Moves the nine-part ending sprite group and scrolls it down near the end |
| `0c016d08` | `ending_spawn_falling_group` | `c_body` | Spawns the nine-part ending sprite group |
| `0c016d7a` | `ending_tick_static_sprite_31` | `c_body` | Tick of the static ending sprite 31 (only leaves its first state) |
| `0c016d8a` | `ending_spawn_static_sprite_31` | `c_body` | Spawns the static ending sprite with image 31 |
| `0c016df2` | `ending_tick_static_sprite_35` | `c_body` | Tick of the static ending sprite 35 (only leaves its first state) |
| `0c016e02` | `ending_spawn_static_sprite_35` | `c_body` | Spawns the static ending sprite with image 35 |
| `0c0187a8` | `keycfg_spawn_background` | `c_body` | Spawns the background panel of the key config screen |
| `0c018830` | `keycfg_tick_pad_model_type_a` | `c_body` | Blinks the selected button of the first controller model and turns it to show the triggers |
| `0c018b96` | `keycfg_spawn_pad_model_type_a` | `c_body` | Spawns the eight-part model of the first controller type |
| `0c018cca` | `keycfg_tick_pad_model_type_b` | `c_body` | Blinks the selected button of the second controller model |
| `0c018ed0` | `keycfg_spawn_pad_model_type_b` | `c_body` | Spawns the eight-part model of the second controller type |
| `0c01901c` | `keycfg_tick_action_labels` | `c_body` | Shows the action label assigned to each of the six buttons |
| `0c019204` | `keycfg_spawn_action_labels` | `c_body` | Spawns the six action labels of a player column |
| `0c019334` | `keycfg_tick_cursor` | `c_body` | Places the cursor on the selected button row |
| `0c0193b2` | `keycfg_spawn_cursor` | `c_body` | Spawns the row cursor of a player column |
| `0c019488` | `keycfg_tick_type_panel` | `c_body` | Dims the controller type panel while its player is inactive |
| `0c0194dc` | `keycfg_spawn_type_panel` | `c_body` | Spawns the controller type panel of a player column |
| `0c019a06` | `opt_game_settings_queue_panel` | `c_body` | Queues one background panel sprite of the game settings screen |
| `0c019d1c` | `opt_page1_submenu_main` | `c_body` | Runs the row selection of an opened option page 1 submenu |
| `0c01a5cc` | `opt_page2_sound_test_main` | `c_body` | Sound test input: moves the cursor, plays a character voice or a music track, stops on cancel |
| `0c01a74c` | `opt_page2_tick_category_icon` | `c_body` | Pulses the selected sound test category icon |
| `0c01a800` | `opt_page2_spawn_category_icons` | `c_body` | Spawns the twelve sound test category icons |
| `0c01a8c8` | `opt_page2_tick_category_label` | `c_body` | Shows the label of the selected sound test category |
| `0c01a928` | `opt_page2_spawn_category_label` | `c_body` | Spawns the sound test category label |
| `0c01ab4c` | `opt_page2_spawn_sound_panel` | `c_body` | Spawns the two-part panel of the opened sound test category |
| `0c01ac0e` | `opt_page2_tick_sound_cursor` | `c_body` | Places the cursor on the selected sound |
| `0c01ac74` | `opt_page2_spawn_sound_cursor` | `c_body` | Spawns the sound cursor |
| `0c01acfc` | `opt_page2_tick_sound_label` | `c_body` | Shows the label of the selected sound |
| `0c01ad40` | `opt_page2_spawn_sound_label` | `c_body` | Spawns the label of the selected sound |
| `0c01b0a4` | `opt_page3_tick_ending_icon` | `c_body` | Pulses the selected icon of the ending viewer page |
| `0c01b144` | `opt_page3_spawn_ending_icon` | `c_body` | Spawns one icon of the ending viewer page, blank while locked |
| `0c01b206` | `opt_page3_tick_name_label` | `c_body` | Shows the name of the selected ending or the locked label |
| `0c01b274` | `opt_page3_spawn_name_label` | `c_body` | Spawns the two-part name label of the ending viewer page |
| `0c01b4d6` | `opt_page3_is_ending_unlocked` | `c_body` | Tests the unlock bit of an ending (staff roll needs any bit) |
| `0c01b4f2` | `opt_page3_pad_pressed` | `c_body` | Tests held, pressed or repeated buttons on either pad for option page 3 |
| `0c01b570` | `opt_page3_move_cursor` | `c_body` | Moves the ending viewer cursor on its grid |
| `0c01b744` | `opt_page4_tick_static_icon` | `c_body` | Empty tick of the static icons on option page 4 |
| `0c01b788` | `opt_page4_spawn_static_icon` | `c_body` | Spawns one static icon of option page 4 |
| `0c01b82e` | `opt_page4_tick_pulsing_icon` | `c_body` | Pulses the transparency of the highlighted icon on option page 4 |
| `0c01b898` | `opt_page4_spawn_pulsing_icon` | `c_body` | Spawns the pulsing icon of option page 4 |
| `0c01b936` | `opt_page4_pad_pressed` | `c_body` | Tests held, pressed or repeated buttons on either pad for option page 4 |
| `0c01b9f4` | `omake_tick_menu_sprite` | `c_body` | Draws one sprite of the omake menu and follows the selected item |
| `0c01bc38` | `omake_tick_page_text_sprite` | `c_body` | Draws one text sprite of an omake detail page |
| `0c01bd3e` | `omake_tick_page_bar_sprite` | `c_body` | Draws one scaled bar sprite of an omake detail page |
| `0c01be44` | `omake_tick_item_panel` | `c_body` | Moves the six-part item panel of the omake menu for each menu state |
| `0c01c4dc` | `omake_tick_fade_sprite` | `c_body` | Fades the omake cover sprite in over 30 frames |
| `0c01c59a` | `omake_tick_page_dimmer` | `c_body` | Dims the menu while an omake detail page is open |
| `0c01c6ea` | `omake_tick_bgm_fade` | `c_body` | Fades the music out and destroys itself |
| `0c01c75e` | `omake_spawn_menu_sprite` | `c_body` | Spawns one omake menu sprite object (kind 0) |
| `0c01c7c4` | `omake_spawn_page_text_sprite` | `c_body` | Spawns one omake page text object (kind 5) |
| `0c01c80a` | `omake_spawn_page_bar_sprite` | `c_body` | Spawns one omake page bar object (kind 6) |
| `0c01c850` | `omake_spawn_item_panel` | `c_body` | Spawns the six-part item panel (kind 1) |
| `0c01c99e` | `omake_spawn_item_morph_panel` | `c_body` | Spawns the five-part panel used while switching items (kind 2) |
| `0c01cab6` | `omake_spawn_fade_sprite` | `c_body` | Spawns the omake cover sprite (kind 4) |
| `0c01cb1e` | `omake_spawn_page_dimmer` | `c_body` | Spawns the omake page dimmer (kind 3) |
| `0c01cb86` | `omake_spawn_bgm_fade` | `c_body` | Spawns the music fade object (kind 7) |
| `0c01d1ce` | `omake_pad_pressed` | `c_body` | Tests pressed or repeated buttons on either pad for the omake menu |
| `0c01d226` | `omake_vmu_is_available` | `c_body` | Tests whether the VMU mini-game items of the omake menu can be opened |
| `0c01d31a` | `continue_menu_reset` | `c_body` | Resets the two-row end-of-battle menu |
| `0c01d328` | `pause_pad_lost_reset` | `c_body` | Resets the controller-disconnected display |
| `0c01d7ee` | `continue_menu_update` | `c_body` | Runs the two-row end-of-battle menu; returns 1 or 2 for the chosen row |
| `0c01d924` | `pause_pad_lost_update` | `c_body` | Runs the controller-disconnected display |
| `0c01d9e0` | `pause_menu_tick_row_label` | `c_body` | Draws one row label of the pause menu |
| `0c01da70` | `pause_menu_tick_player_label` | `c_body` | Draws the label of the player who paused |
| `0c01dada` | `pause_menu_tick_cursor` | `c_body` | Draws the pulsing pause menu cursor |
| `0c01db74` | `pause_menu_tick_idle_hint` | `c_body` | Shows a sprite after 18000 frames without input |
| `0c01dc58` | `pause_menu_init_elements` | `c_body` | Resets the eight pause menu elements |
| `0c01dd08` | `pause_menu_update_elements` | `c_body` | Runs the eight pause menu elements |
| `0c01dd6a` | `keycfg_menu_tick_title` | `c_body` | Draws the title of the key config editor |
| `0c01dde2` | `keycfg_menu_tick_button_label` | `c_body` | Draws one button label for the connected controller type |
| `0c01dee2` | `keycfg_menu_tick_cursor` | `c_body` | Draws the pulsing cursor of the key config editor |
| `0c01e05a` | `keycfg_menu_tick_action_label` | `c_body` | Draws the action assigned to one button |
| `0c01e156` | `keycfg_menu_init_elements` | `c_body` | Resets the 36 key config editor elements |
| `0c01e2e4` | `continue_menu_tick_label` | `c_body` | Draws one label of the end-of-battle menu |
| `0c01e34a` | `continue_menu_tick_cursor` | `c_body` | Draws the end-of-battle menu cursor, flashing after the choice |
| `0c01e444` | `continue_menu_init_elements` | `c_body` | Resets the four end-of-battle menu elements |
| `0c01e4a0` | `continue_menu_update_elements` | `c_body` | Runs the four end-of-battle menu elements |
| `0c01e4ea` | `pause_pad_lost_tick_sprite` | `c_body` | Draws one pulsing sprite of the controller-disconnected display |
| `0c01e594` | `pause_pad_lost_init_elements` | `c_body` | Resets the six controller-disconnected sprites |
| `0c01e5cc` | `pause_pad_lost_update_elements` | `c_body` | Runs the six controller-disconnected sprites |
| `0c01e606` | `continue_menu_pad_pressed` | `c_body` | Tests held, pressed or repeated buttons on either pad for the end-of-battle menu |
| `0c01e65e` | `pause_menu_pad_pressed` | `c_body` | Tests held, pressed or repeated buttons of one player for the pause menu |
| `0c01e6b4` | `keycfg_menu_check_trigger_pair` | `c_body` | Tests whether both triggers were pressed within five frames |
| `0c01e75e` | `keycfg_menu_map_button_index` | `c_body` | Maps a screen row to a button index for the connected controller type |
| `0c01e7ac` | `vmu_menu_autosave_prompt_main` | `c_body` | Asks whether to save, runs the save flow and ends after a short wait |
| `0c01e860` | `vmu_menu_save_load_main` | `c_body` | VMU menu with a save and a load button |
| `0c01e970` | `vmu_menu_save_prompt_main` | `c_body` | Asks whether to save, then runs the save flow |
| `0c01ea20` | `vmu_menu_vmgame_main` | `c_body` | Flow that saves the game and writes the VMU mini-game |
| `0c01eb32` | `vmu_menu_run_save` | `c_body` | Save flow: scan the ports, handle no card, then choose a slot |
| `0c01ebc0` | `vmu_menu_run_vmgame_save` | `c_body` | Save flow that runs before the mini-game is written |
| `0c01ec30` | `vmu_menu_run_load` | `c_body` | Load flow: scan the ports, handle no card, then choose a slot |
| `0c01ec9c` | `vmu_menu_run_vmgame_write` | `c_body` | Runs the states that write or rewrite the VMU mini-game |
| `0c01ee40` | `vmu_menu_vmgame_save_flow_dispatch` | `c_body` | Dispatches the states of the save that comes before the mini-game write |
| `0c01eee0` | `vmu_menu_load_flow_dispatch` | `c_body` | Dispatches the states of the load flow |
| `0c01ef8e` | `vmu_menu_step_no_card_save` | `c_body` | Shows the no-card message of the save flow |
| `0c01efd0` | `vmu_menu_step_no_card_load` | `c_body` | Shows the no-card message of the load flow |
| `0c01f00a` | `vmu_menu_step_no_card_vmgame_save` | `c_body` | Shows the no-card message before the mini-game save |
| `0c01f060` | `vmu_menu_step_card_lost_vmgame` | `c_body` | Shows the no-card message during the mini-game write |
| `0c01f0a8` | `vmu_menu_step_notice_no_space` | `c_body` | Shows the not-enough-space message and returns to the scan |
| `0c01f164` | `vmu_menu_step_notice_no_save_file` | `c_body` | Shows the no-save-file message and returns to the scan |
| `0c01f350` | `vmu_menu_step_load_done_notice` | `c_body` | Shows the load-finished message |
| `0c01f48c` | `vmu_menu_select_port` | `c_body` | Stores the selected port from its grid column and row |
| `0c01f6fc` | `vmu_menu_tick_slot_grid` | `c_body` | Updates the eight VMU slot icons and the slot cursor |
| `0c01f874` | `vmu_menu_spawn_slot_grid` | `c_body` | Spawns the eight VMU slot icons and the slot cursor |
| `0c01f98e` | `vmu_menu_tick_destroy_if_closed` | `c_body` | Destroys a menu object once the menu objects are closed |
| `0c01f9a0` | `vmu_menu_debug_print_stub` | `c_body` | Empty debug print left in the VMU menu |
| `0c01fa70` | `vmu_menu_check_save_card` | `c_body` | Checks the chosen card for the save flow and selects the next state |
| `0c01fb0c` | `vmu_menu_check_vmgame_save_card` | `c_body` | Checks the chosen card for the save before the mini-game write |
| `0c01fc44` | `vmu_menu_check_vmgame_card` | `c_body` | Checks the chosen card for the mini-game write |
| `0c01fd48` | `vmu_menu_check_load_card` | `c_body` | Checks the chosen card for the load flow |
| `0c01fe52` | `vmu_menu_move_slot_cursor` | `c_body` | Moves the slot cursor on the four-by-two grid |
| `0c01ff6c` | `vmu_menu_poll_yes_no_delayed` | `c_body` | Yes/no choice that starts an exit delay after an answer |
| `0c02002a` | `vmu_menu_step_save_slot_select` | `c_body` | Slot selection of the save flow |
| `0c0200e2` | `vmu_menu_step_vmgame_slot_select` | `c_body` | Slot selection of the mini-game save flow |
| `0c02018e` | `vmu_menu_step_load_slot_select` | `c_body` | Slot selection of the load flow |
| `0c0203f6` | `hit_attack_step` | `c_body` | Builds the hit spheres of all fighters and objects, tests attacks and applies the hits |
| `0c020468` | `hit_store_obj_translation` | `c_body` | Writes the object position into its matrix |
| `0c02048e` | `hit_transform_point_s16` | `c_body` | Transforms a 16-bit point by the matrix of an object or model part |
| `0c020594` | `hit_rotate_vector_s16` | `c_body` | Rotates a 16-bit vector by the matrix of an object or model part |
| `0c02067e` | `hit_list_build_spheres` | `c_body` | Builds the world attack and body spheres of every object in a list |
| `0c02078c` | `hit_build_all_spheres` | `c_body` | Builds the hit spheres of the fighters and of object classes 1 and 2 |
| `0c0207a2` | `hit_is_new_target` | `c_body` | Tests that a target is not yet in the attacker's hit list |
| `0c0207ca` | `hit_check_attacker_vs_list` | `c_body` | Tests one attacker against a list and records new hits |
| `0c020886` | `hit_list_check_attacks` | `c_body` | Tests every attacking object of a list against all targets |
| `0c0208ec` | `hit_apply_pair` | `c_body` | Applies a hit according to the class of the target |
| `0c020998` | `hit_list_apply_hits` | `c_body` | Applies the recorded hits of every object in a list |
| `0c0209c6` | `hit_is_within_range_of_owner` | `c_body` | Tests whether the body cylinders of an object and its owner are closer than a distance |
| `0c020d20` | `conv_s16x24_to_f32` | `c_body` | Converts 24 shorts (an eight-corner box) to floats |
| `0c0210c8` | `hit_load_part_box_world` | `c_body` | Loads the world box of a hit part |
| `0c0210f4` | `hit_load_part_cylinder_world` | `c_body` | Loads the world cylinder of a hit part |
| `0c021120` | `hit_load_part_sphere_world` | `c_body` | Loads the world sphere of a hit part |
| `0c021238` | `hit_push_apart_box_box` | `c_body` | Pushes two overlapping boxes apart along the smallest overlap |
| `0c0215b8` | `hit_push_apart_cylinder_cylinder` | `c_body` | Pushes two overlapping cylinders apart |
| `0c02180c` | `hit_push_apart_box_cylinder` | `c_body` | Pushes an overlapping box and cylinder apart |
| `0c021e20` | `hit_push_apart_box_sphere` | `c_body` | Pushes an overlapping box and sphere apart |
| `0c02259e` | `hit_boxes_overlap` | `c_body` | Tests two boxes for overlap |
| `0c0226da` | `hit_box_cylinder_overlap` | `c_body` | Tests a box and a cylinder for overlap |
| `0c02279a` | `hit_spheres_overlap` | `c_body` | Tests two spheres for overlap |
| `0c02280e` | `hit_box_sphere_overlap` | `c_body` | Tests a box and a sphere for overlap |
| `0c0228ac` | `hit_sphere_cylinder_overlap` | `c_body` | Tests a sphere and a cylinder for overlap |
| `0c0229d8` | `hit_get_attack_sphere_entry` | `c_body` | Reads an attack sphere from the hit table of an object |
| `0c022a5a` | `hit_get_capsule_entry` | `c_body` | Reads a two-point capsule from the hit table of an object |
| `0c022b08` | `hit_get_corner_box_entry` | `c_body` | Reads an eight-corner box from the hit table of an object |
| `0c022dfc` | `hit_get_part_scale` | `c_body` | Returns the scale of a fighter model part |
| `0c022e90` | `hit_scale_sphere_by_owner` | `c_body` | Scales a sphere radius by the part or object scale |
| `0c022ed8` | `hit_calc_sphere_contact_point` | `c_body` | Tests two part spheres and returns the contact point |
| `0c023050` | `hit_test_sphere_corner_box_unused` | `c_body` | Transforms a sphere and an eight-corner box but always returns no hit |
| `0c0230e2` | `hit_test_sphere_capsule_unused` | `c_body` | Transforms a sphere and a capsule but always returns no hit |
| `0c023148` | `hit_test_corner_boxes_unused` | `c_body` | Transforms two eight-corner boxes but always returns no hit |
| `0c023230` | `hit_test_corner_box_capsule_unused` | `c_body` | Transforms an eight-corner box and a capsule but always returns no hit |
| `0c0232ca` | `hit_test_capsules_unused` | `c_body` | Transforms two capsules but always returns no hit |
| `0c0234ca` | `hit_get_body_cylinder_world` | `c_body` | Loads the world body cylinder of an object |
| `0c0234f0` | `hit_get_body_cylinder_world_direct` | `c_body` | Second version of hit_get_body_cylinder_world that converts in place |
| `0c0235ca` | `hit_side_sphere_sphere` | `c_body` | Contact side of two spheres (always 8, radial) |
| `0c0235ce` | `hit_side_sphere_cylinder` | `c_body` | Contact side of a sphere against a cylinder |
| `0c023680` | `hit_side_sphere_box` | `c_body` | Contact side of a sphere against a box |
| `0c02374e` | `hit_side_cylinder_sphere` | `c_body` | Contact side of a cylinder against a sphere |
| `0c02380c` | `hit_side_cylinder_cylinder` | `c_body` | Contact side of two cylinders |
| `0c0238be` | `hit_side_cylinder_box` | `c_body` | Contact side of a cylinder against a box |
| `0c0239b6` | `hit_side_box_sphere` | `c_body` | Contact side of a box against a sphere |
| `0c023a52` | `hit_side_box_cylinder` | `c_body` | Contact side of a box against a cylinder |
| `0c023b22` | `hit_side_box_box` | `c_body` | Contact side of two boxes |
| `0c023bf4` | `hit_update_ground_from_box` | `c_body` | Raises the ground height of an object to the top of a box below it |
| `0c023c72` | `hit_update_ground_from_cylinder` | `c_body` | Raises the ground height of an object to the top of a cylinder below it |
| `0c023d04` | `hit_update_ground_from_sphere` | `c_body` | Raises the ground height of an object to the top of a sphere below it |
| `0c023d8e` | `hit_debug_draw_stage_shapes` | `c_body` | Draws the collision boxes, cylinders and spheres of the stage |
| `0c023ebc` | `hit_debug_draw_point_marker` | `c_body` | Draws a marker sprite at a position |
| `0c0240e8` | `hit_debug_draw_part_sets` | `c_body` | Draws the hit parts of an object for two given part sets |
| `0c024274` | `hit_debug_bind_shape_textures` | `c_body` | Binds the texture of the three debug shape models |
| `0c024298` | `hit_debug_draw_cylinder` | `c_body` | Draws a coloured debug cylinder |
| `0c024300` | `hit_debug_draw_sphere` | `c_body` | Draws a coloured debug sphere |
| `0c0243b0` | `hit_debug_draw_box` | `c_body` | Draws a coloured debug box |
| `0c02440e` | `hit_debug_draw_object_list` | `c_body` | Draws the hit parts of every object in a list |
| `0c024426` | `hit_debug_draw_all_objects` | `c_body` | Draws the hit parts of the fighters and of object classes 1 to 4 |
| `0c024446` | `hit_list_load_body_volumes` | `c_body` | Loads the local and world body volume of every object in a list |
| `0c0246b2` | `hit_refresh_body_volume` | `c_body` | Recomputes the world body volume from the local volume |
| `0c024764` | `hit_record_stage_contact` | `c_body` | Recomputes the body volume and records a contact with a stage shape |
| `0c0247d0` | `hit_set_ground_type` | `c_body` | Stores the ground type under an object |
| `0c024992` | `hit_box_vs_cylinder_side` | `c_body` | Pushes an object cylinder out of a stage box and returns the side |
| `0c024b5e` | `hit_box_vs_sphere_side` | `c_body` | Pushes an object sphere out of a stage box and returns the side |
| `0c024ea6` | `hit_cylinder_vs_cylinder_push` | `c_body` | Pushes an object cylinder out of a stage cylinder and returns the side |
| `0c024fe4` | `hit_cylinder_vs_sphere_push` | `c_body` | Pushes an object sphere out of a stage cylinder and returns the side |
| `0c02512e` | `hit_sphere_vs_box_push` | `c_body` | Pushes an object box out of a stage sphere and returns the side |
| `0c025332` | `hit_sphere_vs_cylinder_push` | `c_body` | Pushes an object cylinder out of a stage sphere and returns the side |
| `0c02545c` | `hit_sphere_vs_sphere_push` | `c_body` | Pushes an object sphere out of a stage sphere and returns the side |
| `0c0255ae` | `hit_stage_cylinder_vs_list` | `c_body` | Collides one stage cylinder with every object in a list |
| `0c02565a` | `hit_stage_sphere_vs_list` | `c_body` | Collides one stage sphere with every object in a list |
| `0c025706` | `hit_stage_shapes_step` | `c_body` | Collides every stage shape with the fighters and object classes 1 to 3 |
| `0c0258ae` | `hit_boxes_overlap_raw` | `c_body` | Tests two boxes given by centre and half size |
| `0c025958` | `hit_record_object_contact` | `c_body` | Refreshes both body volumes and records the contact on both objects |
| `0c0259ee` | `hit_is_new_contact` | `c_body` | Tests that an object is not yet in the contact list |
| `0c025a0e` | `hit_lists_push_apart` | `c_body` | Pushes the overlapping objects of two lists apart |
| `0c025d10` | `hit_objects_push_step` | `c_body` | Runs the push-apart test for every pair of object lists |
| `0c025d72` | `hit_lists_record_overlap` | `c_body` | Records the overlapping objects of two lists without pushing |
| `0c025f38` | `hit_players_overlap_step` | `c_body` | Records overlaps of the fighters with object classes 3 and 4 |
| `0c026200` | `hit_get_object_contact_side` | `c_body` | Returns the contact side of two objects |
| `0c026220` | `hit_get_raw_volume_top` | `c_body` | Returns the top height of a 16-bit body volume in the world |
| `0c02629e` | `hit_get_volume_top` | `c_body` | Returns the top height of a volume |
| `0c0262f8` | `hit_get_raw_cylinder_radius` | `c_body` | Returns the radius of a 16-bit cylinder |
| `0c026334` | `hit_get_raw_volume_bottom` | `c_body` | Returns the bottom height of a 16-bit body volume in the world |
| `0c0263b2` | `hit_get_volume_bottom` | `c_body` | Returns the bottom height of a volume |
| `0c02642c` | `hit_get_body_entry_and_kind` | `c_body` | Returns the raw body volume of an object and its kind with flags |
| `0c02649a` | `hit_get_body_top_or_bottom` | `c_body` | Returns the world top or bottom of the body of an object |
| `0c02651e` | `hit_get_body_height` | `c_body` | Returns the body height of an object |
| `0c026554` | `hit_has_any_contact` | `c_body` | Tests whether an object has an object or stage contact |
| `0c02656e` | `hit_get_body_entry_and_shape` | `c_body` | Returns the raw body volume of an object and its shape |
| `0c0265de` | `hit_get_wall_contact_side` | `c_body` | Returns the first side contact of an object with objects or the stage |
| `0c026880` | `hit_get_solid_wall_contact_side` | `c_body` | Like hit_get_wall_contact_side but only counts object classes 1 and 2 |
| `0c026c7c` | `cmd_input_reset_all` | `c_body` | Clears the command recognisers and active commands of both sides |
| `0c026ce0` | `cmd_input_update` | `c_body` | Stores the pad history of a fighter and advances its command recognisers |
| `0c026f36` | `cmd_input_load_script` | `c_body` | Loads the command script of a recogniser |
| `0c026f78` | `cmd_input_step_multi_press` | `c_body` | Command step that waits for all three attack buttons |
| `0c027028` | `cmd_input_step_press_exact` | `c_body` | Command step that waits for newly pressed buttons |
| `0c0270c6` | `cmd_input_step_hold_exact` | `c_body` | Command step that waits for held buttons (kind 254) |
| `0c027168` | `cmd_input_step_raw_any` | `c_body` | Command step that waits for any wanted bit in the unmirrored input |
| `0c0271fe` | `cmd_input_step_raw_exact` | `c_body` | Command step that waits for an exact unmirrored input |
| `0c0272a0` | `cmd_input_step_exact` | `c_body` | Command step that waits for an exact input (kind 2) |
| `0c027336` | `cmd_input_step_hold_time` | `c_body` | Command step that needs an input held for a number of frames |
| `0c0273c0` | `cmd_input_step_change` | `c_body` | Command step that waits for a change of the wanted buttons |
| `0c02743c` | `cmd_input_step_change_dir` | `c_body` | Command step that waits for a change and stores its direction |
| `0c02754e` | `cmd_input_step_release` | `c_body` | Command step that waits until an input is released |
| `0c0275ac` | `cmd_input_step_complete` | `c_body` | Marks a command as recognised for a number of frames |
| `0c02760a` | `cmd_input_step_restart` | `c_body` | Restarts a command recogniser |
| `0c027658` | `cmd_input_ayame_command_32_active` | `c_body` | Tests whether Ayame's command 32 is active |
| `0c027688` | `cmd_input_ayame_command_33_active` | `c_body` | Tests whether Ayame's command 33 is active |
| `0c0276c4` | `cmd_input_apply_to_fighter` | `c_body` | Turns recognised commands into the action requests of a fighter |
| `0c027c74` | `stage_bind_light_texture` | `c_body` | Binds the texture of the stage light-line model |
| `0c027c7e` | `stage_clear_lights` | `c_body` | Clears the stage light-line list |
| `0c02828e` | `ui_sprite_queue_clear_count` | `c_body` | Empties the sprite queue without drawing it |
| `0c0282cc` | `ui_sprite_queue_flush` | `c_body` | Draws every queued sprite |
| `0c0283c4` | `ui_sprite_anim_set_frame` | `c_body` | Loads one frame into a sprite animation |
| `0c0283f0` | `ui_sprite_anim_tick` | `ps2_exact` | Advances a sprite animation and reports when it loops |
| `0c02842a` | `ui_draw_cell_object` | `c_body` | Draws the sprite cells of every part of an object |
| `0c028b00` | `demo_tick_text_slide` | `c_body` | Slides a line of demo text in, holds it and slides it out |
| `0c028c88` | `demo_tick_picture_shake` | `c_body` | Shakes and flickers a demo picture until its time ends |
| `0c028dec` | `demo_tick_picture_fade` | `c_body` | Fades a demo picture in and out |
| `0c028ea0` | `demo_init_text_object` | `c_body` | Sets timing, position and scale of a demo text or picture object |
| `0c028f48` | `demo_spawn_text` | `c_body` | Spawns a demo picture or a line of demo letters |
| `0c029268` | `demo_tick_effect_actor` | `c_body` | Moves the scaling effect sprites of the demo |
| `0c029660` | `demo_tick_speed_lines` | `c_body` | Moves the ten streak sprites of the demo for each streak kind |
| `0c029abc` | `demo_spawn_speed_lines` | `c_body` | Spawns three groups of streak sprites |
| `0c029bc0` | `demo_tick_falling_debris` | `c_body` | Moves the falling, spinning debris of the demo |
| `0c029ec4` | `demo_spawn_falling_debris` | `c_body` | Spawns five groups of falling debris |
| `0c02a4e0` | `demo_tick_flash_lines` | `c_body` | Shows a vertical line sprite at a random position for two frames |
| `0c02a5e4` | `demo_spawn_flash_lines` | `c_body` | Spawns the vertical line sprite of the demo |
| `0c02a6ac` | `demo_tick_timed_sprite` | `c_body` | Destroys a demo sprite when its time ends |
| `0c02a6c4` | `demo_spawn_flash_sprite` | `c_body` | Spawns a full-screen flash sprite for two frames |
| `0c02a784` | `demo_tick_falling_petal` | `c_body` | Moves a falling demo sprite that sways and pulses |
| `0c02a9bc` | `demo_spawn_falling_petal` | `c_body` | Spawns one falling, swaying demo sprite |
| `0c02aa9c` | `demo_set_background_grey` | `c_body` | Sets the background to one of eight grey levels |
| `0c02afc4` | `logo_tick_wave_background` | `c_body` | Waves the background model of the logo screen |
| `0c02b0dc` | `logo_spawn_wave_background` | `c_body` | Spawns the waving logo background |
| `0c02b164` | `logo_tick_main_logo` | `c_body` | Animates the game logo: flies in, bounces, then shows its parts |
| `0c02b724` | `logo_spawn_main_logo` | `c_body` | Spawns the four-part game logo |
| `0c02b7d4` | `logo_set_background_grey` | `c_body` | Sets the logo background to one of eight grey levels |
| `0c02b828` | `logo_screen_update` | `c_body` | Starts the logo screen objects and the fade-in |
| `0c02b884` | `title_wave_overlay_model` | `c_body` | Waves the vertices of the title background model |
| `0c02ba14` | `title_tick_overlay` | `c_body` | Cross-fades the two title background models |
| `0c02bc0e` | `title_tick_logo_swing` | `c_body` | Swings the second logo part back and forth |
| `0c02bcba` | `title_draw_copyright_text` | `c_body` | Draws the copyright lines for the region |
| `0c02bd8c` | `title_tick_logo` | `c_body` | Animates the title logo: flies in, bounces, moves up for the menu |
| `0c02c2d0` | `title_spawn_logo` | `c_body` | Spawns the four-part title logo |
| `0c02c38a` | `title_set_menu_item_models` | `c_body` | Shows the label and icon models of the selected title menu item |
| `0c02c3c4` | `title_tick_menu_reel` | `c_body` | Turns the title menu reel to the selected item |
| `0c02c830` | `title_spawn_menu_reel` | `c_body` | Spawns the six-part title menu reel |
| `0c02c91a` | `title_set_background_grey` | `c_body` | Sets the title background to one of eight grey levels |
| `0c02c95c` | `title_screen_update_intro` | `c_body` | Runs the title screen with the logo animation |
| `0c02c9f6` | `title_screen_update_skip_intro` | `c_body` | Runs the title screen with the logo already in place |
| `0c02ca74` | `dbg_text_history_draw` | `ps2_exact` | Draws the 40-line debug text history |
| `0c02cade` | `dbg_text_history_draw_secondary` | `c_body` | Draws the second 40-line debug text history |
| `0c02cb4a` | `mdl_set_mesh_clip_side` | `c_body` | Sets the split-screen clip side in every mesh of a model |
| `0c02cb8e` | `draw_set_cull_scale_from_matrix` | `c_body` | Sets the culling radius scale from the longest axis of a matrix |
| `0c02cc18` | `draw_stage_models` | `c_body` | Draws the stage base model and its animated parts |
| `0c02ced4` | `draw_object_shadow` | `c_body` | Draws the ground shadow of an object |
| `0c02d744` | `draw_debug_viewer_frame` | `c_body` | Draws lights, objects, sprites and debug text without the HUD |
| `0c02d834` | `ui_hud_show_wins` | `c_body` | Turns the win marks on |
| `0c02d83c` | `ui_hud_hide_wins` | `c_body` | Turns the win marks off |
| `0c02df98` | `ui_hud_slide_panel` | `c_body` | Slides a HUD panel in or out and reports when it is done |
| `0c02e00a` | `ui_hud_reset_stone_glint` | `c_body` | Resets the glint timers of the three HUD stones |
| `0c02e050` | `ui_hud_close_stone_gap` | `c_body` | Moves the HUD stones back together |
| `0c02e092` | `ui_hud_panel_state_stones` | `c_body` | HUD panel state that shows the power stones |
| `0c02e144` | `ui_hud_panel_state_to_power` | `c_body` | HUD panel state that swaps the stones for the power gauge |
| `0c02e2bc` | `ui_hud_panel_state_power` | `c_body` | HUD panel state that waits for the end of the power form |
| `0c02e2da` | `ui_hud_panel_state_to_stones` | `c_body` | HUD panel state that swaps the power gauge for the stones |
| `0c02e438` | `ui_hud_panel_update` | `c_body` | Runs the HUD panel state machine of one side |
| `0c02ee3c` | `ui_draw_hud_noop_stub_a` | `c_body` | First empty function called by ui_draw_hud |
| `0c02f328` | `ui_draw_mash_prompt` | `c_body` | Draws the animated button prompt at the side of a player |
| `0c02f3a6` | `ui_gauge_break_segment` | `c_body` | Removes a gauge segment and starts its falling shard |
| `0c03027e` | `ui_hit_counter_calc_rating` | `c_body` | Works out the rating level from the hit count |
| `0c0302b6` | `ui_hit_counter_play_voice` | `c_body` | Plays the announcer voice of a hit rating |
| `0c0302fe` | `ui_hit_counter_show_message` | `c_body` | Shows a fixed rating message for a number of frames |
| `0c03082e` | `ui_draw_hud_noop_stub_b` | `c_body` | Second empty function called by ui_draw_hud |
| `0c030920` | `ui_update_hud_transparency` | `c_body` | Makes the gauges translucent while a fighter stands behind them |
| `0c031030` | `ui_draw_corner_logo` | `c_body` | Draws the small logo sprite in the lower right corner |
| `0c03147c` | `ui_hud_noop_stub_a` | `c_body` | First empty function after the HUD drawing code |
| `0c031480` | `ui_hud_noop_stub_b` | `c_body` | Second empty function after the HUD drawing code |
| `0c031484` | `ui_hud_noop_stub_c` | `c_body` | Third empty function after the HUD drawing code |
| `0c031488` | `ui_hud_noop_stub_d` | `c_body` | Fourth empty function after the HUD drawing code |
| `0c032262` | `fx_spawn_falcon_whirl` | `c_body` | Spawns one of the four parts of Falcon's whirling attack effect |
| `0c0327e4` | `fx_tick_falcon_whirl` | `c_body` | Moves the parts of Falcon's whirling attack effect |
| `0c033390` | `fx_tick_falcon_attack68_burst_core` | `c_body` | Grows and shrinks the core part of effect 0332a0 |
| `0c033442` | `fx_tick_falcon_attack68_burst_shell` | `c_body` | Grows and fades the shell part of effect 0332a0 |
| `0c033528` | `fx_tick_falcon_attack68_burst_ring` | `c_body` | Grows and fades the ring part of effect 0332a0 |
| `0c036180` | `fx_spawn_player_fan_piece` | `c_body` | Spawns one of the pieces placed at 120-degree steps around a fighter |
| `0c039c6c` | `fx_spawn_ayame_throw3_sparks_default` | `c_body` | Calls fx_spawn_ayame_throw3_sparks with the default size 10 |
| `0c03a12c` | `fx_spawn_ayame_state22_petals` | `c_body` | Spawns the three jointed models of Ayame's state 22 attack |
| `0c03a278` | `fx_ayame_state22_phase0` | `c_body` | First jointed model of Ayame's state 22 attack |
| `0c03a918` | `fx_ayame_state22_phase2` | `c_body` | Third jointed model of Ayame's state 22 attack |
| `0c03b5da` | `fx_anim_flipbook_rouge_sparks` | `c_body` | Advances the 17-frame flipbook of effect 03b4d0 |
| `0c03b9f0` | `fx_spawn_rouge_spark_burst_set` | `c_body` | Spawns the six variants of effect 03b86c around a fighter |
| `0c03ba28` | `fx_anim_flipbook_rouge_spark_burst` | `c_body` | Advances the 16-frame flipbook of effect 03b86c |
| `0c03bdb2` | `fx_anim_flipbook_rouge_flame_burst` | `c_body` | Advances the 16-frame flipbook of every part of effect 03bcac |
| `0c03c0fa` | `fx_anim_flipbook_rouge_flame_pair` | `c_body` | Advances the 8-frame flipbook of effect 03c02c |
| `0c03c2f6` | `fx_anim_flipbook_rouge_spin_sparks` | `c_body` | Advances the 8-frame flipbook of effect 03c1ec |
| `0c03c660` | `fx_anim_flipbook_rouge_shot_marker` | `c_body` | Advances the 8-frame flipbook of effect 03c5c0 |
| `0c03c9f2` | `fx_spawn_rouge_joint_flame_set` | `c_body` | Spawns the four variants of effect 03c904 |
| `0c03cc48` | `fx_wave_model_rouge_aura` | `c_body` | Waves the vertices of the model of effect 03cb28 |
| `0c03d010` | `fx_anim_flipbook_rouge_shot_afterglow` | `c_body` | Advances the 8-frame flipbook of effect 03cf50 |
| `0c03d19a` | `fx_anim_flipbook_rouge_part_flash` | `c_body` | Advances the 8-frame flipbook of effect 03d0d4 |
| `0c03d2fc` | `fx_part_anim_set_frame` | `c_body` | Shows the part of one animation frame and hides the others |
| `0c03d33e` | `fx_part_anim_tick` | `c_body` | Advances a part animation table with loop command |
| `0c03e096` | `fx_shrink_parts_valgas_debris` | `c_body` | Moves and shrinks the parts of effect 03dfd0 and counts the live ones |
| `0c03ebf4` | `fx_pulse_parts_valgas_spark_sequence` | `c_body` | Grows then shrinks the parts of effect 03e918 and counts the live ones |
| `0c03f434` | `fx_emit_part_valgas_sp` | `c_body` | Emits the next random part of effect 03f2c8 |
| `0c03f666` | `fx_shrink_parts_valgas_sp` | `c_body` | Shrinks the parts of effect 03f2c8 and counts the live ones |
| `0c040260` | `fx_emit_part_boss_scatter` | `c_body` | Emits a part that flies from a random point to the centre |
| `0c040410` | `fx_move_parts_boss_scatter` | `c_body` | Moves and brightens the parts of effect 04015c and counts the live ones |
| `0c0408d0` | `fx_fade_core_boss_random_shards` | `c_body` | Grows and fades the core part of effect 040550 |
| `0c040938` | `fx_fade_sparks_boss_random_shards` | `c_body` | Moves and fades the four spark parts of effect 040550 |
| `0c041574` | `fx_spawn_player_part_glow` | `c_body` | Spawns the pulsing glow attached to part 4 of a fighter |
| `0c041614` | `fx_tick_player_part_glow` | `c_body` | Follows a fighter part and pulses the glow size |
| `0c0419a8` | `fx_spawn_state11_accent` | `c_body` | Spawns one of four short accent effects of attack state 11 |
| `0c041b3a` | `fx_tick_state11_accent_grow` | `c_body` | Accent kind 0: grows and fades |
| `0c041bc0` | `fx_tick_state11_accent_hold` | `c_body` | Accent kind 1: holds and fades |
| `0c041c3a` | `fx_tick_state11_accent_stretch` | `c_body` | Accent kind 2: stretches upward and darkens |
| `0c041d14` | `fx_tick_state11_accent_follow` | `c_body` | Accent kind 3: follows a fighter part and stretches |
| `0c041dc8` | `fx_tick_state11_accent` | `c_body` | Runs the accent effect by its kind |
| `0c041e14` | `fx_spawn_stage_corner_frame` | `c_body` | Spawns the common model whose corners follow the camera frame |
| `0c0421ee` | `fx_spawn_ground_burst` | `c_body` | Spawns a ground burst that starts a second ring |
| `0c042222` | `fx_spawn_ground_burst_ring` | `c_body` | Spawns the second ring of a ground burst |
| `0c042256` | `fx_ground_burst_set_frame` | `c_body` | Shows the part of one ground burst frame |
| `0c0422b8` | `fx_ground_burst_anim_tick` | `c_body` | Advances the ground burst part animation |
| `0c042304` | `fx_tick_ground_burst` | `c_body` | Stretches, spreads and fades the ground burst |
| `0c04258a` | `fx_integrate_scale_falling_sprite_kind85` | `c_body` | Applies scale velocity and acceleration to effect 042514 |
| `0c042980` | `fx_spawn_dark_smoke_puff` | `c_body` | Spawns one dark translucent smoke puff |
| `0c043132` | `fx_tick_burst_smoke` | `c_body` | Burst slot variant 0: moving smoke flipbook parts |
| `0c043384` | `fx_tick_burst_single_smoke` | `c_body` | Burst slot variant 1: one smoke flipbook part |
| `0c0434cc` | `fx_tick_burst_stage_dust` | `c_body` | Burst slot variant 2: smoke parts tinted for the stage |
| `0c043706` | `fx_tick_burst_slot` | `c_body` | Runs the burst effect by its variant |
| `0c0437d6` | `fx_spawn_falling_random_sprites_count` | `c_body` | Spawns effect 043730 a number of times |
| `0c0437fe` | `fx_move_part_falling_random_sprites` | `c_body` | Moves and accelerates one part of effect 043730 |
| `0c044104` | `fx_integrate_scale_falling_sprite_kind84` | `c_body` | Applies scale velocity and acceleration to effect 044094 |
| `0c0442c0` | `fx_integrate_scale_knockback_sprite` | `c_body` | Applies scale velocity and acceleration to effect 044250 |
| `0c044408` | `fx_spawn_player_afterimage` | `c_body` | Spawns fading copies of a fighter's body parts (white or purple) |
| `0c0445aa` | `fx_tick_player_afterimage` | `c_body` | Fades a fighter afterimage and destroys it |
| `0c0447bc` | `fx_move_rings_item_ring_column` | `c_body` | Grows and fades the four ring parts of effect 04463c |
| `0c044868` | `fx_emit_ring_item_ring_column` | `c_body` | Emits the next ring part of effect 04463c |
| `0c0448f6` | `fx_restart_ring_emitter_item_ring_column` | `c_body` | Resets the ring emitter of effect 04463c and emits the first ring |
| `0c04492c` | `fx_tick_item_ring_column_sequence` | `c_body` | Runs the fall, impact and ring steps of effect 04463c |
| `0c045968` | `fx_scroll_model_uv_capcom_logo_burst` | `c_body` | Scrolls the texture of the model of effect 0457d0 |
| `0c0459d6` | `fx_emit_trail_part_capcom_logo_burst` | `c_body` | Emits the next trail part of effect 0457d0 |
| `0c045a4e` | `fx_fade_trail_parts_capcom_logo_burst` | `c_body` | Fades the trail parts of effect 0457d0 |
| `0c04694c` | `fx_tick_on_player_part` | `c_body` | Ends an effect bound to a fighter part when the attack or motion changes |
| `0c048314` | `fx_draw_sprites_hud_popup_marker` | `c_body` | Moves and draws the eight sprites of effect 048074 |
| `0c048ea0` | `fx_spawn_impact_burst_kind0` | `c_body` | Spawns effect 048c18 as kind 0 |
| `0c048ea4` | `fx_spawn_impact_burst_kind1` | `c_body` | Spawns effect 048c18 as kind 1 |
| `0c049288` | `fx_spawn_perturbed_rows_both_players` | `c_body` | Spawns effect 0492a4 for both players |
| `0c0496f0` | `fx_spawn_on_player_model_part` | `c_body` | Spawns a model effect on a body, face, hand or extra part of a fighter |
| `0c0497fc` | `fx_tick_on_player_model_part` | `c_body` | Ends a fighter model part effect when the attack or motion changes |
| `0c04a8ec` | `fx_spawn_stage_model_fade` | `c_body` | Spawns a fading copy of a stage object model |
| `0c04a9a0` | `fx_stage_model_fade_phase0` | `c_body` | First step of the stage model fade |
| `0c04a9ae` | `fx_stage_model_fade_phase1` | `c_body` | Fades the stage model copy over five frames |
| `0c04a9d2` | `fx_stage_model_fade_phase2` | `c_body` | Destroys the stage model copy |
| `0c04a9d8` | `fx_tick_stage_model_fade` | `c_body` | Runs the stage model fade by phase |
| `0c04add0` | `fx_keyframe_get_alpha` | `c_body` | Interpolates the alpha of a keyframe track |
| `0c04ae50` | `fx_keyframe_get_scale` | `c_body` | Interpolates the three scale values of a keyframe track |
| `0c04aeec` | `fx_tick_keyframed_parts` | `c_body` | Animates effect parts from keyframe tracks |
| `0c04ba14` | `fx_tick_random_offset_task` | `c_body` | Moves and fades eight parts of the random offset effect |
| `0c04c0ea` | `ai_init_slots` | `c_body` | Resets both AI slots and their goals |
| `0c04ca6e` | `ai_get_linked_obj_if_kind6` | `c_body` | Returns the linked class 3 object if its kind is 6 |
| `0c04ca94` | `ai_find_contact_obj_kind7` | `c_body` | Finds a touched class 2 object of kind 7 |
| `0c04cafe` | `ai_find_contact_obj_kind8_16` | `c_body` | Finds a touched class 2 object of kind 8 or 16 |
| `0c04cb50` | `ai_find_contact_obj_kind12` | `c_body` | Finds a touched class 2 object of kind 12 |
| `0c04cc5c` | `ai_get_blocking_contact_side` | `c_body` | Returns the contact side that blocks the way to the opponent |
| `0c04eac4` | `ai_op34_set_flag24` | `c_body` | AI op 34: sets flag 24 of the slot |
| `0c04edbc` | `ai_op18_get_target_stone_mask` | `c_body` | AI op 18: reads the opponent's power stone mask |
| `0c04ef24` | `ai_op57_get_target_state` | `c_body` | AI op 57: reads the opponent's state |
| `0c04fa64` | `ai_op45_set_goal_target` | `c_body` | AI op 45: sets the goal to the opponent position |
| `0c04fc3c` | `ai_op53_set_goal_center` | `c_body` | AI op 53: sets the goal to the stage centre |
| `0c050a12` | `ai_calc_reverse_heading_angle` | `c_body` | Returns the angle opposite to the heading vector |
| `0c052630` | `ai_calc_relative_angle_to_opponent` | `c_body` | Returns the opponent angle relative to the fighter yaw |
| `0c052688` | `ai_get_yaw` | `c_body` | Returns the fighter yaw |
| `0c0526a0` | `game_poll_skip_button` | `c_body` | Tests the confirm buttons of the playing side(s) |
| `0c052da0` | `game_mode0_init_battle` | `c_body` | Battle mode 0: sets up fighters, stage and camera for a battle |
| `0c052e3e` | `game_mode1_start_wait` | `c_body` | Battle mode 1: waits before the fighter intro |
| `0c052f0a` | `game_mode1_intro_poses` | `c_body` | Battle mode 1: plays the fighter intro poses |
| `0c05327e` | `game_mode1_boss_intro` | `c_body` | Battle mode 1: plays the boss intro |
| `0c053434` | `game_mode2_round_announce_start` | `c_body` | Battle mode 2: starts the round announcement |
| `0c0535b4` | `game_mode2_round_announce_countdown` | `c_body` | Battle mode 2: counts down to the fight call |
| `0c053720` | `game_add_round_time_to_total` | `c_body` | Adds the time of the round to the total play time of the winner |
| `0c0537fe` | `game_mode3_battle_step` | `c_body` | Battle mode 3: runs the fight and detects the end of the round |
| `0c053910` | `game_record_round_result` | `c_body` | Stores the result of the round in the win records |
| `0c053b62` | `game_mode3_finish_round` | `c_body` | Battle mode 3: runs the knock-out or time-up ending of a round |
| `0c053dcc` | `game_mode4_protect_winner` | `c_body` | Battle mode 4: keeps the winner untouchable after the round |
| `0c054114` | `game_is_all_stages_cleared` | `c_body` | Tests if the win record is past the last stage |
| `0c05414e` | `game_clear_round_objects` | `c_body` | Clears round objects and restarts the item director |
| `0c05417a` | `game_mode5_select_result` | `c_body` | Battle mode 5: chooses the result scene |
| `0c05426a` | `game_mode5_draw_result` | `c_body` | Battle mode 5: result scene of a drawn round |
| `0c05436c` | `game_mode5_win_pose` | `c_body` | Battle mode 5: win pose of the round winner |
| `0c054664` | `game_mode5_result_dispatch` | `c_body` | Battle mode 5: runs the chosen result scene |
| `0c0546b6` | `game_mode5_continue_menu_start` | `c_body` | Battle mode 5: opens the continue menu |
| `0c0546c6` | `game_mode5_continue_menu_step` | `c_body` | Battle mode 5: runs the continue menu |
| `0c05471c` | `game_mode5_continue_menu_dispatch` | `c_body` | Battle mode 5: dispatches the continue menu steps |
| `0c054760` | `game_flow_select_next` | `c_body` | Chooses the next flow step after a match |
| `0c054870` | `game_flow_to_next_round` | `c_body` | Sends the flow to the next round |
| `0c054886` | `game_flow_to_vs_select` | `c_body` | Sends the flow to the versus character select |
| `0c0548e4` | `game_flow_to_next_stage` | `c_body` | Sends the flow to the next stage |
| `0c054a78` | `game_flow_to_continue` | `c_body` | Sends the flow to the continue screen |
| `0c054ab8` | `game_flow_to_boss_event` | `c_body` | Sends the flow to the boss transformation event |
| `0c054af6` | `game_flow_to_end_menu` | `c_body` | Sends the flow to the end of match menu |
| `0c054b04` | `game_flow_dispatch` | `c_body` | Runs the chosen flow step |
| `0c054b50` | `game_mode5_boss_transform_scene` | `c_body` | Battle mode 5: plays the boss transformation scene |
| `0c054db4` | `game_mode6_advance_a` | `c_body` | Battle mode 6: advances the first step |
| `0c054dc2` | `game_mode6_advance_b` | `c_body` | Battle mode 6: advances the second step |
| `0c054dd0` | `game_mode6_return_to_select` | `c_body` | Battle mode 6: returns to the select screen |
| `0c054e46` | `game_mode7_continue_start` | `c_body` | Battle mode 7: sets up the continue screen |
| `0c0551b4` | `game_mode7_continue_countdown` | `c_body` | Battle mode 7: counts down the continue time |
| `0c0552d0` | `game_mode_handler_7` | `c_body` | Battle mode 7: dispatches the continue screen steps |
| `0c055310` | `game_start_ranking_win_pose` | `c_body` | Starts the win pose used before the ranking entry |
| `0c055562` | `game_frame_noop_hook` | `c_body` | Empty per-frame hook of the battle frame |
| `0c055566` | `pl_update_health_bar` | `c_body` | Eases recoverable health and the red part of the health bar |
| `0c0555b6` | `pl_update_health_bars_both` | `c_body` | Updates the health bars of both fighters |
| `0c0555c4` | `game_is_battle_active` | `c_body` | Tests if the fight itself is running (mode 3, step 0) |
| `0c0555dc` | `game_should_end_effects` | `c_body` | Tests if running effects must end because the round is over |
| `0c055634` | `game_is_win_pose_over` | `c_body` | Tests if the win pose is over |
| `0c05564e` | `game_is_boss_event_active` | `c_body` | Tests if the boss transformation event is running |
| `0c05566a` | `game_is_any_player_down` | `c_body` | Tests if any fighter has no health left |
| `0c055686` | `game_update_power_form_bgm` | `c_body` | Switches the music when a fighter enters or leaves the power form |
| `0c055782` | `save_unlock_set0_by_clear_count` | `c_body` | Unlocks extras set 0 by the number of clears |
| `0c0557d6` | `save_unlock_set2_by_clear_count` | `c_body` | Unlocks extras set 2 by the number of clears |
| `0c055838` | `save_unlock_set1_by_clears` | `c_body` | Unlocks extras set 1 by clear conditions |
| `0c0558ac` | `save_unlock_set3_4_by_character` | `c_body` | Unlocks extras sets 3 and 4 by the cleared character |
| `0c05590c` | `save_record_character_clear` | `c_body` | Records a clear with a character and updates the unlocks |
| `0c0593e0` | `obj_update_matrices_class` | `c_body` | Rebuilds the matrices of all objects of a class |
| `0c05941e` | `obj_update_matrices_displaced` | `c_body` | Rebuilds the matrices of objects pushed during this frame |
| `0c0597ce` | `game_init_cpu_level` | `c_body` | Sets the starting CPU level from the options |
| `0c05986c` | `game_clamp_cpu_level_raise` | `c_body` | Raises the CPU level within its limit |
| `0c059934` | `game_clamp_cpu_level_lower` | `c_body` | Lowers the CPU level within its limit |
| `0c059b04` | `pl_gauge_on_clock_tick` | `c_body` | Clock tick hook of the CPU level gauge |
| `0c059b08` | `pl_gauge_on_cpu_state10_a` | `c_body` | Adjusts the gauge when the CPU is in state 10 (first case) |
| `0c059b1a` | `pl_gauge_on_cpu_state10_b` | `c_body` | Adjusts the gauge when the CPU is in state 10 (second case) |
| `0c059b48` | `pl_gauge_on_cpu_state11_12_a` | `c_body` | Adds 2 to the gauge when the CPU is in state 11 or 12 |
| `0c059b5a` | `pl_gauge_on_cpu_state11_12_b` | `c_body` | Adds 4 to the gauge when the CPU is in state 11 or 12 |
| `0c059bf8` | `pl_gauge_adjust_by_table` | `c_body` | Adjusts the gauge by a table value |
| `0c059c44` | `pl_deform_find_neighbors` | `c_body` | Finds the neighbour vertices of a deformed model part |
| `0c059cec` | `pl_deform_extract_vertices` | `c_body` | Copies the vertices of a model part to the deform buffer |
| `0c059d7e` | `pl_deform_init_player` | `c_body` | Sets up the deform buffers of a fighter |
| `0c05a138` | `pl_deform_init_all` | `c_body` | Sets up the deform buffers of both fighters |
| `0c05a164` | `pl_deform_apply` | `c_body` | Writes the deformed vertices back to the model |
| `0c05a6e8` | `pl_weld_model_seams` | `c_body` | Joins the vertices of neighbouring model parts |
| `0c05a96c` | `item_spawn_weapon` | `c_body` | Spawns a weapon item from a chest |
| `0c05b188` | `item_held_noop` | `c_body` | Empty held step shared by items |
| `0c05b18c` | `item_tick_mode15_action` | `c_body` | Runs the special use (mode 15) of an item |
| `0c05b400` | `item_tick_mode15_emit` | `c_body` | Emits the effects of an item in mode 15 |
| `0c05b9a4` | `item_bomb_held_init` | `c_body` | Bomb: starts the held mode |
| `0c05b9e4` | `item_bomb_held_noop` | `c_body` | Bomb: empty held step |
| `0c05ba04` | `item_bomb_sync_parts` | `c_body` | Bomb: updates the fuse and flame parts |
| `0c05ba30` | `item_bomb_tick` | `c_body` | Tick of the bomb items (kinds 7-9) |
| `0c05bbc8` | `item_bomb_tick_free` | `c_body` | Bomb: lying on the ground |
| `0c05bcde` | `item_bomb_tick_thrown` | `c_body` | Bomb: thrown flight |
| `0c05c07a` | `item_bomb_explode` | `c_body` | Bomb: explodes and spawns the blast |
| `0c05c118` | `item_kind1_tick` | `c_body` | Tick of item kind 1 |
| `0c05c1c0` | `item_kind1_free_init` | `c_body` | Item kind 1: starts lying on the ground |
| `0c05c220` | `item_kind1_free_idle` | `c_body` | Item kind 1: lying on the ground |
| `0c05c370` | `item_kind1_tick_held` | `c_body` | Item kind 1: held mode dispatcher |
| `0c05c3be` | `item_kind1_held_init` | `c_body` | Item kind 1: starts the held mode |
| `0c05c44e` | `item_kind1_held_noop` | `c_body` | Item kind 1: empty held step |
| `0c05c452` | `item_kind1_tick_use` | `c_body` | Item kind 1: use mode dispatcher |
| `0c05c4ea` | `item_kind1_use_init` | `c_body` | Item kind 1: starts the use mode |
| `0c05c6e0` | `item_kind10_update_flame` | `c_body` | Item kind 10: updates the flame part |
| `0c05c728` | `item_kind10_tick` | `c_body` | Tick of item kind 10 |
| `0c05cb42` | `obj_spawn_power_stone_knocked_out` | `c_body` | Spawns a power stone knocked out of a fighter |
| `0c05cb46` | `obj_spawn_power_stone_at` | `c_body` | Spawns a power stone at a position |
| `0c05cb5c` | `obj_launch_power_stone` | `c_body` | Launches a power stone with a velocity |
| `0c05cdb2` | `obj_power_stone_tick_free` | `c_body` | Free power stone: dispatches its steps |
| `0c05ceea` | `obj_power_stone_fly` | `c_body` | Free power stone: flight until it lands |
| `0c05cff8` | `obj_power_stone_idle` | `c_body` | Free power stone: waits on the ground |
| `0c05d0d8` | `obj_power_stone_vanish` | `c_body` | Free power stone: disappears |
| `0c05d1cc` | `obj_power_stone_noop` | `c_body` | Free power stone: empty step |
| `0c05d1d0` | `obj_power_stone_is_available` | `c_body` | Tests if a power stone can be picked up |
| `0c05d1ea` | `obj_power_stone_is_near_fighter` | `c_body` | Tests if a power stone is near a fighter |
| `0c05d254` | `item_chest_fade_near_camera` | `c_body` | Fades a chest that is close to the camera |
| `0c05d4e4` | `item_chest_tick` | `c_body` | Tick of the treasure chest |
| `0c05d536` | `item_chest_appear` | `c_body` | Chest: appears |
| `0c05d594` | `item_chest_wait_and_open` | `c_body` | Chest: waits and opens when hit |
| `0c05d8c4` | `item_kind11_tick` | `c_body` | Tick of item kind 11 |
| `0c05d970` | `item_kind11_free_init` | `c_body` | Item kind 11: starts lying on the ground |
| `0c05d9d4` | `item_kind11_free_idle` | `c_body` | Item kind 11: lying on the ground |
| `0c05db2c` | `item_kind11_tick_held` | `c_body` | Item kind 11: held mode dispatcher |
| `0c05db76` | `item_kind11_held_init` | `c_body` | Item kind 11: starts the held mode |
| `0c05dbf4` | `item_kind11_held_noop` | `c_body` | Item kind 11: empty held step |
| `0c05dc20` | `item_kind12_tick` | `c_body` | Tick of item kind 12 |
| `0c05dd00` | `item_kind12_free_init` | `c_body` | Item kind 12: starts lying on the ground |
| `0c05dd38` | `item_kind12_free_idle` | `c_body` | Item kind 12: lying on the ground |
| `0c05dea2` | `item_kind12_tick_held` | `c_body` | Item kind 12: held mode dispatcher |
| `0c05deec` | `item_kind12_held_init` | `c_body` | Item kind 12: starts the held mode |
| `0c05df96` | `item_kind12_held_noop` | `c_body` | Item kind 12: empty held step |
| `0c05dfd4` | `item_kind12_tick_use` | `c_body` | Item kind 12: use mode dispatcher |
| `0c05e01e` | `item_kind12_use_init` | `c_body` | Item kind 12: starts the use mode |
| `0c05e06e` | `item_kind12_use_stretch` | `c_body` | Item kind 12: stretches the model while in use |
| `0c05e118` | `item_gun_tick` | `c_body` | Tick of the gun item (kind 13) |
| `0c05e20c` | `item_gun_free_init` | `c_body` | Gun: starts lying on the ground |
| `0c05e244` | `item_gun_free_idle` | `c_body` | Gun: lying on the ground |
| `0c05e3b8` | `item_gun_tick_held` | `c_body` | Gun: held mode dispatcher |
| `0c05e424` | `item_gun_held_init` | `c_body` | Gun: starts the held mode |
| `0c05e4e8` | `item_gun_held_noop` | `c_body` | Gun: empty held step |
| `0c05e4ec` | `item_gun_tick_firing` | `c_body` | Gun: firing mode dispatcher |
| `0c05e564` | `item_gun_firing_init` | `c_body` | Gun: starts firing |
| `0c05e59e` | `item_gun_firing_step` | `c_body` | Gun: fires shots and counts the ammunition |
| `0c05e9d2` | `item_gun_tick_thrown` | `c_body` | Gun: thrown flight |
| `0c05eb84` | `item_pickup_tick` | `c_body` | Tick of the pickup items (kinds 15-17) |
| `0c05ec26` | `item_pickup_free_init` | `c_body` | Pickup: starts lying on the ground |
| `0c05ec88` | `item_pickup_free_idle` | `c_body` | Pickup: lying on the ground |
| `0c05ed92` | `item_pickup_tick_consumed` | `c_body` | Pickup: applies its effect and disappears |
| `0c05eed2` | `fxslot_init_all` | `c_body` | Initialises all light slots |
| `0c05ef8c` | `fxslot_start_player_light` | `c_body` | Starts a light bound to a fighter |
| `0c05f0b8` | `fxslot_start_stage_light` | `c_body` | Starts a light of the stage |
| `0c05f136` | `gfx_fog_disable` | `c_body` | Turns the fog off |
| `0c05f194` | `gfx_fog_set_default_ramp` | `c_body` | Sets the default fog density ramp |
| `0c05f20e` | `gfx_fog_set_ramp` | `c_body` | Sets a fog density ramp |
| `0c05f2d4` | `fxslot_setup_scene_lights` | `c_body` | Sets up the lights of a scene |
| `0c05f4cc` | `fxslot_start_keyed_light` | `c_body` | Starts a light driven by colour keys |
| `0c05f56e` | `fxslot_start_keyed_light_preset` | `c_body` | Starts a keyed light from a preset |
| `0c05f59c` | `fxslot_start_point_light` | `c_body` | Starts a moving point light |
| `0c05f68c` | `fxslot_start_point_light_preset` | `c_body` | Starts a point light from a preset |
| `0c05f6d8` | `fxslot_tick_keyed` | `c_body` | Tick of a keyed light slot |
| `0c05f85a` | `fxslot_tick_moving` | `c_body` | Tick of a moving light slot |
| `0c05f952` | `fxslot_update_all` | `c_body` | Updates all light slots |
| `0c05fbee` | `fxslot_start_dim` | `c_body` | Starts dimming the scene lights |
| `0c05fc00` | `fxslot_stop_dim` | `c_body` | Stops dimming the scene lights |
| `0c05fc08` | `fxslot_start_long_dim` | `c_body` | Starts the long dimming of the scene lights |
| `0c05fc1c` | `fxslot_stop_long_dim` | `c_body` | Stops the long dimming of the scene lights |
| `0c061094` | `sys_debug_print_load_error` | `ps2_exact` | Prints a load error on the debug screen |
| `0c0612f4` | `res_unpack_rle` | `ps2_exact` | Unpacks a run-length packed file |
| `0c0613c4` | `res_unpack_rle_literal` | `ps2_exact` | Copies a literal run of the packed data |
| `0c061400` | `res_unpack_rle_repeat` | `ps2_exact` | Expands a repeat run of the packed data |
| `0c061444` | `sys_init_display` | `c_body` | Initialises the display |
| `0c06144e` | `sys_blank_screen_black` | `c_body` | Shows a black screen |
| `0c061472` | `sys_blank_screen_white` | `c_body` | Shows a white screen |
| `0c06148a` | `sys_poll_disc_tray` | `ps2_exact` | Checks the disc tray and restarts when it opens |
| `0c0614fc` | `sys_gd_error_callback` | `c_body` | Error callback of the disc file system |
| `0c061f9c` | `game_request_exit` | `c_body` | Requests the exit from the running game mode |
| `0c06231c` | `obj_part_change_model` | `c_body` | Changes the model of an object part |
| `0c0623a6` | `obj_part_set_model_with_pose` | `c_body` | Sets the model of an object part and keeps its pose |
| `0c062436` | `obj_part_set_model_only` | `c_body` | Sets only the model pointer of an object part |
| `0c06244a` | `obj_part_set_model_reset_pose` | `c_body` | Sets the model of an object part and resets its pose |
| `0c0624c4` | `mdl_slot_set_model` | `c_body` | Sets the model of a model slot |
| `0c0624ea` | `pl_init_model_parts` | `c_body` | Initialises the model parts of a fighter |
| `0c062cf4` | `hit_load_player_table` | `c_body` | Loads the hit table of a fighter |
| `0c062d78` | `hit_load_object_table` | `c_body` | Loads the hit table of the stage objects |
| `0c062da2` | `dbgedit_player_load_noop_stub_a` | `c_body` | Empty fighter load hook of the debug editor (first) |
| `0c062da6` | `dbgedit_player_load_noop_stub_b` | `c_body` | Empty fighter load hook of the debug editor (second) |
| `0c062de8` | `pl_sway_reset` | `c_body` | Resets the swaying parts of a fighter |
| `0c062f10` | `pl_sway_update` | `c_body` | Updates the swaying parts of a fighter |
| `0c063318` | `pl_near_obj_set_mode12` | `c_body` | Sets the near object to mode 12 |
| `0c06336c` | `pl_near_obj_set_mode11` | `c_body` | Sets the near object to mode 11 |
| `0c0633c0` | `pl_near_obj_set_mode10` | `c_body` | Sets the near object to mode 10 |
| `0c063428` | `pl_held_item_set_mode15` | `c_body` | Sets the held item to mode 15 (special use) |
| `0c063468` | `pl_held_item_fire` | `c_body` | Sets the held item to mode 14 (fire) |
| `0c0634b4` | `pl_held_item_release` | `c_body` | Releases the held item (mode 4) |
| `0c0634f4` | `pl_mode01_03_update_v0` | `c_body` | Modes 1 and 3: update, variant 0 |
| `0c063570` | `pl_mode01_03_enter_v1` | `c_body` | Modes 1 and 3: enter, variant 1 |
| `0c06358e` | `pl_mode01_03_update_v1` | `c_body` | Modes 1 and 3: update, variant 1 |
| `0c0638a0` | `pl_mode04_phase0` | `c_body` | Mode 4 phase 0: rises, then starts the dive |
| `0c0638fe` | `pl_mode04_phase1` | `c_body` | Mode 4 phase 1: dives and homes on the opponent below |
| `0c063a12` | `pl_mode04_phase2` | `c_body` | Mode 4 phase 2: stays on the opponent |
| `0c063b38` | `pl_mode04_phase3` | `c_body` | Mode 4 phase 3: jumps off |
| `0c063bb8` | `pl_mode04_phase4` | `c_body` | Mode 4 phase 4: falls and lands |
| `0c063fd2` | `pl_mode06_update_obj_mode10` | `c_body` | Mode 6: update with the object in mode 10 |
| `0c064014` | `pl_mode06_update_obj_mode12` | `c_body` | Mode 6: update with the object in mode 12 |
| `0c064056` | `pl_mode06_update_obj_mode11` | `c_body` | Mode 6: update with the object in mode 11 |
| `0c0641a0` | `pl_set_jump_to_opponent` | `c_body` | Sets the velocity of a jump that reaches the opponent |
| `0c06428a` | `pl_mode07_phase0` | `c_body` | Mode 7 phase 0: waits, then jumps at the opponent |
| `0c064534` | `pl_mode07_phase2` | `c_body` | Mode 7 phase 2: turns to the opponent while landing |
| `0c0645a0` | `pl_mode07_phase3` | `c_body` | Mode 7 phase 3: waits for the end of the motion |
| `0c0645ee` | `pl_mode10_alt_enter` | `c_body` | Mode 10 enter of characters 4, 5, 9 and power forms |
| `0c0645f6` | `pl_mode10_alt_phase0` | `c_body` | Mode 10 alternative, phase 0 |
| `0c06469e` | `pl_mode10_alt_phase1` | `c_body` | Mode 10 alternative, phase 1 |
| `0c0646da` | `pl_mode10_alt_phase2` | `c_body` | Mode 10 alternative, phase 2 |
| `0c0646fe` | `pl_mode10_alt_update` | `c_body` | Mode 10 update of characters 4, 5, 9 and power forms |
| `0c0647f0` | `pl_mode10_phase0` | `c_body` | Mode 10 phase 0 |
| `0c0648d4` | `pl_mode10_phase1` | `c_body` | Mode 10 phase 1 |
| `0c064a1c` | `pl_mode10_dive_phase0` | `c_body` | Unused mode 10 dive: aims at the opponent and starts the dive |
| `0c064b7c` | `pl_mode10_dive_phase1` | `c_body` | Unused mode 10 dive: flight until landing or a hit |
| `0c064c66` | `pl_mode10_dive_phase2` | `c_body` | Unused mode 10 dive: ends in the fall state |
| `0c065214` | `pl_mode08_09_update_v0` | `c_body` | Modes 8 and 9: update, variant 0 |
| `0c0653c8` | `pl_mode11_phase1` | `c_body` | Mode 11 phase 1 |
| `0c06680a` | `pl_mode15_cls15_f1_phase1` | `c_body` | Mode 15, held item class 15, phase 1 |
| `0c066dc8` | `pl_mode15_cls14_f1_phase1` | `c_body` | Mode 15, held item class 14, phase 1 |
| `0c067e1c` | `pl_falcon_attack_kind24_start` | `c_body` | Falcon power attacks 2 and 4: spends gauge and starts the whirl |
| `0c068216` | `pl_falcon_attack_kind13_phase0` | `c_body` | Falcon power attacks 1 and 3, phase 0: spends gauge and starts |
| `0c068284` | `pl_falcon_attack_kind13_phase1` | `c_body` | Falcon power attacks 1 and 3, phase 1 |
| `0c068304` | `pl_falcon_attack_kind13_phase2` | `c_body` | Falcon power attacks 1 and 3, phase 2 |
| `0c068488` | `pl_falcon_attack_kind68_check_passed_target` | `c_body` | Falcon power attacks 6 and 8: tests if the target was passed |
| `0c068558` | `pl_falcon_bounce_off_contact` | `c_body` | Turns Falcon away from a touched wall or floor |
| `0c069414` | `pl_falcon_victim_phase0` | `c_body` | Falcon throw victim, phase 0 |
| `0c06a098` | `pl_ryoma_mode10_phase0` | `c_body` | Ryoma mode 10 phase 0 |
| `0c06a146` | `pl_ryoma_mode10_phase1` | `c_body` | Ryoma mode 10 phase 1 |
| `0c06a680` | `pl_ryoma_mode01_03_update` | `c_body` | Ryoma modes 1 and 3: picks the update variant |
| `0c06a69e` | `pl_ryoma_attack_init` | `c_body` | Ryoma attack start: dispatches by move mode |
| `0c06a8ac` | `pl_ryoma_attack_update` | `c_body` | Ryoma attack update: dispatches by move mode |
| `0c06acec` | `pl_ryoma_attack_dispatch` | `c_body` | Ryoma power form attacks: dispatches by attack kind |
| `0c06b13a` | `pl_ryoma_attack_kind68_phase0` | `c_body` | Ryoma power attacks 6 and 8, phase 0 |
| `0c06b4c0` | `pl_ryoma_attack_kind68_phase3` | `c_body` | Ryoma power attacks 6 and 8, phase 3 |
| `0c06b5b2` | `pl_ryoma_attack_kind3_start_slash` | `c_body` | Ryoma power attack 3: starts a hop slash |
| `0c06b630` | `pl_ryoma_attack_kind3_phase1` | `c_body` | Ryoma power attack 3, phase 1: slash effects by frame |
| `0c06b868` | `pl_ryoma_buttons_held` | `c_body` | Tests held attack buttons for Ryoma specials |
| `0c06b8ee` | `pl_ryoma_step_blade_trail_table` | `c_body` | Spawns blade trail effects from a frame table |
| `0c06b98c` | `pl_ryoma_attack_kind2_phase1` | `c_body` | Ryoma power attack 2, phase 1 |
| `0c06baec` | `pl_ryoma_attack_kind2_phase3` | `c_body` | Ryoma power attack 2, phase 3 |
| `0c06bccc` | `pl_ryoma_attack_kind4_phase0` | `c_body` | Ryoma power attack 4, phase 0 |
| `0c06bd5e` | `pl_ryoma_attack_kind4_phase1` | `c_body` | Ryoma power attack 4, phase 1 |
| `0c06be24` | `pl_ryoma_attack_kind4_phase2` | `c_body` | Ryoma power attack 4, phase 2 |
| `0c06be98` | `pl_ryoma_attack_kind4_phase3` | `c_body` | Ryoma power attack 4, phase 3 |
| `0c06bf90` | `pl_ryoma_attack_kind4_phase4` | `c_body` | Ryoma power attack 4, phase 4 |
| `0c06c15e` | `pl_ryoma_attack_kind5_phase0` | `c_body` | Ryoma power attack 5, phase 0 |
| `0c06c1c8` | `pl_ryoma_attack_kind5_phase1` | `c_body` | Ryoma power attack 5, phase 1 |
| `0c06c2ac` | `pl_ryoma_attack_kind5_phase2` | `c_body` | Ryoma power attack 5, phase 2 |
| `0c06c348` | `pl_ryoma_attack_kind7_phase0` | `c_body` | Ryoma power attack 7, phase 0 |
| `0c06c3a8` | `pl_ryoma_attack_kind7_phase1` | `c_body` | Ryoma power attack 7, phase 1 |
| `0c06c4e0` | `pl_ryoma_attack_kind7_phase2` | `c_body` | Ryoma power attack 7, phase 2 |
| `0c06c7b4` | `pl_ryoma_state12_init` | `c_body` | Ryoma state 12: start |
| `0c06c852` | `pl_ryoma_state12_form0_step` | `c_body` | Ryoma state 12: step without the transformation effects |
| `0c06c8b0` | `pl_ryoma_state12_form1_step` | `c_body` | Ryoma state 12: step with the transformation effects |
| `0c06c964` | `pl_ryoma_state31_init` | `c_body` | Ryoma state 31 table entry: start |
| `0c06c9cc` | `pl_ryoma_state31_step` | `c_body` | Ryoma state 31 table entry: step |
| `0c06cab4` | `pl_ryoma_action21_phase0` | `c_body` | Ryoma action 21, phase 0 |
| `0c06cb36` | `pl_ryoma_action21_phase1` | `c_body` | Ryoma action 21, phase 1 |
| `0c06d42e` | `pl_ryoma_special3_phase0` | `c_body` | Ryoma throw 3, phase 0 |
| `0c06d4f8` | `pl_ryoma_special3_phase1` | `c_body` | Ryoma throw 3, phase 1 |
| `0c06d570` | `pl_ryoma_special3_phase2` | `c_body` | Ryoma throw 3, phase 2 |
| `0c06d5dc` | `pl_ryoma_victim_phase0` | `c_body` | Ryoma throw victim, phase 0 |
| `0c06d630` | `pl_ryoma_victim_phase1` | `c_body` | Ryoma throw victim, phase 1 |
| `0c06d66a` | `pl_ryoma_victim_phase2` | `c_body` | Ryoma throw victim, phase 2 |
| `0c06d7d2` | `pl_ryoma_victim_phase3` | `c_body` | Ryoma throw victim, phase 3 |
| `0c06e004` | `pl_wangtang_attack_init` | `c_body` | Wang Tang attack start: dispatches by move mode |
| `0c06e2c0` | `pl_wangtang_attack_update` | `c_body` | Wang Tang attack update: dispatches by move mode |
| `0c06e444` | `pl_wangtang_mode04_phase0` | `c_body` | Wang Tang mode 4 phase 0 |
| `0c06e49c` | `pl_wangtang_mode04_phase1` | `c_body` | Wang Tang mode 4 phase 1 |
| `0c06e59c` | `pl_wangtang_mode04_phase2` | `c_body` | Wang Tang mode 4 phase 2 |
| `0c06e668` | `pl_wangtang_mode04_phase3` | `c_body` | Wang Tang mode 4 phase 3 |
| `0c06e704` | `pl_wangtang_mode04_phase4` | `c_body` | Wang Tang mode 4 phase 4 |
| `0c06e7d4` | `pl_wangtang_mode04_phase5` | `c_body` | Wang Tang mode 4 phase 5 |
| `0c06e904` | `pl_wangtang_mode04_phase6` | `c_body` | Wang Tang mode 4 phase 6 |
| `0c06e984` | `pl_wangtang_mode04_update` | `c_body` | Wang Tang mode 4 phase dispatcher |
| `0c06eb82` | `pl_wangtang_mode07_phase0` | `c_body` | Wang Tang mode 7 phase 0 |
| `0c06ecde` | `pl_wangtang_special3_phase0` | `c_body` | Wang Tang throw 3, phase 0 |
| `0c06f098` | `pl_wangtang_mode10_phase0` | `c_body` | Wang Tang mode 10 phase 0 |
| `0c06f160` | `pl_wangtang_mode10_phase1` | `c_body` | Wang Tang mode 10 phase 1 |
| `0c06f440` | `pl_wangtang_dash_punch_run` | `c_body` | Unused Wang Tang dash punch: steers and runs until a hit or time-out |
| `0c06f4f0` | `pl_wangtang_dash_punch_hit` | `c_body` | Unused Wang Tang dash punch: motion after a hit |
| `0c06f52e` | `pl_wangtang_dash_punch_recover` | `c_body` | Unused Wang Tang dash punch: recovery motion |
| `0c06f56c` | `pl_wangtang_rapid_kick_start` | `c_body` | Unused Wang Tang rapid kicks: dash start |
| `0c06f600` | `pl_wangtang_rapid_kick_lift` | `c_body` | Unused Wang Tang rapid kicks: dash end and lift off |
| `0c06f6ca` | `pl_wangtang_rapid_kick_loop` | `c_body` | Unused Wang Tang rapid kicks: repeats kicks while the button is pressed |
| `0c06f818` | `pl_wangtang_rapid_kick_land` | `c_body` | Unused Wang Tang rapid kicks: fall and landing |
| `0c06f8a8` | `pl_wangtang_ground_shot_start` | `c_body` | Unused Wang Tang shot: stops and starts motion 96 |
| `0c06fa2e` | `pl_wangtang_attack_kind68_phase0` | `c_body` | Wang Tang power attacks 6 and 8, phase 0 |
| `0c06faa0` | `pl_wangtang_attack_kind68_phase1` | `c_body` | Wang Tang power attacks 6 and 8, phase 1 |
| `0c06fb22` | `pl_wangtang_attack_kind68_phase2` | `c_body` | Wang Tang power attacks 6 and 8, phase 2 |
| `0c06fc84` | `pl_wangtang_attack_kind68_phase3` | `c_body` | Wang Tang power attacks 6 and 8, phase 3 |
| `0c06ff9c` | `pl_wangtang_attack_kind68_phase4` | `c_body` | Wang Tang power attacks 6 and 8, phase 4 |
| `0c0700c4` | `pl_wangtang_attack_kind68_phase5` | `c_body` | Wang Tang power attacks 6 and 8, phase 5 |
| `0c07030a` | `pl_wangtang_attack_kind68_phase6` | `c_body` | Wang Tang power attacks 6 and 8, phase 6 |
| `0c070414` | `pl_wangtang_attack_kind68_phase7` | `c_body` | Wang Tang power attacks 6 and 8, phase 7 |
| `0c070480` | `pl_wangtang_attack_kind68_phase8` | `c_body` | Wang Tang power attacks 6 and 8, phase 8 |
| `0c0704f4` | `pl_wangtang_attack_kind68_phase9` | `c_body` | Wang Tang power attacks 6 and 8, phase 9: ends the action |
| `0c070598` | `pl_wangtang_attack_kind13_phase0` | `c_body` | Wang Tang power attacks 1 and 3, phase 0: spends gauge |
| `0c070618` | `pl_wangtang_attack_kind13_phase1` | `c_body` | Wang Tang power attacks 1 and 3, phase 1 |
| `0c07080e` | `pl_wangtang_attack_kind13_phase2` | `c_body` | Wang Tang power attacks 1 and 3, phase 2 |
| `0c070a06` | `pl_wangtang_attack_kind13_phase3` | `c_body` | Wang Tang power attacks 1 and 3, phase 3 |
| `0c070b98` | `pl_wangtang_aimed_shot_start` | `c_body` | Unused Wang Tang aimed shots: stops and starts motion 96 |
| `0c070bf4` | `pl_wangtang_aimed_shot_first` | `c_body` | Unused Wang Tang aimed shots: aims, fires shot 0 and tests for the next |
| `0c070d3c` | `pl_wangtang_aimed_shot_second` | `c_body` | Unused Wang Tang aimed shots: aims, fires shot 1 and tests for the next |
| `0c070e84` | `pl_wangtang_aimed_shot_last` | `c_body` | Unused Wang Tang aimed shots: aims and fires shot 2 |
| `0c070f52` | `pl_wangtang_attack_kind57_phase0` | `c_body` | Wang Tang power attacks 5 and 7, phase 0 |
| `0c070fd0` | `pl_wangtang_attack_kind57_phase1` | `c_body` | Wang Tang power attacks 5 and 7, phase 1 |
| `0c0710a8` | `pl_wangtang_attack_kind57_phase2` | `c_body` | Wang Tang power attacks 5 and 7, phase 2 |
| `0c0711b4` | `pl_wangtang_attack_kind57_phase3` | `c_body` | Wang Tang power attacks 5 and 7, phase 3 |
| `0c071d0e` | `pl_wangtang_victim_phase0` | `c_body` | Wang Tang throw victim, phase 0 |
| `0c0732d8` | `pl_jack_mode12_jump_at_opponent` | `c_body` | Jack mode 12: waits, then jumps at the opponent |
| `0c0734a8` | `pl_jack_mode12_phase3` | `c_body` | Jack mode 12 phase 3: falls and lands |
| `0c058f44` | `game_clear_unread_work_block` | `c_body` | Clears a 96 byte block (0c7f2998) that nothing else in the program refers to |
| `0c073744` | `pl_jack_stretch_combo_hold_a` | `c_body` | Unused Jack stretch punch combo: holds the first punch for a few frames |
| `0c073778` | `pl_jack_stretch_combo_retract_a` | `c_body` | Unused Jack stretch punch combo: shortens arm A |
| `0c073814` | `pl_jack_stretch_combo_switch_to_b` | `c_body` | Unused Jack stretch punch combo: shortens arm A and stretches arm B |
| `0c0738cc` | `pl_jack_stretch_combo_hold_b` | `c_body` | Unused Jack stretch punch combo: holds the second punch |
| `0c073920` | `pl_jack_stretch_combo_retract_b` | `c_body` | Unused Jack stretch punch combo: shortens arm B |
| `0c07399e` | `pl_jack_stretch_combo_switch_to_a` | `c_body` | Unused Jack stretch punch combo: shortens arm B, stretches arm A and starts motion -98 |
| `0c073a84` | `pl_jack_stretch_combo_hold_last` | `c_body` | Unused Jack stretch punch combo: holds the last punch |
| `0c073ab8` | `pl_jack_stretch_combo_retract_last` | `c_body` | Unused Jack stretch punch combo: shortens arm A after the last punch |
| `0c073b30` | `pl_jack_stretch_combo_land` | `c_body` | Unused Jack stretch punch combo: moves until landing or the end of the motion |
| `0c073b6e` | `pl_jack_stretch_combo_end` | `c_body` | Unused Jack stretch punch combo: turns around and ends the action |
| `0c073bd4` | `pl_jack_mode11_start_dash` | `c_body` | Jack mode 11 phase 0: aims at the opponent and starts the punch dash |
| `0c073d0c` | `pl_jack_mode11_stretch_arm_a` | `c_body` | Jack mode 11 phases 1 and 9: waits, then stretches arm A |
| `0c073da2` | `pl_jack_mode11_reset_arms_a` | `c_body` | Jack mode 11 phases 2 and 10: waits, then resets both arms |
| `0c073e54` | `pl_jack_mode11_stretch_arm_b` | `c_body` | Jack mode 11 phases 3 and 11: waits, then stretches arm B |
| `0c073eea` | `pl_jack_mode11_reset_arms_b` | `c_body` | Jack mode 11 phases 4 and 12: waits, then resets both arms |
| `0c073f9c` | `pl_jack_mode11_stretch_arm_a_again` | `c_body` | Jack mode 11 phases 5 and 13: waits, then stretches arm A |
| `0c074032` | `pl_jack_mode11_reset_arms_long_a` | `c_body` | Jack mode 11 phases 6 and 14: waits, then resets both arms for seven frames |
| `0c0740e4` | `pl_jack_mode11_stretch_arm_b_again` | `c_body` | Jack mode 11 phases 7 and 15: waits, then stretches arm B |
| `0c07417a` | `pl_jack_mode11_reset_arms_long_b` | `c_body` | Jack mode 11 phases 8 and 16: waits, then resets both arms for seven frames |
| `0c07422c` | `pl_jack_mode11_start_end_motion` | `c_body` | Jack mode 11 phase 17: starts the end motion |
| `0c074266` | `pl_jack_mode11_land` | `c_body` | Jack mode 11 phase 18: moves until landing or the end of the motion |
| `0c0742a4` | `pl_jack_mode11_finish` | `c_body` | Jack mode 11 phase 19: turns around and ends the action |
| `0c076674` | `pl_jack_state12_phase0` | `c_body` | Jack state 12 table entry: starts motion bank 3 |
| `0c07669e` | `pl_jack_state12_phase1` | `c_body` | Jack state 12 table entry: waits for the end of the motion |
| `0c0766f0` | `pl_jack_state31_phase0` | `c_body` | Jack state 31 table entry: starts motion 7 of bank 3 |
| `0c076c6c` | `pl_jack_victim_phase0` | `c_body` | Jack throw victim, phase 0: waits until the thrower lets go |
| `0c07743e` | `pl_gunrock_stop_attack_voice` | `c_body` | Plays voice 49 once when Gunrock leaves the power attack state |
| `0c077824` | `pl_gunrock_mode04_phase0` | `c_body` | Gunrock mode 4 phase 0: rises, then drops straight down |
| `0c077a48` | `pl_gunrock_mode04_update` | `c_body` | Gunrock mode 4 phase dispatcher |
| `0c077cc8` | `pl_gunrock_mode08_09_shrink_arms` | `c_body` | Gunrock modes 8 and 9: shrinks both arms back while the motion ends |
| `0c077db2` | `pl_gunrock_mode08_09_phase_dispatch` | `c_body` | Gunrock modes 8 and 9: phase dispatcher of variant 0 |
| `0c077dd4` | `pl_gunrock_mode08_09_update` | `c_body` | Gunrock modes 8 and 9: picks the update variant |
| `0c077eba` | `pl_gunrock_mode11_update` | `c_body` | Gunrock mode 11 phase dispatcher |
| `0c07823c` | `pl_gunrock_mode01_03_update` | `c_body` | Gunrock modes 1 and 3: picks the update variant |
| `0c0793ee` | `pl_gunrock_state12_phase0` | `c_body` | Gunrock state 12 table entry: starts motion bank 3 |
| `0c079418` | `pl_gunrock_state12_phase1` | `c_body` | Gunrock state 12 table entry: waits for the end of the motion |
| `0c07946a` | `pl_gunrock_state31_phase0` | `c_body` | Gunrock state 31 table entry: starts motion 7 of bank 3 |
| `0c079530` | `pl_gunrock_special0_phase0` | `c_body` | Gunrock throw 0, phase 0: grabs the opponent |
| `0c0795fa` | `pl_gunrock_special0_phase1` | `c_body` | Gunrock throw 0, phase 1: starts the lift motions |
| `0c0796b8` | `pl_gunrock_special0_phase2` | `c_body` | Gunrock throw 0, phase 2: slams the opponent |
| `0c0797ec` | `pl_gunrock_special0_phase3` | `c_body` | Gunrock throw 0, phase 3: deals the damage and ends |
| `0c0798a4` | `pl_gunrock_special2_phase0` | `c_body` | Gunrock throw 2, phase 0: grabs the opponent |
| `0c07997a` | `pl_gunrock_special2_phase1` | `c_body` | Gunrock throw 2, phase 1: drops the opponent |
| `0c079a14` | `pl_gunrock_special2_phase2` | `c_body` | Gunrock throw 2, phase 2: starts his own fall |
| `0c079a5c` | `pl_gunrock_special2_phase3` | `c_body` | Gunrock throw 2, phase 3: falls and lands |
| `0c079a9c` | `pl_gunrock_special2_phase4` | `c_body` | Gunrock throw 2, phase 4: waits for the end of the motion |
| `0c079af4` | `pl_gunrock_victim_phase0` | `c_body` | Gunrock throw victim, phase 0: waits until the thrower lets go |
| `0c079b30` | `pl_gunrock_victim_phase1` | `c_body` | Gunrock throw victim, phase 1: waits for the motion, then lies down |
| `0c079b5c` | `pl_gunrock_victim_phase2` | `c_body` | Gunrock throw victim, phase 2: falls, lands and takes the damage |
| `0c079c90` | `pl_gunrock_victim_dispatch` | `c_body` | Gunrock entry of the throw victim table |
| `0c07b0f2` | `pl_garuda_mode13_update` | `c_body` | Garuda mode 13 phase dispatcher |
| `0c07b3cc` | `pl_garuda_attack_dispatch` | `c_body` | Garuda power form attacks: dispatches by attack kind |
| `0c07c1e4` | `pl_garuda_attack_kind7_phase0` | `c_body` | Garuda power attack 7, phase 0: stops and starts the cast |
| `0c07c23e` | `pl_garuda_attack_kind7_phase1` | `c_body` | Garuda power attack 7, phase 1: spawns the charge effects |
| `0c07c290` | `pl_garuda_attack_kind7_phase2` | `c_body` | Garuda power attack 7, phase 2: fires ten falling shots |
| `0c07c32c` | `pl_garuda_attack_kind7_phase3` | `c_body` | Garuda power attack 7, phase 3: holds the pose |
| `0c07c360` | `pl_garuda_attack_kind7_phase4` | `c_body` | Garuda power attack 7, phase 4: starts the fall |
| `0c07c392` | `pl_garuda_attack_kind7_phase5` | `c_body` | Garuda power attack 7, phase 5: falls and lands |
| `0c07c3ea` | `pl_garuda_attack_kind7` | `c_body` | Garuda power attack 7: phase dispatcher |
| `0c07c4c2` | `pl_garuda_state22_phase0` | `c_body` | Garuda state 22: starts motion bank 3 |
| `0c07c4ec` | `pl_garuda_state22_phase1` | `c_body` | Garuda state 22: landing sound and end of the motion |
| `0c07c708` | `pl_garuda_special_id0_phase0` | `c_body` | Garuda throw 0, phase 0: grabs the opponent |
| `0c07c7c4` | `pl_garuda_special_id0_phase1` | `c_body` | Garuda throw 0, phase 1: starts the slam motion |
| `0c07c7fc` | `pl_garuda_special_id0_phase2` | `c_body` | Garuda throw 0, phase 2: slams and deals the damage |
| `0c07c89c` | `pl_garuda_special_id0_phase3` | `c_body` | Garuda throw 0, phase 3: waits for the end of the motion |
| `0c07c8f0` | `pl_garuda_special_id2_phase0` | `c_body` | Garuda throw 2, phase 0: grabs the opponent |
| `0c07c9da` | `pl_garuda_special_id2_phase1` | `c_body` | Garuda throw 2, phase 1: hangs, then drops |
| `0c07ca78` | `pl_garuda_special_id2_phase2` | `c_body` | Garuda throw 2, phase 2: lands on the opponent |
| `0c07cb1c` | `pl_garuda_special_id2_phase3` | `c_body` | Garuda throw 2, phase 3: waits for the end of the motion |
| `0c07cba8` | `pl_garuda_special_id3_phase0` | `c_body` | Garuda throw 3, phase 0: grabs the opponent |
| `0c07cc52` | `pl_garuda_special_id3_start_lift` | `c_body` | Garuda throws 3 and 4: starts the lift motions |
| `0c07cc8e` | `pl_garuda_special_id3_start_blast` | `c_body` | Garuda throws 3 and 4: starts the blast motions |
| `0c07cd24` | `pl_garuda_special_id3_blast` | `c_body` | Garuda throws 3 and 4: blast effects, damage and end |
| `0c07cdf8` | `pl_garuda_special_id4_phase0` | `c_body` | Garuda throw 4, phase 0: grabs the opponent in the air |
| `0c07ceb2` | `pl_garuda_special_id4_phase1` | `c_body` | Garuda throw 4, phase 1: falls to the ground |
| `0c07cf5c` | `pl_garuda_special_id4` | `c_body` | Garuda throw 4: phase dispatcher |
| `0c07cf8e` | `pl_garuda_special_id5_phase0` | `c_body` | Garuda throw 5, phase 0: grabs and flies up |
| `0c07d0c0` | `pl_garuda_special_id5_phase1` | `c_body` | Garuda throw 5, phase 1: rises, then moves over the stage centre |
| `0c07d1b6` | `pl_garuda_special_id5_dive` | `c_body` | Garuda throws 5 and 9: dives and crashes with the opponent |
| `0c07d2f4` | `pl_garuda_special_id5_finish` | `c_body` | Garuda throws 5 and 9: deals the damage and ends |
| `0c07d378` | `pl_garuda_special_id5` | `c_body` | Garuda throw 5: phase dispatcher |
| `0c07d3a2` | `pl_garuda_special_id9_phase0` | `c_body` | Garuda throw 9, phase 0: grabs the opponent in the air |
| `0c07d4a8` | `pl_garuda_special_id9_phase1` | `c_body` | Garuda throw 9, phase 1: lands and starts the crash |
| `0c07d56c` | `pl_garuda_special_id6_phase0` | `c_body` | Garuda throw 6, phase 0: grabs the opponent |
| `0c07d63a` | `pl_garuda_special_id6_phase1` | `c_body` | Garuda throw 6, phase 1: waits for the end of the motion |
| `0c07d6b8` | `pl_garuda_special_id7_phase0` | `c_body` | Garuda throw 7, phase 0: grabs the opponent |
| `0c07d788` | `pl_garuda_special_id7_phase1` | `c_body` | Garuda throw 7, phase 1: waits for the end of the motion |
| `0c07d808` | `pl_garuda_special_id8_phase0` | `c_body` | Garuda throw 8, phase 0: grabs the opponent |
| `0c07d8ca` | `pl_garuda_special_id8_phase1` | `c_body` | Garuda throw 8, phase 1: impact sound and end of the motion |
| `0c07eaa4` | `pl_ayame_attack_update` | `c_body` | Ayame attack update: dispatches by move mode |
| `0c07fc34` | `pl_ayame_state31_phase0` | `c_body` | Ayame state 31 table entry: starts motion 7 of bank 3 |
| `0c07fc84` | `pl_ayame_state31_phase1` | `c_body` | Ayame state 31 table entry: waits for the end of the motion |
| `0c081284` | `pl_rouge_move_update_trail_fx` | `c_body` | Rouge moves 9 and up: spawns trail sprites on body parts from a frame table |
| `0c081488` | `pl_rouge_move_update_part_fx` | `c_body` | Rouge moves 15 and up: spawns one body part effect at a table frame |
| `0c081670` | `pl_rouge_mode07_phase0` | `c_body` | Rouge mode 7 phase 0: waits, then jumps at the opponent |
| `0c0816d2` | `pl_rouge_mode07_phase1` | `c_body` | Rouge mode 7 phase 1: flight, lands on a hit or misses |
| `0c0817cc` | `pl_rouge_mode07_phase2` | `c_body` | Rouge mode 7 phase 2: end motion with fire sprites |
| `0c081870` | `pl_rouge_mode07_update` | `c_body` | Rouge mode 7 phase dispatcher |
| `0c0818c4` | `pl_rouge_attack_kind1_phase0` | `c_body` | Rouge power attack 1, phase 0: spends gauge and starts |
| `0c081940` | `pl_rouge_attack_kind1_phase1` | `c_body` | Rouge power attack 1, phase 1: short wait |
| `0c081984` | `pl_rouge_attack_kind1_phase2` | `c_body` | Rouge power attack 1, phase 2: fires shots at the opponent every five frames |
| `0c081a20` | `pl_rouge_attack_kind1_phase3` | `c_body` | Rouge power attack 1, phase 3: ends the action |
| `0c081a46` | `pl_rouge_attack_kind1` | `c_body` | Rouge power attack 1: phase dispatcher |
| `0c081a70` | `pl_rouge_attack_kind3_phase0` | `c_body` | Rouge power attack 3, phase 0: spends gauge and starts in the air |
| `0c081ad2` | `pl_rouge_attack_kind3_phase1` | `c_body` | Rouge power attack 3, phase 1: waits for the end of the shot motion |
| `0c081b1c` | `pl_rouge_attack_kind3_phase2` | `c_body` | Rouge power attack 3, phase 2: falls and lands, can chain another power attack |
| `0c081b72` | `pl_rouge_attack_kind3_phase3` | `c_body` | Rouge power attack 3, last phase: ends the action |
| `0c081b98` | `pl_rouge_attack_kind3` | `c_body` | Rouge power attack 3: phase dispatcher |
| `0c081bd8` | `pl_rouge_attack_kind2_phase0` | `c_body` | Rouge power attack 2, phase 0: spends gauge and starts the flaming dash |
| `0c081db2` | `pl_rouge_attack_kind2_phase1` | `c_body` | Rouge power attack 2, phase 1: dash with up to three hits |
| `0c081fa4` | `pl_rouge_attack_kind2_phase2` | `c_body` | Rouge power attack 2, phase 2: falls and lands |
| `0c081fec` | `pl_rouge_attack_kind2_phase3` | `c_body` | Rouge power attack 2, phase 3: ends the action |
| `0c082012` | `pl_rouge_attack_kind2` | `c_body` | Rouge power attack 2: phase dispatcher |
| `0c082058` | `pl_rouge_attack_kind4_phase0` | `c_body` | Rouge power attack 4, phase 0: spends gauge and starts the air dash |
| `0c08222c` | `pl_rouge_attack_kind4_phase1` | `c_body` | Rouge power attack 4, phase 1: dash with up to three hits |
| `0c0823f8` | `pl_rouge_attack_kind4_phase2` | `c_body` | Rouge power attack 4, phase 2: falls and lands |
| `0c082440` | `pl_rouge_attack_kind4_phase3` | `c_body` | Rouge power attack 4, phase 3: ends the action |
| `0c082466` | `pl_rouge_attack_kind4` | `c_body` | Rouge power attack 4: phase dispatcher |
| `0c082490` | `pl_rouge_attack_kind5_phase0` | `c_body` | Rouge power attack 5, phase 0: stops and starts the cast |
| `0c082504` | `pl_rouge_attack_kind5_phase1` | `c_body` | Rouge power attack 5, phase 1: spawns the eight-way burst and ends |
| `0c082574` | `pl_rouge_attack_kind5` | `c_body` | Rouge power attack 5: phase dispatcher |
| `0c08258e` | `pl_rouge_attack_kind6_phase0` | `c_body` | Rouge power attack 6, phase 0: stops and starts |
| `0c0825ee` | `pl_rouge_attack_kind6_phase1` | `c_body` | Rouge power attack 6, phase 1: spins while moved by the stick |
| `0c0827dc` | `pl_rouge_attack_kind6_phase2` | `c_body` | Rouge power attack 6, phase 2: both fighters vanish in smoke |
| `0c0829da` | `pl_rouge_attack_kind6_phase3` | `c_body` | Rouge power attack 6, phase 3: starts the throw scene |
| `0c082a0c` | `pl_rouge_attack_kind6_end` | `c_body` | Rouge power attack 6: ends the action |
| `0c082a18` | `pl_rouge_attack_kind6` | `c_body` | Rouge power attack 6: phase dispatcher |
| `0c082a5c` | `pl_rouge_attack_kind7_phase0` | `c_body` | Rouge power attack 7, phase 0: stops in the air and starts the cast |
| `0c082aac` | `pl_rouge_attack_kind7_phase1` | `c_body` | Rouge power attack 7, phase 1: cast, then starts the fall |
| `0c082afe` | `pl_rouge_attack_kind7_phase2` | `c_body` | Rouge power attack 7, phase 2: falls and lands |
| `0c082b42` | `pl_rouge_attack_kind7` | `c_body` | Rouge power attack 7: phase dispatcher |
| `0c082b90` | `pl_rouge_attack_kind8_phase0` | `c_body` | Rouge power attack 8, phase 0: stops in the air and starts the cast |
| `0c082bec` | `pl_rouge_attack_kind8_phase1` | `c_body` | Rouge power attack 8, phase 1: turns to the opponent |
| `0c082c2a` | `pl_rouge_attack_kind8_phase2` | `c_body` | Rouge power attack 8, phase 2: flies, moved by the stick |
| `0c082dec` | `pl_rouge_attack_kind8_phase3` | `c_body` | Rouge power attack 8, phase 3: falls and lands |
| `0c082e34` | `pl_rouge_attack_kind8_phase4` | `c_body` | Rouge power attack 8, last phase: ends the action |
| `0c082e5a` | `pl_rouge_attack_kind8` | `c_body` | Rouge power attack 8: phase dispatcher |
| `0c082eac` | `pl_rouge_attack_dispatch` | `c_body` | Rouge power form attacks: dispatches by attack kind |
| `0c082fe6` | `pl_rouge_state22_phase0` | `c_body` | Rouge state 22: starts motion bank 3 with effects |
| `0c083044` | `pl_rouge_state22_phase1` | `c_body` | Rouge state 22: waits for the end of the motion |
| `0c0830b4` | `pl_rouge_state31_phase0` | `c_body` | Rouge state 31 table entry: starts motion 7 of bank 3 |
| `0c083194` | `pl_rouge_special_id0_phase0` | `c_body` | Rouge throw 0, phase 0: grabs the opponent |
| `0c08321c` | `pl_rouge_special_id0_phase1` | `c_body` | Rouge throw 0, phase 1: burns the opponent, damage and end |
| `0c083414` | `pl_rouge_special_id1_phase0` | `c_body` | Unused Rouge throw 1, phase 0: grabs the opponent |
| `0c0834c0` | `pl_rouge_special_id1_phase1` | `c_body` | Unused Rouge throw 1, phase 1: impact, damage and end |
| `0c0837a2` | `pl_rouge_special_id3_phase0` | `c_body` | Rouge throw 3, phase 0: places both fighters and starts the scene |
| `0c0838f4` | `pl_rouge_special_id3_phase1` | `c_body` | Rouge throw 3, phase 1: plays the chain of hits |
| `0c083b1c` | `pl_rouge_special_id3_phase2` | `c_body` | Rouge throw 3, phase 2: waits for the end of the motion |
| `0c083b6c` | `pl_rouge_victim_phase0` | `c_body` | Rouge throw victim, phase 0: waits until the thrower lets go |
| `0c083b7e` | `pl_rouge_victim_phase1` | `c_body` | Rouge throw victim, phase 1: waits for the motion, then lies down |
| `0c083baa` | `pl_rouge_victim_phase2` | `c_body` | Rouge throw victim, phase 2: falls, lands and takes the damage |
| `0c083c72` | `pl_rouge_victim_phase3` | `c_body` | Rouge throw victim, phase 3: waits until the thrower lets go |
| `0c0848cc` | `pl_kraken_mode07_phase0` | `c_body` | Kraken mode 7 phase 0: waits, then jumps at the opponent |
| `0c084942` | `pl_kraken_mode07_phase1` | `c_body` | Kraken mode 7 phase 1: spinning flight with repeated hits |
| `0c084a9e` | `pl_kraken_mode07_phase2` | `c_body` | Kraken mode 7 phase 2: waits for the end of the motion |
| `0c0852a6` | `pl_kraken_step_shot_salvo` | `c_body` | Fires five shots with waits from a table (kinds 6, 7 and 8) |
| `0c085606` | `pl_kraken_step_joint_keyframes` | `c_body` | Rotates one Kraken joint along a keyframe table |
| `0c085782` | `pl_kraken_drag_opponent` | `c_body` | Moves the opponent sideways when in front of Kraken's spin |
| `0c085870` | `pl_kraken_turn_to_opponent_slow` | `c_body` | Turns Kraken to the opponent by at most three degrees |
| `0c0858f0` | `pl_kraken_attack_kind5_phase0` | `c_body` | Kraken power attack 5, phase 0: stops and starts |
| `0c085996` | `pl_kraken_attack_kind5_phase1` | `c_body` | Kraken power attack 5, phase 1: grows the weapon part and turns |
| `0c085ad4` | `pl_kraken_attack_kind5_phase2` | `c_body` | Kraken power attack 5, phase 2: drags the opponent in, throws on a hit |
| `0c085bb4` | `pl_kraken_attack_kind5_phase3` | `c_body` | Kraken power attack 5, phase 3: shrinks the weapon part |
| `0c085c16` | `pl_kraken_attack_kind5_phase4` | `c_body` | Kraken power attack 5, phase 4: ends the action |
| `0c086392` | `pl_kraken_attack_kind78_phase0` | `c_body` | Kraken power attacks 7 and 8, phase 0: starts in the air |
| `0c08642c` | `pl_kraken_attack_kind78_phase1` | `c_body` | Kraken power attacks 7 and 8, phase 1: turns to the chosen direction |
| `0c0864b6` | `pl_kraken_attack_kind78_phase2` | `c_body` | Kraken power attacks 7 and 8, phase 2: timed motion 111 |
| `0c0864f4` | `pl_kraken_attack_kind78_phase3` | `c_body` | Kraken power attacks 7 and 8, phase 3: prepares the salvo |
| `0c086578` | `pl_kraken_attack_kind78_phase4` | `c_body` | Kraken power attacks 7 and 8, phase 4: salvo during motion 112 |
| `0c0865c0` | `pl_kraken_attack_kind78_phase5` | `c_body` | Kraken power attacks 7 and 8, phase 5: salvo during motion 113 |
| `0c086606` | `pl_kraken_attack_kind78_phase6` | `c_body` | Kraken power attacks 7 and 8, phase 6: waits for the end of the motion |
| `0c08662a` | `pl_kraken_attack_kind78_phase7` | `c_body` | Kraken power attacks 7 and 8, phase 7: ends the action |
| `0c0866fa` | `pl_kraken_special_id0_phase0` | `c_body` | Kraken throw 0, phase 0: grabs the opponent |
| `0c086794` | `pl_kraken_special_id0_phase1` | `c_body` | Kraken throw 0, phase 1: hits at fixed frames, damage and end |
| `0c086a04` | `pl_kraken_special_id2_phase0` | `c_body` | Kraken throw 2, phase 0: grabs the opponent |
| `0c086ab0` | `pl_kraken_special_id2_phase1` | `c_body` | Kraken throw 2, phase 1: lifts the opponent |
| `0c086b86` | `pl_kraken_special_id2_phase2` | `c_body` | Kraken throw 2, phase 2: falls with the opponent |
| `0c086c34` | `pl_kraken_special_id2_phase3` | `c_body` | Kraken throw 2, phase 3: impact and damage |
| `0c086cf8` | `pl_kraken_special_id2_phase4` | `c_body` | Kraken throw 2, phase 4: waits for the end of the motion |
| `0c0873ca` | `pl_kraken_special_id3_phase5` | `c_body` | Kraken throw 3, phase 5: ends the action |
| `0c08740a` | `pl_kraken_victim_phase3` | `c_body` | Kraken throw victim, phase 3: motion, then hides the model |
| `0c087cc4` | `pl_valgas_steer_by_stick` | `c_body` | Turns Valgas to the stick direction by one degree per frame |
| `0c088048` | `pl_valgas_mode04_phase0` | `c_body` | Valgas mode 4 phase 0: rises, then drops straight down |
| `0c08831c` | `pl_valgas_attack_type1_phase0` | `c_body` | Valgas special 1, phase 0: spends gauge and starts |
| `0c0883a4` | `pl_valgas_attack_type1_phase1` | `c_body` | Valgas special 1, phase 1: waits, then spawns the trail chain |
| `0c0883f2` | `pl_valgas_attack_type1_phase2` | `c_body` | Valgas special 1, phase 2: chain active |
| `0c088434` | `pl_valgas_attack_type1_phase3` | `c_body` | Valgas special 1, phase 3: waits for the end of the motion |
| `0c088484` | `pl_valgas_attack_type1_phase4` | `c_body` | Valgas special 1, phase 4: ends the action |
| `0c088fb2` | `pl_valgas_attack_type5_phase0` | `c_body` | Valgas special 5, phase 0: starts the charge |
| `0c089024` | `pl_valgas_attack_type5_phase1` | `c_body` | Valgas special 5, phase 1: charge, then spawns the beam chain |
| `0c0890b4` | `pl_valgas_attack_type5_phase2` | `c_body` | Valgas special 5, phase 2: beam steered by the stick |
| `0c08912e` | `pl_valgas_attack_type5_phase3` | `c_body` | Valgas special 5, phase 3: end wait |
| `0c089158` | `pl_valgas_attack_type5_phase4` | `c_body` | Valgas special 5, phase 4: ends the action |
| `0c0897e6` | `pl_valgas_state22_phase0` | `c_body` | Valgas state 22: starts motion bank 3 |
| `0c08982c` | `pl_valgas_state22_phase1` | `c_body` | Valgas state 22: impact sound and end of the motion |
| `0c089888` | `pl_valgas_state31_phase0` | `c_body` | Valgas state 31 table entry: starts motion 7 of bank 3 |
| `0c0898e6` | `pl_valgas_transform_phase0` | `c_body` | Valgas boss transformation, phase 0: starts motion 13 |
| `0c089938` | `pl_valgas_transform_phase1` | `c_body` | Valgas boss transformation, phase 1: starts the effects and sound |
| `0c08997c` | `pl_valgas_transform_phase2` | `c_body` | Valgas boss transformation, phase 2: waits for the pose |
| `0c0899bc` | `pl_valgas_transform_phase3` | `c_body` | Valgas boss transformation, phase 3: flickers between both models |
| `0c089b14` | `pl_valgas_transform_phase4` | `c_body` | Valgas boss transformation, phase 4: holds the last motion |
| `0c089b1a` | `pl_valgas_transform_update` | `c_body` | Valgas boss transformation: phase dispatcher (state 42) |
| `0c089bcc` | `pl_valgas_special_id0_phase0` | `c_body` | Valgas throw 0, phase 0: grabs the opponent |
| `0c089c38` | `pl_valgas_special_id0_phase1` | `c_body` | Valgas throw 0, phase 1: hits, damage and end |
| `0c089fca` | `pl_valgas_special_id2_phase3` | `c_body` | Valgas throw 2, phase 3 (table 0c338098): waits, then lands |
| `0c08a002` | `pl_valgas_special_id2_phase4` | `c_body` | Valgas throw 2, phase 4 (table 0c338098): waits for the end of the motion |
| `0c08a06c` | `pl_valgas_victim_phase0` | `c_body` | Valgas throw victim, phase 0: waits until the thrower lets go |
| `0c08a09c` | `pl_valgas_victim_phase1` | `c_body` | Valgas throw victim, phase 1: waits for the motion, then lies down |
| `0c08a0c8` | `pl_valgas_victim_phase2` | `c_body` | Valgas throw victim, phase 2: motion up to frame 60 |
| `0c08a6c0` | `pl_boss_reset` | `c_body` | Resets the boss: AI slot, eight hit bodies and part glow |
| `0c08a6e4` | `pl_boss_update_limits` | `c_body` | Keeps the boss inside the arena, plays its sounds and reads chained attack input |
| `0c08a7d4` | `pl_boss_spawn_footstep_fx` | `c_body` | Sound and dust under one foot of the walking boss |
| `0c08a842` | `pl_boss_get_grab_side` | `c_body` | Returns the side of the opponent for the choice of the grab |
| `0c08a846` | `pl_boss_calc_opponent_side` | `c_body` | Tests on which side of the boss the opponent stands |
| `0c08a928` | `pl_boss_is_opponent_close_ahead` | `c_body` | Tests if the opponent is within 500 units and 45 degrees ahead |
| `0c08a9a8` | `pl_boss_attack_dispatch` | `c_body` | Boss attacks: dispatches by attack kind |
| `0c08b7d6` | `pl_boss_attack9_hold_opponent` | `c_body` | Boss grab (kind 9): puts the opponent in the hand |
| `0c08b81e` | `pl_boss_attack9_phase0` | `c_body` | Boss grab (kind 9), phase 0: starts the reach |
| `0c08b844` | `pl_boss_attack9_phase1` | `c_body` | Boss grab (kind 9), phase 1: tests for a caught opponent |
| `0c08b8b8` | `pl_boss_attack9_phase2_miss` | `c_body` | Boss grab (kind 9), phase 2: ends after a miss |
| `0c08b8fc` | `pl_boss_attack9_phase3` | `c_body` | Boss grab (kind 9), phase 3: lifts the opponent |
| `0c08b96e` | `pl_boss_attack9_spawn_hit_fx` | `c_body` | Boss grab (kind 9): hit effect in the hand |
| `0c08b9c2` | `pl_boss_attack9_phase4` | `c_body` | Boss grab (kind 9), phase 4: squeezes with repeated damage |
| `0c08bab6` | `pl_boss_attack9_phase5` | `c_body` | Boss grab (kind 9), phase 5: last hit and release |
| `0c08bb22` | `pl_boss_attack9_phase6` | `c_body` | Boss grab (kind 9), phase 6: waits for the end of the motion |
| `0c08bb46` | `pl_boss_attack9_phase7` | `c_body` | Boss grab (kind 9), phase 7: ends the action |
| `0c08bb84` | `pl_boss_attack9` | `c_body` | Boss grab (kind 9): phase dispatcher |
| `0c08bbce` | `pl_boss_attack10_hold_opponent` | `c_body` | Boss grab (kind 10): puts the opponent in the other hand |
| `0c08bc16` | `pl_boss_attack10_phase0` | `c_body` | Boss grab (kind 10), phase 0: starts the reach |
| `0c08bc54` | `pl_boss_attack10_phase1` | `c_body` | Boss grab (kind 10), phase 1: tests for a caught opponent |
| `0c08bcc8` | `pl_boss_attack10_phase2_miss` | `c_body` | Boss grab (kind 10), phase 2: ends after a miss |
| `0c08bcd4` | `pl_boss_attack10_phase3` | `c_body` | Boss grab (kind 10), phase 3: lifts the opponent |
| `0c08bd78` | `pl_boss_attack10_spawn_slam_fx` | `c_body` | Boss grab (kind 10): ground slam sound and dust |
| `0c08bde8` | `pl_boss_attack10_phase4` | `c_body` | Boss grab (kind 10), phase 4: slams the opponent twice |
| `0c08bea0` | `pl_boss_attack10_phase5` | `c_body` | Boss grab (kind 10), phase 5: last slam and release |
| `0c08bef8` | `pl_boss_attack10_phase6` | `c_body` | Boss grab (kind 10), phase 6: waits for the end of the motion |
| `0c08bf1c` | `pl_boss_attack10_phase7` | `c_body` | Boss grab (kind 10), phase 7: ends the action |
| `0c08bf28` | `pl_boss_attack10` | `c_body` | Boss grab (kind 10): phase dispatcher |
| `0c08bf90` | `pl_boss_win_pose_update` | `c_body` | Boss state 21: result poses with timed voices |
| `0c08c074` | `pl_boss_state22_phase0` | `c_body` | Boss state 22: starts the entry pose |
| `0c08c0c2` | `pl_boss_state22_phase1` | `c_body` | Boss state 22: waits; a CPU boss then attacks |
| `0c08c114` | `pl_boss_state22_run` | `c_body` | Boss state 22: phase dispatcher |
| `0c08c12e` | `pl_boss_state33_phase0` | `c_body` | Boss state 33: starts motion 0 of bank 3 with a voice |
| `0c08c15a` | `pl_boss_state33_phase1` | `c_body` | Boss state 33: waits for the end of the motion |
| `0c08c198` | `pl_boss_state33_run` | `c_body` | Boss state 33: motion dispatcher |
| `0c08c210` | `pl_boss_special_id0_phase0` | `c_body` | Boss throw 0, phase 0: grabs the opponent |
| `0c08c304` | `pl_boss_special_id0_phase1` | `c_body` | Boss throw 0, phase 1: hits, damage and end |
| `0c08c4b0` | `pl_boss_special_id0` | `c_body` | Boss throw 0: phase dispatcher |
| `0c08c4ca` | `pl_boss_special_id2_phase0` | `c_body` | Boss throw 2, phase 0: grabs the opponent |
| `0c08c5c0` | `pl_boss_special_id2_phase1` | `c_body` | Boss throw 2, phase 1: waits, then jumps up |
| `0c08c648` | `pl_boss_special_id2_phase2` | `c_body` | Boss throw 2, phase 2: spins down, crashes and deals the damage |
| `0c08c732` | `pl_boss_special_id2_phase3` | `c_body` | Boss throw 2, phase 3: bounces and lands |
| `0c08c7de` | `pl_boss_special_id2_phase4` | `c_body` | Boss throw 2, phase 4: waits for the end of the motion |
| `0c08c810` | `pl_boss_victim_phase0` | `c_body` | Boss as victim, phase 0: waits until the other leaves the attack state |
| `0c08c824` | `pl_boss_victim_phase1` | `c_body` | Boss as victim, phase 1: waits until the other leaves the attack state |
| `0c08c838` | `pl_boss_victim_dispatch` | `c_body` | Boss as victim: phase dispatcher |
| `0c08c864` | `pl_boss_play_motion_sounds` | `c_body` | Plays the boss sounds by motion and frame |
| `0c08cd18` | `ai_select_script_row_by_health` | `c_body` | Chooses the AI script row from the health difference |
| `0c08d644` | `hit_spawn_record_effect` | `c_body` | Spawns the effect of a hit record unless it is 99 |
| `0c08d65c` | `hit_block_effect_noop` | `c_body` | Empty effect hook of a blocked hit |
| `0c08d662` | `pl_calc_move_heading` | `c_body` | Returns the heading of the fighter velocity |
| `0c08d6ec` | `hit_apply_to_player` | `c_body` | Applies a hit to a fighter: record, hit stop, reaction and damage |
| `0c08dacc` | `pl_force_hit_by_record` | `c_body` | Puts a fighter in the hit state with a given record |
| `0c08dbc8` | `hit_apply_hitstop_only` | `c_body` | Applies only the hit stop of a hit |
| `0c08dc24` | `hit_apply_to_object` | `c_body` | Applies a hit to a breakable stage object |
| `0c08de3a` | `pl_force_grounded_opponent_hit` | `c_body` | Forces a hit on the opponent when it stands on the ground |
| `0c08dfa4` | `hit_apply_damage` | `c_body` | Computes and applies the damage of the current hit record |
| `0c08e382` | `pl_clear_status_timer` | `c_body` | Clears the status timer unless the status is 32 |
| `0c08e3bc` | `hit_set_screen_flash` | `c_body` | Starts the screen flash of a hit record |
| `0c08e3f2` | `pl_set_status_effect` | `c_body` | Starts a status effect (32, 64, 96 or 128) with its timer |
| `0c08e4bc` | `hit_apply_record_extras` | `c_body` | Plays the hit sound and applies flash and status of a hit record |
| `0c08e5b4` | `pl_hitreact_calc_launch_velocity` | `c_body` | Computes the launch velocity from the angles of the hit record |
| `0c08e704` | `pl_hitreact_resolve_reaction_id` | `c_body` | Adjusts the reaction id to health, ground mode and previous state |
| `0c08e8ac` | `pl_is_in_air_hit_reaction` | `c_body` | Tests if a fighter is in a launched hit reaction |
| `0c08e980` | `pl_drop_power_stones_on_hit` | `c_body` | Makes a hit fighter drop power stones |
| `0c08ebfa` | `pl_hitreact_step_knockback` | `c_body` | Moves a fighter along the knock-back table, pushes back the attacker at walls |
| `0c08ee66` | `pl_hitreact_break_out` | `c_body` | Leaves a knock-back: high jump recovery in the air or getting up on the ground |
| `0c08f2e4` | `pl_hitreact_00_phase1` | `c_body` | Hit reaction 0, phase 1: starts the slide motion |
| `0c08f310` | `pl_hitreact_00_phase2` | `c_body` | Hit reaction 0, phase 2: slides back until the table ends |
| `0c08f6c8` | `pl_hitreact_try_grab_climb_obj` | `c_body` | Lets a launched fighter grab a climbable object |
| `0c08f71c` | `pl_hitreact_start_ground_motion` | `c_body` | Starts the ground motion after a launch |
| `0c08f76a` | `pl_hitreact_return_zero_stub` | `c_body` | Always returns 0 |
| `0c08fc84` | `pl_hitreact_03_phase0` | `c_body` | Hit reaction 3, phase 0: launch |
| `0c08fcf6` | `pl_hitreact_03_phase1` | `c_body` | Hit reaction 3, phase 1: flight and first bounce |
| `0c08fde4` | `pl_hitreact_03_phase2` | `c_body` | Hit reaction 3, phase 2: second landing |
| `0c08fea8` | `pl_hitreact_04_phase0` | `c_body` | Hit reaction 4, phase 0: launch upwards |
| `0c08ffa0` | `pl_hitreact_04_phase1` | `c_body` | Hit reaction 4, phase 1: flight and first bounce |
| `0c090030` | `pl_hitreact_04_phase2` | `c_body` | Hit reaction 4, phase 2: second landing |
| `0c0900d4` | `pl_hitreact_04_update` | `c_body` | Hit reaction 4: phase dispatcher |
| `0c090104` | `pl_hitreact_05_phase0` | `c_body` | Hit reaction 5, phase 0: turns to the opponent and is launched |
| `0c09014c` | `pl_hitreact_05_phase1` | `c_body` | Hit reaction 5, phase 1: waits for the crumple motion |
| `0c0901d0` | `pl_hitreact_05_phase2` | `c_body` | Hit reaction 5, phase 2: flight and first bounce |
| `0c090260` | `pl_hitreact_05_phase3` | `c_body` | Hit reaction 5, phase 3: second landing |
| `0c090304` | `pl_hitreact_05_update` | `c_body` | Hit reaction 5: phase dispatcher |
| `0c09033c` | `pl_hitreact_06_phase0` | `c_body` | Hit reaction 6, phase 0: turns to the opponent and is launched |
| `0c090374` | `pl_hitreact_06_phase1` | `c_body` | Hit reaction 6, phase 1: waits, then starts the flight motion |
| `0c090404` | `pl_hitreact_06_phase2` | `c_body` | Hit reaction 6, phase 2: flight and first bounce |
| `0c0904a4` | `pl_hitreact_06_phase3` | `c_body` | Hit reaction 6, phase 3: second landing |
| `0c090540` | `pl_hitreact_06_update` | `c_body` | Hit reaction 6: phase dispatcher |
| `0c090578` | `pl_hitreact_07_phase0` | `c_body` | Hit reaction 7, phase 0: saves the position |
| `0c0905a8` | `pl_hitreact_07_phase1` | `c_body` | Hit reaction 7, phase 1: shakes for 120 frames, then reaction 1 |
| `0c0906e6` | `pl_hitreact_08_step_scale` | `c_body` | Hit reaction 8: squashes the model along a scale table |
| `0c0907ba` | `pl_hitreact_08_phase0` | `c_body` | Hit reaction 8, phase 0: starts motion 160 with the first scale |
| `0c09084c` | `pl_hitreact_08_phase1` | `c_body` | Hit reaction 8, phase 1: staggers in a circle |
| `0c090902` | `pl_hitreact_09_phase0` | `c_body` | Hit reaction 9, phase 0: starts motion 161 |
| `0c090936` | `pl_hitreact_09_phase1` | `c_body` | Hit reaction 9, phase 1: waits 180 frames |
| `0c0909a6` | `pl_hitreact_10_phase0` | `c_body` | Unused hit reaction 10, phase 0: starts the button mash hold with effect 048aa0 |
| `0c0909e4` | `pl_hitreact_10_phase1` | `c_body` | Unused hit reaction 10, phase 1: waits until mashed free or time-out |
| `0c090a34` | `pl_hitreact_11_phase0` | `c_body` | Hit reaction 11, phase 0: sinks 100 units into the ground |
| `0c090aac` | `pl_hitreact_11_phase1` | `c_body` | Hit reaction 11, phase 1: waits until mashed free or time-out |
| `0c090b2e` | `pl_hitreact_13_phase0` | `c_body` | Hit reaction 13, phase 0: short hop |
| `0c090bb4` | `pl_hitreact_13_phase1` | `c_body` | Hit reaction 13, phase 1: flight and landing |
| `0c090c16` | `pl_hitreact_13_phase2` | `c_body` | Hit reaction 13, phase 2: gets up or stays down |
| `0c090c7a` | `pl_hitreact_14_phase0` | `c_body` | Hit reaction 14, phase 0: starts the stagger motion |
| `0c090cf2` | `pl_hitreact_14_phase1` | `c_body` | Hit reaction 14, phase 1: waits for the end of the motion |
| `0c090d44` | `pl_hitreact_15_phase0` | `c_body` | Hit reaction 15, phase 0: starts motion 167 toward the opponent |
| `0c090d7c` | `pl_hitreact_15_phase1` | `c_body` | Hit reaction 15, phase 1: moves, falls over when nothing is touched |
| `0c090e12` | `pl_hitreact_15_phase2` | `c_body` | Hit reaction 15, phase 2: waits, then lies down |
| `0c090e6c` | `pl_hitreact_16_phase0` | `c_body` | Hit reaction 16, phase 0: launched high |
| `0c090f38` | `pl_hitreact_16_phase1` | `c_body` | Hit reaction 16, phase 1: falls and continues as reaction 18 |
| `0c090f9a` | `pl_hitreact_16_phase2` | `c_body` | Hit reaction 16, phase 2: waits, then lies down |
| `0c091028` | `pl_hitreact_17_phase0` | `c_body` | Hit reaction 17, phase 0: pushed back |
| `0c0910c0` | `pl_hitreact_17_phase1` | `c_body` | Hit reaction 17, phase 1: slows down and recovers |
| `0c091184` | `pl_hitreact_18_phase0` | `c_body` | Hit reaction 18, phase 0: stuck 100 units in the ground |
| `0c0911ce` | `pl_hitreact_18_phase1` | `c_body` | Hit reaction 18, phase 1: waits 180 frames, then jumps out |
| `0c091260` | `pl_hitreact_18_phase2` | `c_body` | Hit reaction 18, phase 2: flight and landing |
| `0c091304` | `pl_hitreact_18_update` | `c_body` | Hit reaction 18: phase dispatcher |
| `0c091326` | `pl_hitreact_19_phase0` | `c_body` | Hit reaction 19, phase 0: held in the air |
| `0c091378` | `pl_hitreact_19_phase1` | `c_body` | Hit reaction 19, phase 1: timed push, fall and first bounce |
| `0c091498` | `pl_hitreact_19_phase2` | `c_body` | Hit reaction 19, phase 2: second landing |
| `0c0914e0` | `pl_hitreact_19_phase3` | `c_body` | Hit reaction 19, phase 3: waits, then state 13 |
| `0c091566` | `pl_hitreact_20_phase0` | `c_body` | Hit reaction 20, phase 0: held in the air |
| `0c091596` | `pl_hitreact_20_phase1` | `c_body` | Hit reaction 20, phase 1: waits 75 frames, then falls |
| `0c0915c2` | `pl_hitreact_20_phase2` | `c_body` | Hit reaction 20, phase 2: fall and first bounce |
| `0c09168c` | `pl_hitreact_20_phase3` | `c_body` | Hit reaction 20, phase 3: second landing |
| `0c0916d4` | `pl_hitreact_20_phase4` | `c_body` | Hit reaction 20, phase 4: waits, then state 13 |
| `0c09172c` | `pl_hitreact_21_phase0` | `c_body` | Hit reaction 21, phase 0: launched away from the hit source |
| `0c091a18` | `pl_hitreact_21_phase3` | `c_body` | Hit reaction 21, phase 3: waits, then lies down |
| `0c091a68` | `pl_hitreact_22_phase0` | `c_body` | Hit reaction 22, phase 0: sticks to the wall, then falls |
| `0c091eee` | `pl_hitreact_run_reaction` | `c_body` | Calls the handler of the current reaction id |
| `0c091f50` | `pl_hitreact_27_phase0` | `c_body` | Hit reaction 27, phase 0: launch with motion and turn of the record |
| `0c0920c4` | `pl_hitreact_27_phase1` | `c_body` | Hit reaction 27, phase 1: flight and landing |
| `0c092136` | `pl_hitreact_27_phase2` | `c_body` | Hit reaction 27, phase 2: waits, then lies down |
| `0c0921bc` | `pl_hitreact_28_update` | `c_body` | Hit reaction 28: loses the power form when defeated, then lies down |
| `0c0921fa` | `pl_hitreact_29_phase0` | `c_body` | Hit reaction 29, phase 0: bounces up from the ground |
| `0c0922a4` | `pl_hitreact_29_phase1` | `c_body` | Hit reaction 29, phase 1: flight and second bounce |
| `0c092370` | `pl_hitreact_29_phase2` | `c_body` | Hit reaction 29, phase 2: lands and lies down |
| `0c0923f0` | `pl_hitreact_29_update` | `c_body` | Hit reaction 29: phase dispatcher |
| `0c092412` | `pl_hitreact_phase4_init` | `c_body` | Hit state 4 (blocked hit), step 0: starts the block motion |
| `0c092696` | `pl_hitreact_phase4_start_slide` | `c_body` | Hit state 4 (blocked hit), step 1: starts the recovery motion |
| `0c0927aa` | `pl_hitreact_phase4_slide` | `c_body` | Hit state 4 (blocked hit), step 2: slides back and ends |
| `0c092894` | `pl_boss_update_action_f721e` | `c_body` | Boss action update by variant: starts a motion or waits for its end |
| `0c092a58` | `pl_try_special_moves_both` | `c_body` | Tries the special moves of both fighters, alternating the first one |
| `0c092ace` | `pl_update_frame_slot` | `c_body` | Updates one fighter: camera position, frame, pose and power form flag |
| `0c09303c` | `dbg_vibration_test_screen` | `c_body` | Debug screen that edits and starts a vibration |
| `0c09375c` | `pl_update_state` | `c_body` | Runs hit stop and the state handler of a fighter |
| `0c093df6` | `pl_state05_phase0` | `c_body` | State 5 (jump), phase 0: flight, attacks, grabs and landing |
| `0c09413a` | `pl_state05_phase1` | `c_body` | State 5 (jump), phase 1: short wait, then a second jump |
| `0c0942dc` | `pl_state07_phase0` | `c_body` | State 7, phase 0: side hop around the opponent |
| `0c094488` | `pl_state07_phase1` | `c_body` | State 7, phase 1: circles around the opponent |
| `0c09457c` | `pl_state09_phase0` | `c_body` | State 9, phase 0: starts the hit hold motion |
| `0c0945ee` | `pl_state09_phase1` | `c_body` | State 9, phase 1: waits until the attack is over |
| `0c094b02` | `pl_state16_turn_and_wait` | `c_body` | State 16: turns to the opponent and waits on the ground |
| `0c094e44` | `pl_state16_phase2` | `c_body` | State 16, phase 2: moves, turns and gets up |
| `0c094fb8` | `pl_state17_phase0` | `c_body` | State 17 (vault), phase 0: approach and first step on the object |
| `0c095472` | `game_get_power_form_side` | `c_body` | Returns which fighter (1 or 2) is in or enters the power form |
| `0c09632c` | `pl_state32_update` | `c_body` | State 32: slides to a stop and accepts new actions |
| `0c096454` | `pl_state33_phase0` | `c_body` | State 33, phase 0: runs the character handler |
| `0c096464` | `pl_state33_phase1` | `c_body` | State 33, phase 1: ends the action |
| `0c09660c` | `pl_state34_climb_by_stick` | `c_body` | State 34: climbs up or down a climbable object of kind 1 |
| `0c0967a0` | `pl_state34_shift_off_object` | `c_body` | State 34: moves the fighter off the climbed object toward the stick |
| `0c096a64` | `pl_state26_climb_by_stick` | `c_body` | State 26: climbs up or down a climbable object of kind 2 |
| `0c096dec` | `pl_state35_phase1` | `c_body` | State 35, phase 1: turns to the near object and picks it up |
| `0c096f38` | `pl_state36_phase2` | `c_body` | State 36, phase 2: moves while hanging |
| `0c0972b2` | `pl_is_wall_along_z` | `c_body` | Tests if the touched wall of kind 10 runs along the Z axis |
| `0c09788c` | `pl_boss_update_frame` | `c_body` | Frame update of the boss |
| `0c097b10` | `pl_boss_update_state` | `c_body` | Runs hit stop and the state handler of the boss |
| `0c097bb0` | `pl_boss_state_idle_update` | `c_body` | Boss idle state: accepts attacks, walking and state 33 |
| `0c097c26` | `pl_boss_state_walk_update` | `c_body` | Boss walk state: turns, walks and keeps inside the arena |
| `0c097e22` | `pl_boss_state11_12_update` | `c_body` | Boss states 11 and 12: hit stop, chained attacks and attack dispatch |
| `0c097e64` | `pl_boss_state21_update` | `c_body` | Boss state 21 table entry |
| `0c097e6a` | `pl_boss_state22_update` | `c_body` | Boss state 22 table entry |
| `0c097e70` | `pl_boss_state33_step0` | `c_body` | Boss state 33, step 0 |
| `0c097e76` | `pl_boss_state33_step1` | `c_body` | Boss state 33, step 1: ends the action |
| `0c097e7a` | `pl_boss_state33_update` | `c_body` | Boss state 33 table entry |
| `0c097eb0` | `pl_boss_start_walk_motion` | `c_body` | Starts the walk motion of the boss |
| `0c097eb6` | `pl_boss_update_walk_motion` | `c_body` | Chooses the straight, left or right walk motion of the boss |
| `0c097f3c` | `pl_boss_is_stick_pressed` | `c_body` | Tests if a direction was pressed in the input buffer |
| `0c097f5c` | `pl_boss_is_button_pair_pressed` | `c_body` | Tests if two buttons were pressed together |
| `0c097fc4` | `pl_boss_check_pair_attacks` | `c_body` | Chooses a boss attack from two buttons |
| `0c098026` | `pl_boss_check_button_attacks` | `c_body` | Chooses a boss attack from one button and the stick |
| `0c098136` | `pl_boss_check_state33_command` | `c_body` | Tests the input command that starts state 33 |
| `0c0986e6` | `pl_state28_sub2_phase1` | `c_body` | State 28 sub 2, phase 1: motion, landing sound and end |
| `0c098818` | `pl_state28_sub2_phase0` | `c_body` | State 28 sub 2, phase 0: places both fighters and starts the motions |
| `0c0988c6` | `pl_state28_sub3_phase0` | `c_body` | State 28 subs 3 and 4 (throw escape), phase 0: pushed back |
| `0c09898c` | `pl_state28_sub3_phase1` | `c_body` | State 28 subs 3 and 4 (throw escape), phase 1: slows down and ends |
| `0c0989ea` | `pl_state29_run_thrower_handler` | `c_body` | State 29, step 0: runs the victim handler of the thrower |
| `0c0989fc` | `pl_state29_wait_release` | `c_body` | State 29, step 1: waits until the thrower lets go |
| `0c098a0e` | `pl_state29_motion_then_down` | `c_body` | State 29, step 2: waits for the motion, then lies down |
| `0c098a3c` | `pl_state29_motion_then_end` | `c_body` | State 29, step 3: waits for the motion, then ends the action |
| `0c098a64` | `pl_state29_motion_then_hit` | `c_body` | State 29, step 4: waits for the motion, then takes the damage |
| `0c098ac8` | `pl_state29_run_own_handler` | `c_body` | State 29, step 5: runs the victim handler of the own character |
| `0c098ad8` | `pl_state29_escape_phase0` | `c_body` | State 29, step 6 (throw escape), phase 0: starts motion 83 |
| `0c098b02` | `pl_state29_escape_phase1` | `c_body` | State 29, step 6 (throw escape), phase 1: waits 30 frames |
| `0c098b2a` | `pl_state29_escape_update` | `c_body` | State 29, step 6 (throw escape): phase dispatcher |
| `0c098b96` | `pl_state29_run_boss_handler` | `c_body` | State 29, step 7: runs the victim handler of the boss |
| `0c098b9c` | `pl_state29_update` | `c_body` | State 29 (being thrown): step dispatcher |
| `0c098c48` | `pl_find_contact_obj_kind14` | `c_body` | Finds a touched object of kind 14 |
| `0c098c86` | `pl_hitreact_check_obj_kind14` | `c_body` | Starts hit reaction 12 when a launched fighter touches an object of kind 14 |
| `0c098d1e` | `pl_hitreact_12_sub01_update` | `c_body` | Hit reaction 12, subs 0 and 1: falls and is held until mashed free |
| `0c098e0a` | `pl_hitreact_12_sub2_update` | `c_body` | Hit reaction 12, sub 2: carried away and back along Z, then falls |
| `0c098fbe` | `pl_hitreact_12_sub3_update` | `c_body` | Hit reaction 12, sub 3: falls and is flattened |
| `0c0990fc` | `pl_hitreact_12_sub4_update` | `c_body` | Hit reaction 12, sub 4: bounces back, lands and is squashed |
| `0c099390` | `res_pl_textures_release_call` | `c_body` | Calls res_pl_textures_release |
| `0c09939c` | `res_load_players_for_debug` | `c_body` | Loads models, motions and hit tables of both fighters for the debug editors |
| `0c099966` | `pl_init_part_visibility` | `c_body` | Shows the model parts listed for the current form and hides the others |
| `0c099a1c` | `pl_copy_part_poses` | `c_body` | Copies the pose vectors of all model parts |
| `0c099a92` | `pl_set_tint_magenta` | `c_body` | Tints a fighter magenta (status 32) |
| `0c099ac6` | `pl_set_tint_orange` | `c_body` | Tints a fighter orange (status 64) |
| `0c099ae4` | `pl_set_tint_cyan` | `c_body` | Tints a fighter cyan (status 128) |
| `0c099afe` | `pl_set_tint_cycle` | `c_body` | Cycles the tint colours of a fighter (status 96) |
| `0c099c30` | `draw_apply_transform` | `c_body` | Applies translation, rotation and scale to the current matrix |
| `0c09b704` | `math_angle3_noop` | `c_body` | Calls the empty angle hook for three angles |
| `0c09b74c` | `mot_get_root_height` | `c_body` | Reads the root height of the current motion key |
| `0c09bb9e` | `pl_apply_part_changes_by_motion` | `c_body` | Changes hand and face models from a motion and frame table |
| `0c09bc3a` | `pl_set_hand_face_by_char` | `c_body` | Sets face and hand models from a per-character table |
| `0c09bc6e` | `pl_set_hand_face_by_char_at_frame` | `c_body` | Sets face and hand models from a per-character table after a frame |
| `0c09bcbc` | `pl_update_hand_face_by_motion` | `c_body` | Chooses face and hand models by the current motion |
| `0c09c2ce` | `pl_is_any_in_throw` | `c_body` | Tests if any fighter is throwing or being thrown |
| `0c09c35e` | `pl_refresh_climbing_fighters` | `c_body` | Lifts hanging fighters and renews the contacts of climbing ones |
| `0c09c3f8` | `pl_is_attack_button_pressed` | `c_body` | Tests if an attack button of the mask was pressed without jump |
| `0c09c45a` | `pl_spawn_floor_impact` | `c_body` | Spawns the impact effect and sound of the floor type |
| `0c09c51e` | `pl_start_extra_pushback` | `c_body` | Starts the extra push-back after a hit |
| `0c09c5f4` | `pl_step_extra_pushback` | `c_body` | Moves a fighter along the extra push-back table |
| `0c09c782` | `pl_can_release_held_item` | `c_body` | Tests if the held item can be released now |
| `0c09c80e` | `pl_update_distance_flags` | `c_body` | Updates the near, middle and far flags of a fighter |
| `0c09ca88` | `hit_find_contact_obj_of_type` | `c_body` | Finds a touched class 2 or 3 object of a type |
| `0c09ce3a` | `hit_find_floor_obj_type1` | `c_body` | Finds the class 2 object of type 1 below a fighter |
| `0c09cee4` | `hit_is_blocked_behind` | `c_body` | Tests for a wall or object on the knock-back side |
| `0c09d710` | `hit_calc_step_up_height` | `c_body` | Returns the height of a step that can be walked up |
| `0c09d818` | `pl_calc_wall_bounce_angle` | `c_body` | Returns the angle between the movement and its reflection at a wall |
| `0c09dcd2` | `pl_turn_to_opponent_within` | `c_body` | Turns to the opponent if it is within an angle, keeps the speed |
| `0c09dd88` | `pl_aim_move_at_opponent` | `c_body` | Turns a move toward the opponent and keeps the speed |
| `0c09de5e` | `pl_get_stick_dir_index` | `c_body` | Returns the stick direction as an index from 1 to 8 |
| `0c09e4ac` | `pl_find_move_input` | `c_body` | Searches the move command list for the pressed buttons and direction |
| `0c09e7fc` | `pl_should_walk` | `c_body` | Tests if the stick input means walking instead of running |
| `0c09e89a` | `pl_has_item_action` | `c_body` | Tests if a free-handed fighter can start an item action |
| `0c09e8e4` | `pl_has_item_action_copy` | `c_body` | Unused copy of pl_has_item_action |
| `0c09e910` | `pl_check_evade_input` | `c_body` | Tests the input that evades or counters a close attack |
| `0c09eb32` | `pl_match_neutral_move_input` | `c_body` | Tests the buttons of one move command without direction |
| `0c09eb8c` | `pl_check_any_combo_input` | `c_body` | Tests once per attack for any move input |
| `0c09ebd4` | `pl_check_next_combo_move` | `c_body` | Tests the two follow-up moves of the current move |
| `0c09f2e2` | `pl_apply_air_control` | `c_body` | Moves a jumping fighter by the stick |
| `0c09f8e0` | `pl_set_run_velocity` | `c_body` | Sets the run velocity from the character speed and the stick |
| `0c09fa84` | `pl_start_run_motion` | `c_body` | Starts the run motion for the held item |
| `0c09fdf6` | `pl_can_start_state33` | `c_body` | Tests if state 33 can start from the input command |
| `0c09fe68` | `pl_can_enter_state34_climb` | `c_body` | Tests if an airborne fighter can grab a climbable object of kind 1 |
| `0c09feba` | `pl_can_enter_state26_climb` | `c_body` | Tests if an airborne fighter can grab a climbable object of kind 2 |
| `0c09ff0c` | `pl_can_enter_state36_hang` | `c_body` | Tests if an airborne fighter can hang on a wall entry of kind 9 |
| `0c0a0030` | `pl_is_touching_wall_kind9` | `c_body` | Tests if a wall entry of kind 9 is touched |
| `0c0a0074` | `pl_is_below_wall_kind9` | `c_body` | Tests if a free-handed fighter touches a kind 9 wall entry from below |
| `0c0a00e4` | `pl_can_enter_state39_hang` | `c_body` | Tests if an airborne fighter can hang on a wall entry of kind 10 |
| `0c0a0188` | `pl_is_below_wall_kind10` | `c_body` | Tests if a kind 10 wall entry is touched from below |
| `0c0a01ec` | `pl_can_pick_obj_in_air` | `c_body` | Tests if an airborne fighter can take the near object |
| `0c0a022e` | `pl_snap_to_climb_obj_kind1` | `c_body` | Places a fighter beside a climbable object of kind 1 |
| `0c0a02d4` | `pl_snap_to_climb_obj_kind2` | `c_body` | Places and turns a fighter beside a climbable object of kind 2 |
| `0c0a10b6` | `pl_is_moving_toward_obj` | `c_body` | Tests if a fighter moves toward an object within 40 degrees |
| `0c0a1162` | `pl_is_running_at_vault_obj` | `c_body` | Tests if a fighter runs into an object it can vault |
| `0c0a18f8` | `pl_can_start_throw` | `c_body` | Tests if a throw can start and sets its direction |
| `0c0a1a60` | `pl_start_button_special` | `c_body` | Starts power special 1-4 by button and ground or air |
| `0c0a2666` | `pl_try_cancel_into_special` | `c_body` | Cancels into a power special when the buttons allow it |
| `0c0a2830` | `pl_put_opponent_in_state29` | `c_body` | Puts the opponent in the thrown state |
| `0c0a2c76` | `pl_trigger_obj_on_contact10` | `c_body` | Sets the object mode to 1 when a contact of type 10 exists |
| `0c0a2cc4` | `pl_run_attack_steer` | `c_body` | Steers a running attack by the stick and climbs small steps |
| `0c0a2ee8` | `snd_pad_update_noop` | `c_body` | Empty sound hook of the pad update |
| `0c0a2f5c` | `snd_stop_all_ports` | `c_body` | Sends the stop command to the sound driver |
| `0c0a2f66` | `snd_stop_port` | `c_body` | Sends the stop command for one sound port |
| `0c0a3062` | `snd_set_output_mode` | `c_body` | Sets the sound output mode and the base music volume |
| `0c0a3274` | `snd_check_adx_errors` | `c_body` | Stops ADX streams that report an error and counts the errors |
| `0c0a32dc` | `res_load_select_sound_banks` | `c_body` | Loads the sound bank of the select screens |
| `0c0a3304` | `res_load_title_sound_noop` | `c_body` | Empty sound bank hook of the title screen |
| `0c0a3308` | `res_load_ending_sound_banks` | `c_body` | Loads the sound banks of an ending |
| `0c0a3426` | `res_load_sound_test_bank` | `c_body` | Loads a voice bank for the sound test |
| `0c0a375c` | `snd_play_coin_se` | `c_body` | Plays the coin sound (425) |
| `0c0a3762` | `snd_play_hit_se` | `c_body` | Plays the hit sound 0-10 on the side of a fighter |
| `0c0a3792` | `snd_block_se_noop` | `c_body` | Empty sound hook of a blocked hit |
| `0c0a3824` | `pl_play_common_motion_sounds` | `c_body` | Plays the common sounds by motion and frame |
| `0c0a3988` | `pl_play_common_motion_voices` | `c_body` | Plays the common voices by motion and frame |
| `0c0a3cb0` | `snd_play_jump_se` | `c_body` | Plays the jump sound |
| `0c0a3cd6` | `snd_play_high_jump_se` | `c_body` | Plays the high jump sound and the character voice |
| `0c0a3d16` | `snd_play_throw_start_se` | `c_body` | Plays the throw sound for the normal or power form |
| `0c0a3d5c` | `snd_play_floor_impact_se` | `c_body` | Plays the hard impact sound of the floor type |
| `0c0a3dcc` | `snd_play_floor_land_se` | `c_body` | Plays the landing sound of the floor type |
| `0c0a3e10` | `snd_play_floor_footstep_se` | `c_body` | Plays the footstep sound of the floor type |
| `0c0a3e64` | `snd_play_floor_step_se` | `c_body` | Plays the hop step sound of the floor type |
| `0c0a3ea8` | `snd_play_wall_hit_se` | `c_body` | Plays the sound of a fighter hitting a wall |
| `0c0a3eec` | `snd_play_ending_se` | `c_body` | Plays a sound of the ending scripts |
| `0c0a3f0e` | `snd_play_boss_event_se` | `c_body` | Plays a sound of the boss transformation event |
| `0c0a3f50` | `snd_play_attract_demo_se` | `c_body` | Plays a sound of the attract demo |
| `0c0a3fa4` | `snd_play_ending_voice` | `c_body` | Plays a character voice of the ending scripts |
| `0c0a3fce` | `snd_play_test_inst` | `c_body` | Sound test row INST: plays a music or instrument request 0-39 |
| `0c0a4030` | `snd_play_test_common_se` | `c_body` | Sound test row COMMON: plays a common sound |
| `0c0a4070` | `snd_play_test_player_voice` | `c_body` | Sound test row PLAYER: plays a character voice |
| `0c0a40b0` | `snd_play_test_select_se` | `c_body` | Sound test row SELE: plays a select screen sound |
| `0c0a40e4` | `snd_play_test_stage_se` | `c_body` | Sound test row STAGE SE: plays a stage sound |
| `0c0a413a` | `snd_play_test_henshin_se` | `c_body` | Sound test row HENSHIN: plays a transformation sound |
| `0c0a416c` | `snd_play_test_ending_se` | `c_body` | Sound test row ENDING: plays an ending sound |
| `0c0a419c` | `menu_scene_noop_stub` | `c_body` | Empty function at the start of the select menu file |
| `0c0a43b8` | `menu_set_next_cpu_opponent` | `c_body` | Sets the stage and the CPU opponent from the win record of a side |
| `0c0a4604` | `menu_player_select_finish_step` | `c_body` | Closes the character select and enters the next scene |
| `0c0a502e` | `menu_go_to_stage_select` | `c_body` | Sends the game work to the stage select scene |
| `0c0a5086` | `menu_stage_select_start_step` | `c_body` | Stage select: stops the music and chooses the free or the automatic select |
| `0c0a519c` | `menu_stage_select_move_cursor` | `c_body` | Stage select: moves the cursor and skips locked stages |
| `0c0a5240` | `menu_stage_select_pick_step` | `c_body` | Stage select: timer, cursor input and choice |
| `0c0a5506` | `menu_stage_select_confirm_step` | `c_body` | Stage select: waits for the end of the choice animation |
| `0c0a55c6` | `menu_stage_select_free_dispatch` | `c_body` | Stage select by a player: dispatches the steps |
| `0c0a5612` | `menu_stage_select_auto_start` | `c_body` | Automatic stage select: chooses the first step |
| `0c0a58f4` | `menu_stage_select_auto_next_step` | `c_body` | Automatic stage select: sets the next CPU opponent and plays the animation |
| `0c0a5cb8` | `menu_vs_screen_dispatch` | `c_body` | Versus screen: intro, then the names of the fighters |
| `0c0a5cea` | `menu_stage_select_finish_step` | `c_body` | Closes the stage select and starts the battle load |
| `0c0a65a8` | `menu_ui_task_open_model7` | `c_body` | Menu task: grows and turns model 7 of the select opening |
| `0c0a6b6e` | `menu_ui_task_open_model6` | `c_body` | Menu task: grows model 6 of the select opening |
| `0c0a703e` | `menu_ui_task_char_select_model2` | `c_body` | Menu task: model 2 of the character select, drops when the stage select starts |
| `0c0a7320` | `menu_ui_task_char_select_spin` | `c_body` | Menu task: slowly turning models 4 and 5 of the character select |
| `0c0a94f0` | `menu_stage_select_marker_task` | `c_body` | Menu task: marker of the chosen stage |
| `0c0aa93c` | `menu_ui_task_stage_select_model9` | `c_body` | Menu task: model 9 of the stage select, turns with its owner |
| `0c0abd84` | `obj_reset_part_transforms` | `c_body` | Resets position, rotation and scale of all object parts |
| `0c0abde0` | `obj_reset_part_pos_rot` | `c_body` | Resets position and rotation of all object parts |
| `0c0ac4d0` | `stage_update_object_culling` | `c_body` | Updates the distance culling of the free stage objects by kind |
| `0c0ac55c` | `pl_can_use_item` | `c_body` | Tests if a character may use an item type |
| `0c0ac5c4` | `obj_find_contact_player` | `c_body` | Returns the fighter that touches an object |
| `0c0ac640` | `obj_is_touched_by_landing_player` | `c_body` | Tests if a landing fighter touches an object |
| `0c0ac672` | `obj_is_touching_kind2` | `c_body` | Tests if an object touches a class 2 object of kind 2 |
| `0c0ac6ba` | `obj_can_interact_rule0` | `c_body` | Interaction rule 0: object is not disabled |
| `0c0ac6cc` | `obj_can_interact_rule1` | `c_body` | Interaction rule 1: touched object of kind 2 |
| `0c0ac6f6` | `obj_can_interact_rule2` | `c_body` | Interaction rule 2: touched object of kind 3 |
| `0c0ac714` | `obj_can_interact_rule5` | `c_body` | Interaction rule 5: object of kind 1 that is allowed by its record |
| `0c0ac72e` | `obj_can_interact_rule6` | `c_body` | Interaction rule 6: object of kind 1 or 6 |
| `0c0ac748` | `obj_can_interact_rule7` | `c_body` | Interaction rule 7: object of kind 1 |
| `0c0ac752` | `obj_can_interact_rule9` | `c_body` | Interaction rule 9: object that is solid |
| `0c0ac75e` | `obj_can_interact_rule10` | `c_body` | Interaction rule 10: always allowed |
| `0c0ac762` | `obj_can_interact_rule11` | `c_body` | Interaction rule 11: touched object of kind 4 |
| `0c0ac8dc` | `pl_boss_spawn_hit_bodies` | `c_body` | Spawns the eight hit bodies of the boss |
| `0c0ac900` | `pl_boss_spawn_hit_body` | `c_body` | Spawns one hit body bound to a boss part |
| `0c0ac9a4` | `pl_boss_update_hit_body` | `c_body` | Moves a hit body with its boss part |
| `0c0ace1c` | `fx_spawn_smoke_and_debris` | `c_body` | Spawns smoke and debris with a stage sound |
| `0c0acf90` | `fx_update_debris_sprites` | `c_body` | Moves five debris sprites for 15 frames |
| `0c0ad1fa` | `stage_type01_free_init` | `c_body` | Stage object type 1: starts the free mode |
| `0c0ad254` | `stage_type01_is_on_volume` | `c_body` | Stage object type 1: tests if it stands on a stage volume |
| `0c0ad2f2` | `stage_type01_free_fall` | `c_body` | Stage object type 1: falls until it rests |
| `0c0ad352` | `stage_type01_mode_00_free` | `c_body` | Stage object type 1: free mode dispatcher |
| `0c0ad408` | `stage_type01_held_init` | `c_body` | Stage object type 1: is lifted by a fighter |
| `0c0ad46e` | `stage_type01_held_noop` | `c_body` | Stage object type 1: empty held step |
| `0c0ad670` | `stage_type01_thrown_flight` | `c_body` | Stage object type 1: thrown flight and breaking |
| `0c0ad744` | `stage_type01_thrown_dispatch` | `c_body` | Stage object type 1: thrown mode dispatcher |
| `0c0ad75e` | `stage_type01_mode_06_thrown` | `c_body` | Stage object type 1: mode 6, thrown |
| `0c0ad762` | `stage_type01_mode_07_thrown` | `c_body` | Stage object type 1: mode 7, thrown |
| `0c0ad766` | `stage_type01_thrown_dispatch_b` | `c_body` | Stage object type 1: thrown mode dispatcher used by modes 8 and 9 |
| `0c0ad79c` | `stage_type01_mode_08_thrown` | `c_body` | Stage object type 1: mode 8, thrown |
| `0c0ad7a0` | `stage_type01_mode_09_thrown` | `c_body` | Stage object type 1: mode 9, thrown |
| `0c0ad7a4` | `stage_type01_check_blocked` | `c_body` | Stage object type 1: climbs steps or breaks when blocked |
| `0c0ad91c` | `stage_type01_mode_12_move` | `c_body` | Stage object type 1: moves in mode 12 |
| `0c0ad984` | `stage_type01_mode_12` | `c_body` | Stage object type 1: mode 12 dispatcher |
| `0c0adaa6` | `stage_type01_mode_10_move` | `c_body` | Stage object type 1: moves in mode 10 |
| `0c0adb42` | `stage_type01_mode_10` | `c_body` | Stage object type 1: mode 10 dispatcher |
| `0c0adc60` | `stage_type01_mode_11_move` | `c_body` | Stage object type 1: moves in mode 11 |
| `0c0adcc8` | `stage_type01_mode_11` | `c_body` | Stage object type 1: mode 11 dispatcher |
| `0c0adce2` | `stage_type01_shake_init` | `c_body` | Stage object type 1: starts shaking after a hit |
| `0c0adcf4` | `stage_type01_shake_step` | `c_body` | Stage object type 1: shakes for 15 frames |
| `0c0add38` | `stage_type01_shake_end` | `c_body` | Stage object type 1: returns to the free mode |
| `0c0add40` | `stage_type01_mode_01_shake` | `c_body` | Stage object type 1: shake mode dispatcher |
| `0c0addb0` | `stage_type01_respawn_init` | `c_body` | Stage object type 1: hides at its layout position |
| `0c0addde` | `stage_type01_respawn_wait` | `c_body` | Stage object type 1: waits, blinks and returns |
| `0c0adf60` | `stage_type01_dropped_fall` | `c_body` | Stage object type 1: dropped, bounces and rests |
| `0c0adfd2` | `stage_type01_mode_04_dropped` | `c_body` | Stage object type 1: dropped mode dispatcher |
| `0c0ae224` | `stage_type02_free_init` | `c_body` | Stage object type 2: starts the free mode |
| `0c0ae258` | `stage_type02_free_noop` | `c_body` | Stage object type 2: empty free step |
| `0c0ae25c` | `stage_type02_mode_00_free` | `c_body` | Stage object type 2: free mode dispatcher |
| `0c0ae276` | `stage_type02_held_init` | `c_body` | Stage object type 2: starts the held mode |
| `0c0ae284` | `stage_type02_held_noop` | `c_body` | Stage object type 2: empty held step |
| `0c0ae396` | `stage_type02_mode_18_noop` | `c_body` | Stage object type 2: empty step of mode 18 |
| `0c0ae3e4` | `stage_type02_shake_init` | `c_body` | Stage object type 2: starts shaking after a hit |
| `0c0ae3ec` | `stage_type02_shake_step` | `c_body` | Stage object type 2: shakes for 15 frames |
| `0c0ae488` | `stage_type02_shake_end` | `c_body` | Stage object type 2: returns to the free mode |
| `0c0ae490` | `stage_type02_mode_01_shake` | `c_body` | Stage object type 2: shake mode dispatcher |
| `0c0ae4b2` | `stage_type02_break_init` | `c_body` | Stage object type 2: starts breaking |
| `0c0ae4c0` | `stage_type02_break_finish` | `c_body` | Stage object type 2: break effects, then waits for the respawn |
| `0c0ae4d6` | `stage_type02_mode_02_break` | `c_body` | Stage object type 2: break mode dispatcher |
| `0c0ae4f0` | `stage_type02_respawn_init` | `c_body` | Stage object type 2: hides at its layout position |
| `0c0ae520` | `stage_type02_respawn_wait` | `c_body` | Stage object type 2: waits, blinks and returns |
| `0c0ae682` | `stage_type02_dropped_fly` | `c_body` | Stage object type 2: flies away for 120 frames |
| `0c0ae712` | `stage_type02_mode_04_dropped` | `c_body` | Stage object type 2: dropped mode dispatcher |
| `0c0ae894` | `stage_type12_mode_00_noop` | `c_body` | Stage object type 12: empty step of mode 0 |
| `0c0ae9d0` | `stage_type08_mode_00_noop` | `c_body` | Stage object type 8: empty step of mode 0 |
| `0c0af000` | `stage_type04_mode_00_spin` | `c_body` | Stage object type 4: turns subtype 1 in mode 0 |
| `0c0af644` | `stage_gimmick_08_update` | `c_body` | Gimmick 8: moves and swings its parts on sine curves |
| `0c0af9f0` | `stage_gimmick_10_spawn` | `c_body` | Gimmick 10: spawns the timed hazard and its two flaps |
| `0c0afac2` | `stage_gimmick_10_step_sprite` | `c_body` | Gimmick 10: steps the three-frame sprite |
| `0c0afb0a` | `stage_gimmick_10_rearm_hit` | `c_body` | Gimmick 10: enables its hit again every 60 frames |
| `0c0afb68` | `stage_gimmick_10_update` | `c_body` | Gimmick 10: rises, warns, hits and sinks |
| `0c0aff3c` | `stage_gimmick_10_spawn_flaps` | `c_body` | Gimmick 10: spawns the two flaps |
| `0c0b0048` | `stage_gimmick_10_update_flaps` | `c_body` | Gimmick 10: opens and closes the flaps with the hazard |
| `0c0b0314` | `stage_gimmick_11_spawn_pair` | `c_body` | Gimmick 11: spawns both halves |
| `0c0b04d4` | `stage_gimmick_spawn_hazard_sprite` | `c_body` | Spawns an animated hazard sprite that deals damage |
| `0c0b0600` | `stage_gimmick_update_hazard_sprite` | `c_body` | Animates the hazard sprite, renews its hit and shrinks it |
| `0c0b0ca4` | `stage_gimmick_18_scroll_uv` | `c_body` | Gimmick 18: scrolls the textures of three parts |
| `0c0b1028` | `stage_gimmick_19_scroll_uv` | `c_body` | Gimmick 19: scrolls its texture by kind |
| `0c0b13c8` | `stage_gimmick_20_update_zone` | `c_body` | Gimmick 20 (bird): finds the zone of a bird |
| `0c0b146e` | `stage_gimmick_20_is_turn_negative` | `c_body` | Gimmick 20 (bird): tests the turn direction between two angles |
| `0c0b147c` | `stage_gimmick_20_turn_to_target` | `c_body` | Gimmick 20 (bird): turns to the target angle and stops there |
| `0c0b1508` | `stage_gimmick_20_turn_step` | `c_body` | Gimmick 20 (bird): turns by some degrees |
| `0c0b1536` | `stage_gimmick_20_set_target_angle` | `c_body` | Gimmick 20 (bird): computes the angle to the target point |
| `0c0b1652` | `stage_gimmick_20_target_distance` | `c_body` | Gimmick 20 (bird): distance to the target point |
| `0c0b3614` | `stage_gimmick_28_roll` | `c_body` | Gimmick 28: rolls faster and moves along X |
| `0c0b36bc` | `stage_gimmick_28_spawn_break_fx` | `c_body` | Gimmick 28: spawns the impact rings |
| `0c0b3bd0` | `stage_gimmick_28_update_child` | `c_body` | Gimmick 28: child part that follows a path, waits and fades |
| `0c0b4d54` | `stage_gimmick_35_update` | `c_body` | Gimmick 35: turns two parts by one degree per frame |
| `0c0b5298` | `stage_gimmick_37_fade_near_camera` | `c_body` | Gimmick 37: fades when the camera is close |
| `0c0b5420` | `stage_gimmick_38_random_pos` | `c_body` | Gimmick 38: picks a random start position |
| `0c0b6c5c` | `fx_update_thrown_item_kind` | `c_body` | Animates a thrown item effect until it hits or 180 frames pass |
| `0c0b7998` | `fx08_init_charge_particle` | `c_body` | Effect 8: places one particle on a random sphere point |
| `0c0b7fa0` | `fx08_gather_particles` | `c_body` | Effect 8: gathers particles at the fighter |
| `0c0b8084` | `fx08_fly_to_opponent` | `c_body` | Effect 8: flies and turns to the opponent |
| `0c0b83dc` | `fx08_burst` | `c_body` | Effect 8: spawns the end burst |
| `0c0b83fc` | `fx08_destroy` | `c_body` | Effect 8: destroys the effect |
| `0c0bd640` | `fx_spawn_gunrock_rock` | `c_body` | Spawns a thrown rock of Gunrock's power attack |
| `0c0bd930` | `fx_update_gunrock_rock` | `c_body` | Moves Gunrock's rock until it hits or its time ends |
| `0c0bea16` | `fx_update_four_particle_trail` | `c_body` | Animates the four-part trail effect |
| `0c0bed78` | `fx_spawn_garuda_falling_shot` | `c_body` | Spawns one of Garuda's ten falling shots |
| `0c0bf046` | `fx_update_garuda_falling_shot` | `c_body` | Drops a shot from above the opponent |
| `0c0bf488` | `fx_spawn_garuda_throw_fx` | `c_body` | Spawns one of the nine effect kinds of Garuda's throws |
| `0c0bf86e` | `fx_update_garuda_throw_fx` | `c_body` | Animates Garuda's throw effects by kind |
| `0c0bfe20` | `fx_garuda_throw_follow_body` | `c_body` | Garuda's throw effect: follows part 2 of the fighter |
| `0c0bfe76` | `fx_garuda_throw_follow_part4` | `c_body` | Garuda's throw effect: follows part 4 of the fighter |
| `0c0bfecc` | `fx_spawn_garuda_spin_aura` | `c_body` | Spawns two counter-rotating aura parts around Garuda |
| `0c0c00aa` | `fx_update_garuda_spin_aura` | `c_body` | Turns and fades Garuda's aura parts |
| `0c0c033c` | `fx_spawn_garuda_hand_shot` | `c_body` | Spawns a shot that charges at Garuda's hand |
| `0c0c0532` | `fx_update_garuda_hand_shot` | `c_body` | Grows the shot at the hand, then fires it |
| `0c0c07bc` | `math_calc_velocity_to_point` | `c_body` | Computes a velocity toward a point with a pitch limited to 60 degrees |
| `0c0c1360` | `fx_spawn_ayame_spin_burst` | `c_body` | Spawns the ten-part spinning burst of Ayame |
| `0c0c15be` | `fx_update_ayame_spin_burst` | `c_body` | Grows and fades Ayame's spinning burst and renews its hit |
| `0c0c1d42` | `fx25_step_sprite` | `c_body` | Effect 25: steps the eight-frame sprite |
| `0c0c209c` | `fx26_step_sprite` | `c_body` | Effect 26: steps the eight-frame sprite every five frames |
| `0c0c20ee` | `fx26_step_sprite_fast` | `c_body` | Effect 26: steps the eight-frame sprite every four frames |
| `0c0c264a` | `fx28_step_sprite` | `c_body` | Effect 28: steps the eight-frame sprite |
| `0c0c339a` | `fx31_sync_inner_scale` | `c_body` | Effect 31: keeps the inner part at a tenth of the scale |
| `0c0c3408` | `fx31_set_kind` | `c_body` | Effect 31: sets the models and flags of its kind |
| `0c0c3ab2` | `fx31_is_attack_changed` | `c_body` | Effect 31: tests if the owner's attack changed |
| `0c0c3c68` | `fx31_attack_throw_out` | `c_body` | Effect 31: attack that flies out from the hand |
| `0c0c3e24` | `fx31_attack_slam_down` | `c_body` | Effect 31: attack that grows and slams down |
| `0c0c5108` | `fx33_step_sprite` | `c_body` | Effect 33: steps the sixteen-frame sprite |
| `0c0c54b8` | `fx_update_expanding_flash` | `c_body` | Grows a flash to its size with a sound, then fades it |
| `0c0c55cc` | `fx_update_drifting_fade` | `c_body` | Waits, then drifts forward and fades |
| `0c0c571c` | `fx_spawn_kraken_hook` | `c_body` | Spawns the hook that Kraken fires from his arm |
| `0c0c58da` | `fx_kraken_hook_has_hit_opponent` | `c_body` | Tests if Kraken's hook touches the opponent |
| `0c0c5906` | `fx_kraken_hook_start_retract` | `c_body` | Starts the return of Kraken's hook |
| `0c0c5920` | `fx_update_kraken_hook` | `c_body` | Moves Kraken's hook out, holds and returns it |
| `0c0c6094` | `fx_spawn_kraken_bomb` | `c_body` | Spawns a bomb that Kraken throws at the opponent |
| `0c0c62bc` | `fx_update_kraken_bomb` | `c_body` | Moves Kraken's bomb until it hits or its fuse ends |
| `0c0c63c4` | `item_bomb_init_fuse_parts` | `c_body` | Sets the models of the bomb fuse and its flame |
| `0c0c6424` | `item_bomb_update_fuse` | `c_body` | Shortens the bomb fuse and moves the flame with it |
| `0c0c681a` | `fx34_pulse_scale` | `c_body` | Effect 34: grows and shrinks between scales 4 and 8 |
| `0c0c688a` | `fx34_space_tail_parts` | `c_body` | Effect 34: spaces the three tail parts |
| `0c0c68cc` | `fx34_home_on_opponent` | `c_body` | Effect 34: turns to the opponent by a limited angle |
| `0c0c69e8` | `fx34_try_launch` | `c_body` | Effect 34: starts flying when the owner leaves the cast motion |
| `0c0c8460` | `fx_thrown_object_emit_sprite` | `c_body` | Thrown object effect: starts the next of three sprites |
| `0c0c8580` | `fx_thrown_object_pulse_parts` | `c_body` | Thrown object effect: turns and pulses two parts |
| `0c0c9526` | `fx_trail_update_flash` | `c_body` | Trail chain: animates the flash at its end |
| `0c0c9834` | `fx_spawn_boss_beam` | `c_body` | Spawns the beam of the boss |
| `0c0c9962` | `fx_follow_owner_boss_segment_flash` | `c_body` | Effect 041820: copies the position and timer of its owner |
| `0c0c9982` | `fx_is_owner_ending_boss_segment_flash` | `c_body` | Effect 041820: tests if its owner is ending |
| `0c0c99c0` | `fx_boss_beam_set_length` | `c_body` | Boss beam: spreads its length over the beam parts |
| `0c0c9a4c` | `fx_boss_beam_follow_owner` | `c_body` | Boss beam: takes position and direction from the boss |
| `0c0c9b08` | `fx_update_boss_beam` | `c_body` | Boss beam: grows, tests hits and ends |
| `0c0c9eb8` | `fx_boss_beam_check_hits` | `c_body` | Boss beam: shortens at a hit and spawns the impact effects |
| `0c0ca050` | `fx_boss_beam_move_pulse` | `c_body` | Boss beam: moves the light pulse along the beam |
| `0c0ca124` | `fx_boss_beam_spawn_segment` | `c_body` | Boss beam: spawns one hit segment |
| `0c0ca198` | `fx_boss_beam_update_segment` | `c_body` | Boss beam: updates one hit segment |
| `0c0ca268` | `fx_spawn_boss_shot` | `c_body` | Spawns one of the boss shots that start from fixed slots around its body |
| `0c0ca67e` | `fx_update_boss_shot` | `c_body` | Charges a boss shot, then flies and turns to the target |
| `0c0cb252` | `fx_spark_pair_update_flash` | `c_body` | Spark pair: grows and fades the flash |
| `0c0cb2aa` | `fx_spark_pair_update_column` | `c_body` | Spark pair: raises the second part |
| `0c0cb344` | `fx_update_spark_pair` | `c_body` | Spark pair: tick |
| `0c0cb3b8` | `fx_spawn_spark_pair_hit` | `c_body` | Spark pair: spawns the rising hit body |
| `0c0cb456` | `fx_update_spark_pair_hit` | `c_body` | Spark pair: raises the hit body by 1000 units |
| `0c0cb50c` | `fx_spawn_boss_shockwave` | `c_body` | Spawns the shock wave in front of the boss |
| `0c0cb5d6` | `fx_update_boss_shockwave` | `c_body` | Spreads and fades the boss shock wave |
| `0c0cb994` | `fx_spawn_boss_slant_beam` | `c_body` | Spawns the slanted beam that starts at body part 18 of the boss |
| `0c0cba6e` | `fx_update_boss_slant_beam` | `c_body` | Lengthens the slanted boss beam until it hits |
| `0c0cbd88` | `fx_update_boss_slant_beam_ground` | `c_body` | Spreads and flattens the ground effect of the slanted boss beam |
| `0c0cc064` | `item_director_noop_stub_1` | `c_body` | Empty function before the item director (first of four) |
| `0c0cc068` | `item_director_noop_stub_2` | `c_body` | Empty function before the item director (second of four) |
| `0c0cc06c` | `item_director_noop_stub_3` | `c_body` | Empty function before the item director (third of four) |
| `0c0cc070` | `item_director_noop_stub_4` | `c_body` | Empty function before the item director (fourth of four) |
| `0c0cc074` | `item_director_init` | `c_body` | Resets the item director and creates the first power stones |
| `0c0cc7fc` | `item_director_queue_kind` | `c_body` | Puts an item kind in front of the spawn queue |
| `0c0ccb60` | `item_director_get_camera_zone` | `c_body` | Returns the stage zone (0-8) of the camera |
| `0c0ccbca` | `item_director_update_spot_order` | `c_body` | Orders the four spawn spots by the camera zone |
| `0c0ccbfe` | `item_spawn_target_markers` | `c_body` | Spawns the two markers of objects in reach |
| `0c0ccc98` | `item_update_target_markers` | `c_body` | Places each marker over the object in reach of its fighter |
| `0c0ccf38` | `pl_get_part_by_type` | `c_body` | Returns a fighter model part by part type and index |
| `0c0ccfba` | `math_clamp_angle16` | `c_body` | Clamps a 16-bit angle to a range |
| `0c0cd028` | `testmode_menu_scene_update` | `c_body` | Loads the system settings and runs the test menu |
| `0c0cd0de` | `testmode_main_menu` | `c_body` | Test menu: list of tests and dispatcher of the chosen one |
| `0c0cd1ea` | `testmode_game_check_menu` | `c_body` | Test menu GAME CHECK: motion, hit, stage, background and ending checks |
| `0c0cd2f4` | `testmode_input_screen` | `c_body` | Test menu INPUT TEST: shows levers and buttons |
| `0c0cd576` | `testmode_output_screen` | `c_body` | Test menu OUTPUT TEST: coin lock texts |
| `0c0cd58e` | `testmode_sound_screen` | `c_body` | Test menu SOUND TEST: voice pack and sound requests |
| `0c0cdac0` | `testmode_draw_color_bars` | `c_body` | Draws the colour bars texture |
| `0c0cdb34` | `testmode_dot_screen` | `c_body` | Test menu DOT TEST |
| `0c0cdb70` | `testmode_game_data_counters_screen` | `c_body` | Test menu GAME DATA: coins, plays, time and character counters |
| `0c0cdd60` | `testmode_configuration_screen` | `c_body` | Test menu CONFIGURATION: system and game settings |
| `0c0ce404` | `testmode_draw_string_list` | `c_body` | Draws a list of strings, one every two lines |
| `0c0ce530` | `testmode_move_config_cursor` | `c_body` | Moves the settings cursor and skips the locked rows |
| `0c0ce634` | `testmode_draw_config_values_a` | `c_body` | Draws the setting values with offset table 0c33ef7c |
| `0c0ce6b0` | `testmode_draw_config_values_b` | `c_body` | Draws the setting values with offset table 0c33ef8a |
| `0c0ce72c` | `testmode_draw_game_config_values` | `c_body` | Draws the game setting values |
| `0c0ce910` | `testmode_draw_text_table_8px` | `c_body` | Draws a text table with an 8 pixel grid |
| `0c0ce99a` | `testmode_draw_game_config_options` | `c_body` | Draws the game settings and their values |
| `0c0cea90` | `testmode_edit_game_config_option` | `c_body` | Moves the cursor and changes a game setting |
| `0c0cf202` | `testmode_start_noop_stub` | `c_body` | Empty start hook of the test mode |
| `0c0cf240` | `testmode_draw_select_menu` | `c_body` | Draws a menu and moves its cursor |
| `0c0cf3d0` | `testmode_scene_update` | `c_body` | Test mode scene: start hook, then the test menu |
| `0c0cf898` | `dbgmotion_update_pad_repeat` | `c_body` | Motion viewer: repeats a held button after 30 frames |
| `0c0cf8de` | `dbgmotion_step_motion` | `c_body` | Motion viewer: steps the motion and counts its frames |
| `0c0cfeb0` | `dbgedit_init_camera` | `c_body` | Hit editor: sets the camera distance and yaw |
| `0c0d00c8` | `dbgedit_player_task` | `c_body` | Hit editor: fighter task, sets its timer once |
| `0c0d00ea` | `dbgedit_player_task_noop_stub` | `c_body` | Hit editor: empty fighter task hook |
| `0c0d0d80` | `dbgedit_update_player_editor` | `c_body` | Hit editor: chooses motion, parameter or hit editing by the held button |
| `0c0d0e50` | `dbgedit_edit_player_params` | `c_body` | Hit editor: changes character, motion and form |
| `0c0d1848` | `dbgedit_hit_select_set_a` | `c_body` | Hit editor group 0: chooses a hit set |
| `0c0d18f8` | `dbgedit_hit_select_set_b` | `c_body` | Hit editor groups 1 and 2: chooses a hit set |
| `0c0d19ac` | `dbgedit_hit_select_entry_a` | `c_body` | Hit editor group 0: chooses an entry of the set |
| `0c0d1aec` | `dbgedit_hit_select_entry_b` | `c_body` | Hit editor groups 1 and 2: chooses an entry of the set |
| `0c0d1c96` | `dbgedit_hit_edit_entry_a` | `c_body` | Hit editor group 0: changes part, shape and index of an entry |
| `0c0d1e64` | `dbgedit_hit_edit_entry_b` | `c_body` | Hit editor group 1: changes part, shape and index of an entry |
| `0c0d2018` | `dbgedit_hit_edit_entry_c` | `c_body` | Hit editor group 2: changes part, shape and index of an entry |
| `0c0d21fc` | `dbgedit_hit_change_shape_value` | `c_body` | Hit editor: chooses and changes one value of a shape |
| `0c0d22a0` | `dbgedit_hit_edit_shape_a` | `c_body` | Hit editor group 0: changes the shape of an entry |
| `0c0d2328` | `dbgedit_hit_edit_shape_b` | `c_body` | Hit editor group 1: changes the shape of an entry |
| `0c0d2398` | `dbgedit_hit_edit_shape_c` | `c_body` | Hit editor group 2: changes the shape of an entry |
| `0c0d2424` | `dbgedit_hit_update` | `c_body` | Hit editor: runs the handler of the current group and step |
| `0c0d2a70` | `dbgedit_draw_hit_shapes` | `c_body` | Hit editor: draws the hit shapes of the object |
| `0c0d2a84` | `dbgedit_draw_noop_stub` | `c_body` | Hit editor: empty drawing hook |
| `0c0d2d22` | `dbgkey_update_pad_repeat` | `c_body` | Key editor: repeats a held direction after 10 frames |
| `0c0d320a` | `attract_restart_sequence` | `c_body` | Attract mode: clears the screen and starts with the first screen |
| `0c0d3270` | `attract_capcom_logo_start` | `c_body` | Capcom logo screen: loads the scene, music and fade |
| `0c0d32dc` | `attract_capcom_logo_wait` | `c_body` | Capcom logo screen: waits 360 frames, then fades out |
| `0c0d3350` | `attract_capcom_logo_end` | `c_body` | Capcom logo screen: goes to the next screen |
| `0c0d3366` | `attract_screen_capcom_logo` | `c_body` | Capcom logo screen: step dispatcher |
| `0c0d3be6` | `attract_ranking_scene_start` | `c_body` | Ranking screen: sets up a CPU fight behind the ranking |
| `0c0d3d50` | `attract_ranking_scene_step` | `c_body` | Ranking screen: shows the time or versus ranking |
| `0c0d3e60` | `attract_ranking_scene_end` | `c_body` | Ranking screen: restarts the attract sequence |
| `0c0d3eb0` | `attract_unused_screen_start` | `c_body` | Unused attract screen: clears the screen |
| `0c0d3f00` | `attract_unused_screen_wait` | `c_body` | Unused attract screen: prints a text for 300 frames |
| `0c0d3f6e` | `attract_logo_screen_start` | `c_body` | Logo screen: loads the scene |
| `0c0d3fbe` | `attract_logo_screen_draw` | `c_body` | Logo screen: updates and draws the logo |
| `0c0d4010` | `attract_logo_screen_wait` | `c_body` | Logo screen: waits 600 frames, then fades out |
| `0c0d407e` | `attract_logo_screen_end` | `c_body` | Logo screen: goes to the next screen |
| `0c0d4094` | `attract_screen_logo` | `c_body` | Logo screen: step dispatcher |
| `0c0d40cc` | `attract_title_start` | `c_body` | Title demo: loads the scene and fades in |
| `0c0d4136` | `attract_title_draw` | `c_body` | Title demo: updates and draws the demo |
| `0c0d44c4` | `attract_urls_end` | `c_body` | Address screen: restarts the attract sequence |
| `0c0d452e` | `attract_press_start_screen` | `c_body` | Press start screen: logo, credit text and start check |
| `0c0d45fe` | `attract_check_start_button` | `c_body` | Attract mode: a start button leads to the game start |
| `0c0d4696` | `attract_press_start_noop_stub_a` | `c_body` | Press start screen: empty hook (first) |
| `0c0d46e0` | `attract_press_start_noop_stub_b` | `c_body` | Press start screen: empty hook (second) |
| `0c0d479e` | `game_get_omake_mode` | `c_body` | Returns the active extra game mode (1, 2 or 0) |
| `0c0d487e` | `game_play_request_omake_page` | `c_body` | Requests the extras page (new unlocks) after the game over screen |
| `0c0d48d6` | `game_pause_vibration_and_music` | `c_body` | Stops the vibration and lowers the music for the pause |
| `0c0d48ea` | `game_play_request_exit` | `c_body` | Leaves the play state with a next scene number |
| `0c0d5188` | `game_play_is_state_07` | `c_body` | Tests if the play state is 7 |
| `0c0d51d0` | `game_play_state_07_start` | `c_body` | Play state 7: stops effects and starts the challenger music |
| `0c0d5222` | `game_play_state_07_wait` | `c_body` | Play state 7: waits 100 frames, then goes to the character select |
| `0c0d5292` | `game_clear_step_counters` | `c_body` | Clears the ten step counters of the game state |
| `0c0d52aa` | `game_play_state_10_noop` | `c_body` | Play state 10: empty handler |
| `0c0d52e8` | `dbg_print_play_records` | `c_body` | Prints play time and records on the debug screen |
| `0c0d5428` | `game_count_play_time` | `c_body` | Counts the play time in frames, seconds, minutes and hours |
| `0c0d54ac` | `game_clear_omake_mode_flags` | `c_body` | Clears both extra game mode flags |
| `0c0d5ba8` | `dbg_print_entry_flags_both` | `c_body` | Prints the entry flags of both sides |
| `0c0d5bc0` | `ui_get_text_y_offset` | `c_body` | Returns the vertical text offset of the screen mode |
| `0c0d5c9a` | `ui_entry_draw_empty_slot` | `c_body` | Entry slot step 0: draws the start or wait text |
| `0c0d5cc4` | `ui_entry_draw_waiting_slot` | `c_body` | Entry slot step 1: draws the start or wait text |
| `0c0d5cee` | `ui_entry_draw_playing_slot` | `c_body` | Entry slot step 2: draws play time or wins |
| `0c0d5ece` | `ui_entry_draw_continue_slot` | `c_body` | Entry slot step 3: draws the wait text |
| `0c0d5ef2` | `ui_entry_draw_wait_unused_a` | `c_body` | Unused copy of the entry slot wait text (first) |
| `0c0d5f16` | `ui_entry_draw_wait_unused_b` | `c_body` | Unused copy of the entry slot wait text (second) |
| `0c0d5f3a` | `entry_is_challenge_blocked` | `c_body` | Tests if a side cannot join because the other side plays |
| `0c0d5f6a` | `entry_update_slot` | `c_body` | Runs the step of an entry slot and draws its text |
| `0c0d6098` | `entry_slot_begin_wait` | `c_body` | Entry slot step 0: goes to the wait for start |
| `0c0d609e` | `ui_entry_draw_message` | `c_body` | Draws an entry message of a side |
| `0c0d60e2` | `ui_entry_draw_blinking_start_a` | `c_body` | Draws the blinking start text of an empty slot |
| `0c0d6104` | `entry_join_player` | `c_body` | Puts a player into the game and resets the win record |
| `0c0d6190` | `entry_slot_wait_start` | `c_body` | Entry slot step 1: waits for the start button |
| `0c0d61c0` | `ui_entry_draw_blinking_start_b` | `c_body` | Draws the blinking start text of a waiting slot |
| `0c0d6212` | `entry_slot_check_leave` | `c_body` | Entry slot step 2: goes to continue or name entry when the player is out |
| `0c0d643c` | `name_entry_reset_initials` | `c_body` | Sets the default initials |
| `0c0d6460` | `rank_find_time_rank` | `c_body` | Finds the rank of a play time |
| `0c0d64e8` | `rank_insert_time` | `c_body` | Inserts a play time into the time ranking |
| `0c0d6630` | `rank_find_score_rank` | `c_body` | Finds the rank of a score |
| `0c0d665c` | `rank_insert_score` | `c_body` | Inserts a score into the score ranking |
| `0c0d6744` | `rank_find_win_rank` | `c_body` | Finds the rank of a number of wins |
| `0c0d6774` | `rank_insert_win` | `c_body` | Inserts a number of wins into the versus ranking |
| `0c0d6874` | `name_entry_draw` | `c_body` | Draws the rank and the initials |
| `0c0d699e` | `name_entry_replace_listed_initials` | `c_body` | Replaces initials that are in a table |
| `0c0d6a28` | `name_entry_is_button_pressed` | `c_body` | Tests the confirm buttons of the name entry |
| `0c0d6a56` | `name_entry_handle_input` | `c_body` | Changes letters and moves between the initials |
| `0c0d6ca2` | `name_entry_update` | `c_body` | Entry slot step 4: rank check, name entry and ranking insert |
| `0c0d6ef6` | `entry_slot_game_over_countdown` | `c_body` | Entry slot step 5: shows game over, then clears the slot |
| `0c0d6fac` | `name_entry_update_pad_repeat` | `c_body` | Repeats a held direction during the name entry |
| `0c0d7032` | `entry_start_player` | `c_body` | Sets the side and kind of a win record and joins the player |
| `0c0d7054` | `entry_is_start_pressed` | `c_body` | Tests the start button of a side |
| `0c0d7076` | `entry_count_play` | `c_body` | Counts a started play and always allows it |
| `0c0d708c` | `entry_try_join` | `c_body` | Joins a side, or both sides, when start is pressed |
| `0c0d7108` | `testmode_scene_run` | `c_body` | Scene that initialises the screen and runs the test mode menu |
| `0c0d71f4` | `menu_option_set_player_side` | `c_body` | Stores the side that started the game |
| `0c0d71fa` | `menu_option_enter_players` | `c_body` | Joins the players for the chosen side |
| `0c0d724a` | `menu_option_open_page` | `c_body` | Initialises the menu scene and opens a page |
| `0c0d7318` | `menu_option_scene_update` | `c_body` | Main update of the title and option menu scene |
| `0c0d7566` | `menu_option_return_to_title` | `c_body` | Leaves a menu page and returns to the title menu |
| `0c0d75bc` | `menu_title_intro_update` | `c_body` | Title menu: intro animation until start is pressed |
| `0c0d7758` | `menu_title_open_update` | `c_body` | Title menu: opens without the intro |
| `0c0d780c` | `menu_title_select_update` | `c_body` | Title menu: chooses an item, times out after 3600 frames |
| `0c0d78fa` | `menu_title_move_cursor` | `c_body` | Title menu: moves the cursor and skips locked items |
| `0c0d7a0a` | `input_get_start_trigger_sides` | `c_body` | Returns the sides that pressed start |
| `0c0d7a44` | `input_get_trigger_sides` | `c_body` | Returns the sides that pressed a button of a mask |
| `0c0d7a7c` | `menu_option_item_one_player` | `c_body` | Title menu item 0: starts the one player game |
| `0c0d7a9c` | `menu_option_item_versus` | `c_body` | Title menu item 1: starts the versus game |
| `0c0d7bf0` | `menu_option_item_game_settings` | `c_body` | Title menu item 3: game settings |
| `0c0d7cd8` | `menu_option_item_vmu` | `c_body` | Title menu item 4: memory card save and load |
| `0c0d7d1c` | `menu_option_item_omake` | `c_body` | Title menu item 5: extras menu and pages |
| `0c0d7e5e` | `menu_option_start_omake_mode1` | `c_body` | Starts the one player game as extra game mode 1 |
| `0c0d7e74` | `menu_option_start_omake_mode2` | `c_body` | Starts the versus game as extra game mode 2 |
| `0c0d7e88` | `menu_option_item_save_prompt` | `c_body` | Title menu item 6: save prompt |
| `0c0d7f30` | `vmu_autosave_scene_update` | `c_body` | Main update of the automatic save question scene |
| `0c0d7ff0` | `vmu_autosave_scene_step` | `c_body` | Automatic save question: loads the scene and runs the prompt |
| `0c0d9078` | `cam_start_throw_camera` | `c_body` | Starts the throw camera of the throwing fighter |
| `0c0d91d6` | `cam_update_throw_camera` | `c_body` | Ends the throw camera or switches its step |
| `0c0da5b2` | `cam_is_target_pad_kind4` | `c_body` | Tests if the player of the camera target pressed A and nothing else on this frame |
| `0c0da8c0` | `cam_update_orbit_spin` | `c_body` | Turns the camera around the scene and slowly moves it closer |
| `0c0dab5e` | `cam_request_mode_04_step` | `c_body` | Requests camera mode 4 with a start step |
| `0c010000` | `crt0_program_start` | `sdk_sig` | Program entry point: sets up the stack and jumps into the C runtime start-up |
| `0c010028` | `crt0_library_enter` | `c_body` | Registers the module table entry when the library is entered (calls ovMdlEntryTbl) |
| `0c010030` | `crt0_library_exit` | `c_body` | Exit counterpart of crt0_library_enter |
| `0c010038` | `crt0_clear_bss_sections` | `c_body` | Zero-fills the uninitialised data sections listed in the section table |
| `0c010094` | `cache_invalidate_lines` | `c_body` | Invalidates (ocbi) every operand-cache line of a memory range |
| `0c0100b0` | `cache_purge_lines` | `c_body` | Purges (ocbp) every operand-cache line of a memory range |
| `0c010134` | `testmode_entry_2_noop_stub` | `c_body` | Empty handler for test-mode menu entry 2 |
| `0c010138` | `testmode_entry_3_noop_stub` | `c_body` | Empty handler for test-mode menu entry 3 |
| `0c01013c` | `pl_reset_model_parts_noop_hook` | `c_body` | Empty hook called at the end of pl_reset_model_parts |
| `0c01015c` | `pl_wangtang_action_default_noop_hook` | `c_body` | Empty hook called by pl_wangtang_update_action_default |
| `0c0dca60` | `nl_set_user_clip_lists` | `c_body` | Applies a user clip rectangle to every display list in a mask and sets the clip mode flag |
| `0c0dcac0` | `nl_set_user_clip_mode` | `c_body` | Sets the user clip mode bits of the nl control words |
| `0c0dcc80` | `nl_set_light_direction_offset` | `c_body` | Sets the light target to the light vector plus an xyz offset |
| `0c0dccb0` | `nl_set_light_direction_offset_vector` | `c_body` | Vector-argument version of nl_set_light_direction_offset |
| `0c0dcdb0` | `nl_set_color_scale` | `c_body` | Stores the primary colour scale factors used by the nl draw routines |
| `0c0dcdc0` | `nl_set_color_scale_secondary` | `c_body` | Stores the secondary colour scale factors |
| `0c0dcdd0` | `nl_set_blend_factors_inverted` | `c_body` | Packs source and destination blend factors into the nl control word |
| `0c0dce00` | `nl_objput_set_ofst_range` | `c_body` | Stores the offset range and patches the objput tables to the plain or offset draw routine |
| `0c0dce70` | `nl_draw_state_noop_stub` | `c_body` | Empty nl draw-state function |
| `0c0dce80` | `nl_select_vtxcol_draw_mode` | `c_body` | Selects the draw callback for vertex-colour meshes from mode 0, 1 or 2 |
| `0c0dceb0` | `nl_vertex_usage_begin` | `c_body` | Snapshots the write pointers of the five vertex lists |
| `0c0dced0` | `nl_vertex_usage_get` | `c_body` | Returns how far the five vertex lists advanced since nl_vertex_usage_begin |
| `0c0dcf10` | `nl_model_is_visible` | `c_body` | Tests a model bounding sphere against the near plane and screen sides |
| `0c0dcfb0` | `nl_model_is_visible_near_far` | `c_body` | Tests a model bounding sphere against near and far planes and screen sides |
| `0c0dd060` | `nl_model_get_trailer_value` | `c_body` | Walks the mesh list of a model and returns the word after the terminator |
| `0c0dd1b0` | `matrix_load_projected_basis_rows` | `c_body` | Loads projected basis rows of a matrix into the FPU bank |
| `0c0dd310` | `nl_texture_state_reset` | `c_body` | Resets the cached texture state of the nl layer |
| `0c0dd600` | `nl_model_rebind_textures` | `c_body` | Rewrites the texture words of every mesh of a model from the current texture list |
| `0c0dd6c0` | `nl_model_release_textures` | `c_body` | Releases the texture reference of every mesh of a model |
| `0c0dd7d0` | `nl_set_palette_source` | `c_body` | Stores the palette data source used when binding palettised textures |
| `0c0dd980` | `nl_texture_manager_reset` | `c_body` | Resets the nl texture manager tables |
| `0c0dd9e0` | `nl_texture_set_slot_base` | `c_body` | Sets the base index added to texture slot numbers |
| `0c0dd9f0` | `nl_texture_slot_load_data` | `c_body` | Loads texture data into one texture slot |
| `0c0dda50` | `nl_texture_slot_load_list_entry` | `c_body` | Loads one entry of a texture list into its slot |
| `0c0ddb00` | `nl_texture_free_memory_total` | `c_body` | Returns the total free texture memory |
| `0c0ddb20` | `nl_texture_free_memory_max_block` | `c_body` | Returns the largest free texture memory block |
| `0c0ddc30` | `nl_texture_surfaces_compact` | `c_body` | Garbage-collects texture memory and rebuilds the texture words of all slots |
| `0c0ddc70` | `nl_texture_size_code` | `c_body` | Converts a texture dimension to its hardware size code |
| `0c0ddd40` | `nl_texture_surfaces_init` | `c_body` | Initialises the texture surface descriptor table |
| `0c0dde30` | `nl_texture_surfaces_free_all` | `c_body` | Frees every allocated texture surface |
| `0c0ddeb0` | `nl_texture_create_default` | `c_body` | Creates the fallback texture used for missing textures |
| `0c0ddee0` | `nl_mesh_bind_default_texture` | `c_body` | Binds the fallback texture to a mesh |
| `0c0ddf30` | `gfx_reset_dma_channel2` | `c_body` | Stops and resets SH-4 DMA channel 2 (tile accelerator transfers) |
| `0c0ddfa0` | `gfx_apply_strip_preset` | `c_body` | Applies one of the preset strip-head configurations |
| `0c0de120` | `gfx_init_scene_vertex_context` | `c_body` | Fills the default vertex context for scene rendering |
| `0c0de290` | `gfx_create_vertex_buffers` | `c_body` | Creates the Kamui vertex buffers of the display system |
| `0c0de640` | `gfx_set_user_clip_lists` | `c_body` | Sets the user clip rectangle on every display list in a mask |
| `0c0de6d0` | `gfx_update_display_flags` | `c_body` | Updates the display control flags of the gfx layer |
| `0c0de730` | `gfx_get_current_scanline` | `c_body` | Returns the scan line currently being displayed |
| `0c0de820` | `gfx_init_system_config` | `c_body` | Fills the Kamui system configuration structure and applies it |
| `0c0dea20` | `gfx_set_display_pending` | `c_body` | Marks a display change as pending for the next vertical blank |
| `0c0df070` | `gfx_fatal_error_ignore` | `c_body` | Fatal-error callback that ignores the error |
| `0c0df080` | `gfx_select_fatal_error_handler` | `c_body` | Chooses the default or ignoring fatal-error callback |
| `0c0df0b0` | `gfx_set_alpha_ref` | `c_body` | Writes the punch-through alpha reference register |
| `0c0df0d0` | `nl_sys_metrics_get_param_lo` | `c_body` | Returns the low parameter word of the system metrics |
| `0c0df0e0` | `nl_sys_metrics_get_param_hi` | `c_body` | Returns the high parameter word of the system metrics |
| `0c0df0f0` | `gfx_set_timeout_count` | `c_body` | Sets the Kamui wait time-out count |
| `0c0df100` | `gfx_discard_vertex_buffer` | `c_body` | Discards the current vertex buffer |
| `0c0df210` | `math_acos_angle16` | `c_body` | Arc cosine that returns a 16-bit angle |
| `0c0df2b0` | `math_asec_angle16` | `c_body` | Arc secant that returns a 16-bit angle (acos of 1/x) |
| `0c0df2e0` | `math_asin_angle16` | `c_body` | Arc sine that returns a 16-bit angle |
| `0c0dfaf0` | `math_sinh_angle16` | `c_body` | Hyperbolic sine of a 16-bit angle |
| `0c0dfd70` | `math_tanh_angle16` | `c_body` | Hyperbolic tangent of a 16-bit angle |
| `0c0dfe10` | `dbg_text_set_font_texture` | `c_body` | Sets the glyph data used by the debug text printer |
| `0c0dfeb0` | `dbg_text_set_rotated` | `c_body` | Selects rotated or normal debug text output |
| `0c0dfec0` | `dbg_text_set_list_type` | `c_body` | Selects the display list used for debug text |
| `0c0dff60` | `dbg_text_update_texture_word` | `c_body` | Rebuilds the texture word of the debug font |
| `0c0dffb0` | `dbg_text_reset_header` | `c_body` | Resets the polygon header used by debug text |
| `0c0e0150` | `dbg_text_delay_loop` | `c_body` | Busy-wait loop used by the debug text code |
| `0c0e0210` | `printf_decimal_digits` | `c_body` | Writes the decimal digits of an integer to a buffer |
| `0c0e02c0` | `dbg_vsprintf` | `c_body` | Small formatted-print routine behind the debug text functions |
| `0c0e0580` | `dbg_text_enable_wrap` | `c_body` | Turns debug text line wrapping on |
| `0c0e0590` | `dbg_text_disable_wrap` | `c_body` | Turns debug text line wrapping off |
| `0c0e0790` | `gfx_clear_fog_table` | `c_body` | Clears the hardware fog table |
| `0c0e0820` | `gfx_set_fog_density_float` | `c_body` | Encodes a float fog density and writes the fog density register |
| `0c0e0880` | `nl_matrix_add` | `c_body` | Adds a matrix to the current matrix |
| `0c0e08f0` | `nl_calc_point_w` | `c_body` | Transforms a point by the current matrix and returns its w component |
| `0c0e09f0` | `nl_matrix_copy` | `c_body` | Copies a 4x4 matrix |
| `0c0e0a40` | `nl_matrix_copy_and_invert` | `c_body` | Copies a matrix and inverts the copy |
| `0c0e0a80` | `nl_matrix_invert_orthonormal` | `c_body` | Inverts an orthonormal matrix by transposing its rotation |
| `0c0e0f00` | `nl_matrix_load_3x3` | `c_body` | Loads a packed 3x3 matrix as the current matrix |
| `0c0e0f50` | `nl_matrix_load_padded_3x3` | `c_body` | Loads a 3x3 matrix with padded rows as the current matrix |
| `0c0e0fa0` | `nl_matrix_load_affine_4x3` | `c_body` | Loads a 4x3 affine matrix as the current matrix |
| `0c0e1460` | `nl_matrix_mirror_about_plane` | `c_body` | Multiplies the current matrix by a reflection about a plane |
| `0c0e16c0` | `nl_matrix_multiply_by_previous_entry` | `c_body` | Multiplies the current matrix by the entry below it on the stack |
| `0c0e16e0` | `nl_matrix_push_aux_stack_compose` | `c_body` | Pushes the auxiliary matrix composed with the current one |
| `0c0e1700` | `nl_matrix_project_onto_plane` | `c_body` | Multiplies the current matrix by an orthogonal projection onto a plane |
| `0c0e17d0` | `nl_matrix_project_plane_along_ray` | `c_body` | Multiplies the current matrix by a projection onto a plane along a ray |
| `0c0e1900` | `nl_matrix_stack_drop` | `c_body` | Drops entries from the matrix stack without loading them |
| `0c0e1a40` | `nl_matrix_push_identity` | `c_body` | Pushes the current matrix and loads the identity |
| `0c0e1a70` | `nl_matrix_invert_rigid` | `c_body` | Inverts a rotation plus translation matrix |
| `0c0e1cd0` | `nl_matrix_rotate_yz_by_angle` | `c_body` | Rotates the current matrix in the yz plane by an angle |
| `0c0e1d00` | `nl_matrix_rotate_yz_by_sincos` | `c_body` | Rotates the current matrix in the yz plane by a sine and cosine |
| `0c0e1d90` | `nl_matrix_rotate_xz_by_angle` | `c_body` | Rotates the current matrix in the xz plane by an angle |
| `0c0e1dc0` | `nl_matrix_rotate_xz_by_sincos` | `c_body` | Rotates the current matrix in the xz plane by a sine and cosine |
| `0c0e1e20` | `nl_matrix_rotate_xy_by_sincos` | `c_body` | Rotates the current matrix in the xy plane by a sine and cosine |
| `0c0e1e50` | `nl_matrix_rotate_xy_by_angle` | `c_body` | Rotates the current matrix in the xy plane by an angle |
| `0c0e2090` | `nl_matrix_subtract` | `c_body` | Subtracts a matrix from the current matrix |
| `0c0e2120` | `nl_matrix_translate_negated_vector` | `c_body` | Translates the current matrix by the negated vector |
| `0c0e2190` | `nl_matrix_unit_3x3` | `c_body` | Sets the 3x3 rotation part of the matrix to identity |
| `0c0e2220` | `math_vec3_dot` | `c_body` | Dot product of two vectors |
| `0c0e2240` | `math_vec3_distance` | `c_body` | Distance between two points |
| `0c0e2260` | `math_vec3_cross` | `c_body` | Cross product of two vectors |
| `0c0e22e0` | `math_vec3_resize` | `c_body` | Rescales a vector to a given length |
| `0c0e2320` | `math_vec3_scale` | `c_body` | Multiplies a vector by a scalar |
| `0c0e2340` | `math_vec3_length_fpu` | `c_body` | Length of a vector |
| `0c0e2360` | `math_vec3_length_sq` | `c_body` | Squared length of a vector |
| `0c0e2370` | `math_vec3_subtract_in_place` | `c_body` | Subtracts one vector from another in place |
| `0c0e2390` | `math_vec3_subtract` | `c_body` | Subtracts two vectors into a third |
| `0c0e23b0` | `math_vec3_triangle_normal` | `c_body` | Unit normal of a triangle |
| `0c0e2450` | `math_vec3_triangle_normal_reverse` | `c_body` | Unit normal of a triangle with the opposite winding |
| `0c0e2540` | `math_vec3_normalize_to` | `c_body` | Writes the normalised copy of a vector |
| `0c0e2570` | `math_vec3_normalize_in_place` | `c_body` | Normalises a vector in place |
| `0c0e2590` | `nl_frustum_rh` | `c_body` | Builds a right-handed frustum projection |
| `0c0e2650` | `nl_frustum_lh` | `c_body` | Builds a left-handed frustum projection |
| `0c0e2700` | `nl_projection_update_proj_screen_matrix` | `c_body` | Rebuilds the projection times screen matrix |
| `0c0e2720` | `nl_projection_update_view_proj_screen_matrix` | `c_body` | Rebuilds the view times projection times screen matrix |
| `0c0e2750` | `nl_projection_update_view_screen_matrix` | `c_body` | Rebuilds the view times screen matrix |
| `0c0e2e90` | `nl_perspective_x_lh` | `ps2_exact` | Builds a left-handed perspective projection from the horizontal field of view |
| `0c0e32b0` | `nl_project_point_to_screen` | `c_body` | Projects a point to screen coordinates |
| `0c0e3330` | `nl_load_projection_for_screen` | `c_body` | Loads the projection matrix used for screen output |
| `0c0e3350` | `nl_project_current_point` | `c_body` | Projects the point held in the FPU registers |
| `0c0e3390` | `nl_compose_projection_viewport` | `c_body` | Composes projection and viewport matrices |
| `0c0e3470` | `nl_push_composed_matrices` | `c_body` | Pushes the composed view and projection matrices |
| `0c0e34a0` | `nl_set_cull_radius_scale` | `c_body` | Sets the bounding-radius scale used by visibility tests |
| `0c0e34d0` | `matrix_load_projected_basis_rows_nl` | `c_body` | Second copy of matrix_load_projected_basis_rows, used by the nl projection code |
| `0c0e3510` | `nl_projection_commit_matrix` | `c_body` | Commits the current matrix as the projection matrix |
| `0c0e393a` | `nl_sprite_rebind_textures` | `c_body` | Rewrites the texture words of a sprite list |
| `0c0e3c38` | `nl_get_virtual_screen` | `c_body` | Returns the virtual screen origin and scale |
| `0c0e4358` | `nl_sprite_rotate_corners` | `c_body` | Rotates the four corners of a sprite about its centre |
| `0c0e4454` | `nl_sprite_pack_argb` | `c_body` | Packs float colour components into an ARGB word |
| `0c0e4688` | `nl_sprite_record_free` | `c_body` | Frees a sprite record |
| `0c0e4730` | `sys_int_set_eor_handler` | `c_body` | Registers the end-of-render interrupt handler |
| `0c0e4750` | `sys_int_set_vblank_handler` | `c_body` | Registers the vertical-blank interrupt handler |
| `0c0e47c0` | `sys_int_set_hblank_handler` | `c_body` | Registers the horizontal-blank interrupt handler |
| `0c0e4810` | `sys_int_set_error_handler` | `c_body` | Registers the graphics error interrupt handler |
| `0c0e4860` | `sys_int_set_vbr_handler` | `c_body` | Registers the VBR exception handler |
| `0c0e4880` | `sys_int_set_tex_overflow_handler` | `c_body` | Registers the texture-memory overflow callback |
| `0c0e48a0` | `sys_int_set_handler_invalid` | `c_body` | Set handler for interrupt classes that cannot be registered |
| `0c0e4950` | `sys_int_get_saved_handler` | `c_body` | Returns the stored handler of an interrupt class |
| `0c0e4960` | `sys_int_get_vbr_handler` | `c_body` | Returns the VBR exception handler |
| `0c0e4980` | `sys_int_get_handler_invalid` | `c_body` | Get handler for interrupt classes that cannot be registered |
| `0c0e4990` | `sys_get_interrupt_handler` | `c_body` | Returns the handler of an interrupt class through the class table |
| `0c0e49c0` | `sys_set_interrupt_priority` | `c_body` | Sets the priority level of an interrupt class |
| `0c0e4a80` | `sys_set_wait_vsync_callback_locked` | `c_body` | Sets the wait-vsync callback with interrupts disabled |
| `0c0e50ec` | `syCblCheckBroadcast` | `sdk_sig` | Returns the broadcast standard (NTSC, PAL, PAL-M, PAL-N) |
| `0c0e56a0` | `snd_bank_load_begin` | `c_body` | Starts loading a sound bank to sound memory |
| `0c0e572c` | `snd_bank_load_step` | `c_body` | Advances a sound bank load and reports its state |
| `0c0e5a94` | `snd_port_set_param` | `c_body` | Sets a parameter of a sound port |
| `0c0e5b20` | `snd_midi_set_channel_param` | `c_body` | Sets a parameter of one MIDI channel |
| `0c0e5c28` | `snd_midi_set_port_param` | `c_body` | Sets a parameter of a MIDI port |
| `0c0e5cc6` | `snd_set_master_volume` | `c_body` | Sets the sound driver master volume |
| `0c0e5d82` | `snd_get_driver_version` | `c_body` | Reads the sound driver version |
| `0c0e60ce` | `snd_stream_get_header` | `c_body` | Returns the header of a PCM stream port |
| `0c0e6102` | `snd_stream_upload_header` | `c_body` | Copies a PCM stream header to the driver |
| `0c0e6212` | `snd_stream_get_buffer` | `c_body` | Returns the sound-memory buffer of a stream channel |
| `0c0e6278` | `snd_stream_get_freq` | `c_body` | Returns the sampling frequency of a stream |
| `0c0e62c4` | `snd_stream_get_bits` | `c_body` | Returns the bits per sample of a stream |
| `0c0e6310` | `snd_stream_get_play_pos` | `c_body` | Returns the play position of a stream |
| `0c0e6364` | `snd_stream_alloc` | `c_body` | Allocates a PCM stream port |
| `0c0e6478` | `snd_stream_free` | `c_body` | Frees a PCM stream port |
| `0c0e64c4` | `snd_stream_start` | `c_body` | Starts a PCM stream |
| `0c0e6518` | `snd_stream_stop` | `c_body` | Stops a PCM stream |
| `0c0e65f8` | `snd_stream_noop_stub_a` | `c_body` | First empty stream function (one short argument) |
| `0c0e660c` | `snd_stream_noop_stub_b` | `c_body` | Second empty stream function (one short argument) |
| `0c0e6620` | `snd_stream_header_init` | `c_body` | Initialises a PCM stream header |
| `0c0e6668` | `snd_stream_header_set_pitch` | `c_body` | Sets the pitch in a stream header |
| `0c0e669e` | `snd_stream_header_set_channels` | `c_body` | Sets the channel count in a stream header |
| `0c0e66f4` | `snd_stream_header_set_volume` | `c_body` | Sets the volume in a stream header |
| `0c0e6726` | `snd_stream_header_set_pan` | `c_body` | Sets the pan in a stream header |
| `0c0e6758` | `snd_stream_header_set_format` | `c_body` | Sets the sample format in a stream header |
| `0c0e67a2` | `snd_stream_header_set_fx` | `c_body` | Sets the effect send in a stream header |
| `0c0e67f4` | `snd_stream_header_set_direct_level` | `c_body` | Sets the direct output level of all four channels in a stream header |
| `0c0e6834` | `snd_stream_header_get_param` | `c_body` | Reads one parameter from a stream header |
| `0c0e69a8` | `snd_stream_cmd_volume` | `c_body` | Sends the stream volume command |
| `0c0e6a20` | `snd_stream_cmd_master_param` | `c_body` | Sends the stream master parameter command (0xca1) |
| `0c0e6a84` | `snd_stream_cmd_pan` | `c_body` | Sends the stream pan command |
| `0c0e6afc` | `snd_stream_cmd_pitch_coarse` | `c_body` | Sends the coarse stream pitch command |
| `0c0e6b60` | `snd_stream_cmd_pitch_fine` | `c_body` | Sends the fine stream pitch command |
| `0c0e6bc4` | `snd_stream_cmd_fx` | `c_body` | Sends the stream effect command |
| `0c0e6c78` | `snd_stream_cmd_filter` | `c_body` | Sends the stream filter command |
| `0c0e7038` | `_quick_mvn_return` | `sdk_sig` | Shared return tail of _quick_mvn |
| `0c0e70d6` | `_slow_mvn_return` | `sdk_sig` | Shared return tail of _slow_mvn |
| `0c0e94c0` | `nl_objasm_draw_obj_spd` | `c_body` | Assembly object draw routine for the fast vertex-colour path |
| `0c0eacf0` | `nl_model_bind_step_noop_hook` | `c_body` | Empty hook called by nl_model_bind_step |
| `0c0ead00` | `nl_palette_allocator_init` | `c_body` | Initialises the palette block allocator |
| `0c0eadd0` | `nl_palette_upload` | `c_body` | Uploads palette entries to palette memory |
| `0c0eae20` | `nl_palette_find_free_blocks` | `c_body` | Finds a run of free palette blocks |
| `0c0eaef0` | `nl_palette_mark_blocks_used` | `c_body` | Marks palette blocks as used |
| `0c0eafb0` | `nl_palette_set_release_disabled` | `c_body` | Enables or disables palette release |
| `0c0eafe0` | `nl_material_set_mode_bits16` | `c_body` | Sets bits 16-17 of the material mode word |
| `0c0eb000` | `nl_material_set_mode_bits6` | `c_body` | Sets the bit field from bit 6 of the material mode word |
| `0c0eb020` | `nl_material_set_attr_bit22` | `c_body` | Sets bit 22 of the material attribute word |
| `0c0eb040` | `nl_material_set_attr_bit21` | `c_body` | Sets bit 21 of the material attribute word |
| `0c0eb060` | `nl_material_set_attr_bits8` | `c_body` | Sets the bit field from bit 8 of the material attribute word |
| `0c0eb080` | `nl_material_set_mode_bit31` | `c_body` | Sets bit 31 of the material mode word |
| `0c0eb0c0` | `nl_palette_store_entries` | `c_body` | Stores palette entries in the shadow palette |
| `0c0eb238` | `syG2SysInit` | `sdk_sig` | Initialises the G2 bus system registers |
| `0c0eb5a4` | `syCblCheckCable` | `sdk_sig` | Reads the video cable type |
| `0c0eb5b6` | `syCblCheckCableType` | `sdk_sig` | Returns the video cable type code |
| `0c0eb5c8` | `gdGdcReqCmd` | `sdk_sig` | BIOS call: queues a GD-ROM command |
| `0c0eb5dc` | `gdGdcGetCmdStat` | `sdk_sig` | BIOS call: returns the state of a GD-ROM command |
| `0c0eb5f0` | `gdGdcExecServer` | `sdk_sig` | BIOS call: runs the GD-ROM server |
| `0c0eb604` | `gdGdcInitSystem` | `sdk_sig` | BIOS call: initialises the GD-ROM system |
| `0c0eb618` | `gdGdcGetDrvStat` | `sdk_sig` | BIOS call: returns the GD-ROM drive state |
| `0c0eb62c` | `gdGdcG1DmaEnd` | `sdk_sig` | BIOS call: signals the end of a G1 DMA |
| `0c0eb640` | `gdGdcReqDmaTrans` | `sdk_sig` | BIOS call: requests a GD-ROM DMA transfer |
| `0c0eb654` | `gdGdcCheckDmaTrans` | `sdk_sig` | BIOS call: checks a GD-ROM DMA transfer |
| `0c0eb668` | `gdGdcReadAbort` | `sdk_sig` | BIOS call: aborts a GD-ROM read |
| `0c0eb67c` | `gdGdcReset` | `sdk_sig` | BIOS call: resets the GD-ROM drive |
| `0c0eb6cc` | `sysinfo_bios_init` | `c_body` | BIOS call through 8c0000b0: initialises the system information |
| `0c0eb6f4` | `sysinfo_bios_get_id` | `c_body` | BIOS call through 8c0000b0: returns the system id |
| `0c0eb708` | `libc_slow_strcpy` | `sdk_sig` | Byte-by-byte string copy |
| `0c0ec0f2` | `printf_terminate_string` | `c_body` | Writes the terminating zero for sprintf output |
| `0c0ec102` | `printf_stream_error` | `c_body` | Reports a stream error from the formatted print code |
| `0c0ec3c0` | `displayStrip_vtxcol` | `sdk_sig` | Draws a triangle strip with vertex colours |
| `0c0ec4e0` | `displayTriangle_vtxcol` | `sdk_sig` | Draws triangles with vertex colours |
| `0c0ed750` | `syG2AicaFifoWaitEmpty` | `sdk_sig` | Waits until the G2 AICA write FIFO is empty |
| `0c0ed78c` | `syG2DmaEndIntrruptHandler` | `sdk_sig` | G2 DMA end interrupt handler |
| `0c0ed7e4` | `syG2DmaReset` | `sdk_sig` | Resets the G2 DMA channels |
| `0c0ed8b0` | `syG2DmaResumeAll` | `sdk_sig` | Resumes every suspended G2 DMA channel |
| `0c0ed8f4` | `syG2DmaSetProtect` | `sdk_sig` | Sets the G2 DMA memory protection range |
| `0c0ed92c` | `syG2DmaSuspendAll` | `sdk_sig` | Suspends every G2 DMA channel |
| `0c0ed970` | `syG2FifoWaitEmpty` | `sdk_sig` | Waits until the G2 write FIFO is empty |
| `0c0ed9ac` | `syBtFlGetInfo` | `sdk_sig` | BIOS call: returns flash memory partition information |
| `0c0ed9c0` | `syBtFlRead` | `sdk_sig` | BIOS call: reads flash memory |
| `0c0ed9d4` | `syBtFlWrite` | `sdk_sig` | BIOS call: writes flash memory |
| `0c0ed9e8` | `syBtFlDeleteSct` | `sdk_sig` | BIOS call: erases a flash memory sector |
| `0c0eda00` | `_quick_strcpy` | `sdk_sig` | Word-at-a-time string copy |
| `0c0eda64` | `_xtostr` | `sdk_sig` | Converts a double to text for the e, f and g print formats |
| `0c0ee15e` | `_xtostr_round_digits` | `c_body` | Rounds the digit string made by _xtostr |
| `0c0ee1fc` | `syG2AicaFifoIsEmpty` | `sdk_sig` | Tests whether the G2 AICA write FIFO is empty |
| `0c0ee210` | `syG2DmaResume` | `sdk_sig` | Resumes one G2 DMA channel |
| `0c0ee248` | `syG2DmaSuspend` | `sdk_sig` | Suspends one G2 DMA channel |
| `0c0ee288` | `syG2FifoIsEmpty` | `sdk_sig` | Tests whether the G2 write FIFO is empty |
| `0c0ee3cc` | `_xti` | `sdk_sig` | Raises an extended-precision number to an integer power |
| `0c0ee6dc` | `strcmp` | `sdk_sig` | Compares two strings |
| `0c0ee6f0` | `syG2DmaIsBusy` | `sdk_sig` | Tests whether a G2 DMA channel is busy |
| `0c0ee838` | `_log10` | `sdk_sig` | Base-10 logarithm used by the print code |
| `0c0ee882` | `_log10_split_exponent` | `c_body` | Splits a double into mantissa and exponent for _log10 |
| `0c0eea00` | `_log10_split_whole` | `c_body` | Splits a double into whole and fractional parts for _log10 |
| `0c0eec98` | `_unpack` | `sdk_sig` | Unpacks a double into sign, exponent and mantissa |
| `0c0eedf0` | `longjmp` | `sdk_sig` | Restores a context saved by setjmp |
| `0c0eee64` | `setjmp` | `sdk_sig` | Saves the register context |
| `0c0eeecc` | `_slow_strcmp1` | `sdk_sig` | Byte-by-byte string compare |
| `0c0eef74` | `libc_divws` | `sdk_sig` | Signed 16-bit division helper |
| `0c0eefc4` | `_div64` | `sdk_sig` | 64-bit division helper |
| `0c0ef158` | `_duchek` | `sdk_sig` | Checks a double for the NaN and infinity encodings |
| `0c0ef980` | `nl_model_compute_env_map_uvs` | `c_body` | Computes environment-map texture coordinates for a model |
| `0c0efba0` | `kmStartVertexStrip` | `sdk_sig` | Starts a vertex strip on a display list |
| `0c0efc04` | `kmSetVertex` | `sdk_sig` | Writes one vertex to a display list |
| `0c0efc6a` | `kmSetUserClipping` | `sdk_sig` | Writes a user clipping rectangle to a display list |
| `0c0efdee` | `ovGetLibTbl` | `sdk_sig` | Returns the overlay library table |
| `0c0efe10` | `ovSearchLib` | `sdk_sig` | Finds an overlay library entry |
| `0c0efe92` | `ovSearchLibByUuid` | `sdk_sig` | Finds an overlay library entry by UUID |
| `0c0f0000` | `ovLibEntryTbl` | `sdk_sig` | Adds a library table to the overlay manager |
| `0c0f0072` | `ovLibDeleteTbl` | `sdk_sig` | Removes a library table from the overlay manager |
| `0c0f0590` | `gdfs_vblank_handler` | `c_body` | Vertical-blank handler that runs the GD file system server |
| `0c0f059e` | `gdfs_fix_root_parent` | `c_body` | Rewrites the parent entry of the root directory record |
| `0c0f05c8` | `gdfs_mount` | `c_body` | Reads the volume descriptor and the root directory |
| `0c0f09f6` | `gdFsReinitG` | `sdk_sig` | Reinitialises the GD file system after a disc change |
| `0c0f0ae0` | `gdFsFinishG` | `sdk_sig` | Shuts the GD file system down |
| `0c0f0b42` | `gdFsLoadDirG` | `sdk_sig` | Loads a directory into a directory buffer |
| `0c0f0c4e` | `gdFsLoadDirFastG` | `sdk_sig` | Fast variant of gdFsLoadDirG |
| `0c0f0c52` | `gdFsSetDirG` | `sdk_sig` | Makes a loaded directory the current directory |
| `0c0f0cba` | `gdFsGetDirInfoG` | `sdk_sig` | Returns information about a directory entry |
| `0c0f0d04` | `gdFsCreateHnG` | `sdk_sig` | Creates a file handle |
| `0c0f1766` | `gdFsTell` | `sdk_sig` | Returns the current sector position of a file |
| `0c0f184c` | `gdfs_req_rd_cpu` | `c_body` | Issues a CPU-transfer read request |
| `0c0f1a0e` | `gdFsReqGdRd` | `sdk_sig` | Requests a read from disc to the drive buffer |
| `0c0f1aec` | `gdFsTrans32` | `sdk_sig` | Transfers 32-byte units from the drive buffer |
| `0c0f1bb2` | `gdFsMovePickup` | `sdk_sig` | Moves the pickup to the position of a file |
| `0c0f1c44` | `gdFsGetStat` | `sdk_sig` | Returns the state of a file handle |
| `0c0f1c72` | `gdFsStopRd` | `sdk_sig` | Stops a read in progress |
| `0c0f1e74` | `gdFsReadW` | `sdk_sig` | Reads sectors and waits for completion |
| `0c0f1fa4` | `gdFsOpenRange` | `sdk_sig` | Opens a sector range as a file |
| `0c0f1fd2` | `gdFsGetSysHn` | `sdk_sig` | Returns the system file handle |
| `0c0f1fe8` | `gdFsExecServer` | `sdk_sig` | Runs the GD file system server |
| `0c0f1ffe` | `gdFsEntryErrFuncAll` | `sdk_sig` | Registers the global error callback |
| `0c0f202c` | `gdFsGetDrvStat` | `sdk_sig` | Returns the drive state |
| `0c0f2044` | `gdFsReqDrvStat` | `sdk_sig` | Requests a drive state update |
| `0c0f21ec` | `pdInitPeripheralEx` | `sdk_sig` | Initialises the peripheral library with explicit work buffers |
| `0c0f2292` | `pd_peripheral_reset_state` | `c_body` | Clears the state of one peripheral |
| `0c0f22d0` | `pd_peripheral_decode_buttons` | `c_body` | Decodes button data and works out press and release edges |
| `0c0f2464` | `pd_peripheral_pack_capabilities` | `c_body` | Packs the capability bits of a peripheral |
| `0c0f2486` | `pd_peripheral_read_controller_info` | `c_body` | Reads the device information of a controller |
| `0c0f24d6` | `pd_peripheral_device_type_status` | `c_body` | Maps a device type to a peripheral state |
| `0c0f250a` | `pdExecPeripheralServer` | `sdk_sig` | Runs the peripheral server |
| `0c0f2664` | `pdExitPeripheral` | `sdk_sig` | Shuts the peripheral library down |
| `0c0f26b6` | `pdGetPeripheralInfo` | `sdk_sig` | Returns the device information of a port |
| `0c0f26de` | `pdGetOptimize` | `sdk_sig` | Returns the peripheral optimisation mode |
| `0c0f26f6` | `pdGunEnter` | `sdk_sig` | Enters light-gun mode on a port |
| `0c0f271a` | `pdGunLeave` | `sdk_sig` | Leaves light-gun mode |
| `0c0f2758` | `pdGunGetFlashColor` | `sdk_sig` | Returns the light-gun flash colour |
| `0c0f2766` | `pdGunGetLatchedPort` | `sdk_sig` | Returns the port whose light-gun position was latched |
| `0c0f27c4` | `pdGunSetTrigger` | `sdk_sig` | Sets the buttons that act as light-gun trigger |
| `0c0f2808` | `syMallocInit` | `sdk_sig` | Initialises the system heap |
| `0c0f283e` | `syMallocFinish` | `sdk_sig` | Shuts the system heap down |
| `0c0f2842` | `syMallocStat` | `sdk_sig` | Returns free and largest-block sizes of the heap |
| `0c0f28b6` | `syMalloc_default_malloc` | `sdk_sig` | Default heap allocation routine |
| `0c0f2968` | `syMalloc_default_free` | `sdk_sig` | Default heap free routine |
| `0c0f2b1c` | `syMalloc_default_calloc` | `sdk_sig` | Default cleared allocation routine |
| `0c0f2cc8` | `hwInit_noop_stub` | `c_body` | Empty function next to the hardware initialisation code |
| `0c0f2ccc` | `pdLcdGetDirection` | `sdk_sig` | Returns the mounting direction of a VMU LCD |
| `0c0f2d38` | `pdVmsLcdWrite` | `sdk_sig` | Writes a bitmap to a VMU LCD |
| `0c0f2d9e` | `pdVmsLcdWrite1` | `sdk_sig` | Writes a one-bit bitmap to a VMU LCD |
| `0c0f2e98` | `bu_vblank_exec_server` | `c_body` | Vertical-blank callback that runs buExecServer |
| `0c0f2e9c` | `buInit` | `sdk_sig` | Initialises the backup library |
| `0c0f2f24` | `buDisableServer` | `sdk_sig` | Disables the backup server |
| `0c0f2f60` | `buExitForce` | `sdk_sig` | Shuts the backup library down without waiting |
| `0c0f2f7e` | `buExit` | `sdk_sig` | Shuts the backup library down |
| `0c0f2fec` | `buExecServer` | `sdk_sig` | Runs the backup server |
| `0c0f3ad4` | `buMakeBackupFileImage` | `sdk_sig` | Builds a backup file image from header, icons and data |
| `0c0f3d20` | `buAnalyzeBackupFileImage` | `sdk_sig` | Splits a backup file image into its parts |
| `0c0f40bc` | `syCfgIIDCheckSum` | `sdk_sig` | Computes the checksum of the individual id block |
| `0c0f410c` | `syBtCheckDisc` | `sdk_sig` | Checks whether the boot disc is still in the drive |
| `0c0f414e` | `pdVibSetStopTime` | `sdk_sig` | Sets the automatic stop time of a vibration unit |
| `0c0f4202` | `pdVibStart` | `sdk_sig` | Starts a vibration |
| `0c0f42ec` | `pdVibGetInfo` | `sdk_sig` | Returns the vibration unit information |
| `0c0f4328` | `pdVibSetUnitInfo` | `sdk_sig` | Sets the vibration unit information |
| `0c0f43f4` | `pdVibGetUnitInfoCallback` | `sdk_sig` | Callback that stores received vibration unit information |
| `0c0f4430` | `pdVibEnumUnitCallback` | `sdk_sig` | Callback that enumerates vibration units |
| `0c0f449e` | `pdVibEnumerateUnit` | `sdk_sig` | Starts the enumeration of vibration units |
| `0c0f44fc` | `pdVibGetDirection` | `sdk_sig` | Returns the mounting direction of a vibration unit |
| `0c0f4938` | `adxt_start_sj` | `sdk_sig` | Starts a voice from a stream joint |
| `0c0f4968` | `adxt_start_stm` | `sdk_sig` | Starts a voice from a file stream |
| `0c0f4e2c` | `ADXT_GetNumSctIbuf` | `sdk_sig` | Returns the sectors held in the input buffer |
| `0c0f4e5c` | `ADXT_IsIbufSafety` | `sdk_sig` | Tests whether the input buffer holds enough data |
| `0c0f4f3e` | `ADXT_SetFx` | `sdk_sig` | Sets the effect send of a voice |
| `0c0f4f4a` | `ADXT_GetFx` | `sdk_sig` | Returns the effect send of a voice |
| `0c0f4f56` | `ADXT_SetFilter` | `sdk_sig` | Sets the filter of a voice |
| `0c0f4f62` | `ADXT_GetFilter` | `sdk_sig` | Returns the filter of a voice |
| `0c0f4fe0` | `adxf_wait_1ms` | `sdk_sig` | Waits about one millisecond |
| `0c0f50dc` | `ADXF_LoadPartition` | `sdk_sig` | Loads the table of an AFS partition |
| `0c0f5238` | `ADXF_AddPartition` | `sdk_sig` | Adds an AFS partition |
| `0c0f53ae` | `adxf_AllocAdxFs` | `sdk_sig` | Finds a free ADXF handle |
| `0c0f5428` | `adxf_SetFileInfo` | `sdk_sig` | Fills an ADXF handle with file information |
| `0c0f553a` | `adxf_CloseSjStm` | `sdk_sig` | Closes the stream joint and stream of an ADXF handle |
| `0c0f5898` | `ADXF_GetFileRange` | `sdk_sig` | Returns the disc range of a file in a partition |
| `0c0f5960` | `kmiSetOpaqueDummy` | `sdk_sig` | Submits a dummy opaque polygon |
| `0c0f6128` | `kmi_set_texture_render_format` | `c_body` | Selects the pixel format for render-to-texture |
| `0c0f619a` | `kmiInitRenderer` | `sdk_sig` | Initialises the renderer state |
| `0c0f61c0` | `kmRender` | `sdk_sig` | Starts rendering of the registered scene |
| `0c0f6e4c` | `kmRenderTexture` | `sdk_sig` | Renders the scene to a texture |
| `0c0f7698` | `kmRenderTextureDirect` | `sdk_sig` | Renders the scene to a texture without a vertex buffer |
| `0c0f7a60` | `kmResetPointer` | `sdk_sig` | Resets the display list write pointers |
| `0c0f7b60` | `kmCreateFrameBufferSurface` | `sdk_sig` | Creates the frame buffer surfaces |
| `0c0f7e80` | `kmiConvertUVnum` | `sdk_sig` | Converts a texture size to its UV size code |
| `0c0f8180` | `kmProcessVertexRenderState` | `sdk_sig` | Builds the global parameter words of a strip head |
| `0c0f8920` | `kmSetVertexRenderState` | `sdk_sig` | Sets the current vertex render state |
| `0c0f8eb0` | `kmSetCheapShadowMode` | `sdk_sig` | Sets the cheap shadow mode |
| `0c0f93a0` | `kmChangeContextPaletteBank` | `sdk_sig` | Changes the palette bank of a vertex context |
| `0c0f9460` | `kmiGetDstVertexBuffer` | `sdk_sig` | Returns the destination vertex buffer |
| `0c0f94a0` | `kmCreateVertexBuffer` | `sdk_sig` | Creates vertex buffers |
| `0c0f9872` | `kmiFlipVertexBuffer` | `sdk_sig` | Flips the double vertex buffer |
| `0c0f9936` | `kmFlushVertexBuffer` | `sdk_sig` | Sends the vertex buffer to the tile accelerator |
| `0c0f99e0` | `kmQueryFinishFlushVertexBuffer` | `sdk_sig` | Tests whether the vertex buffer flush has finished |
| `0c0f9a20` | `kmCreateTABuffer` | `sdk_sig` | Creates the tile accelerator buffers |
| `0c0f9bb2` | `kmDiscardVertexBuffer` | `sdk_sig` | Discards vertex buffers |
| `0c0f9c20` | `kmChangeLatencyModel` | `sdk_sig` | Changes the render latency model |
| `0c0f9c92` | `kmGetCurrentVertexOffset` | `sdk_sig` | Returns the write offset in the vertex buffer |
| `0c0f9cc8` | `kmChangeVertexPCW` | `sdk_sig` | Changes the parameter control word of a strip |
| `0c0f9d00` | `kmSetSystemConfiguration` | `sdk_sig` | Applies the Kamui system configuration |
| `0c0fa42e` | `kmiChkActiveListType` | `sdk_sig` | Tests whether a display list type is active |
| `0c0fa540` | `kmiGetPackOBPParam` | `sdk_sig` | Packs the object pointer buffer parameters |
| `0c0fa6c0` | `kmiCopyDummyGlobalData` | `sdk_sig` | Copies the dummy global parameters |
| `0c0fa8c0` | `kmiGetNativeRegOBPSize` | `sdk_sig` | Converts an object pointer block size to its register value |
| `0c0fa966` | `kmiGetVertexBasePointer` | `sdk_sig` | Returns the base pointer of the vertex buffer |
| `0c0fac00` | `kmiAllocSysConfig` | `sdk_sig` | Allocates the system configuration structure |
| `0c0fad80` | `kmiAddSysConfigFlag` | `sdk_sig` | Adds system configuration flags |
| `0c0fae00` | `kmiSetSysConfigFlag` | `sdk_sig` | Sets the system configuration flags |
| `0c0fae08` | `kmiGetSysConfigFlag` | `sdk_sig` | Returns the system configuration flags |
| `0c0fae0e` | `kmiDiscardRenderPipeline` | `sdk_sig` | Discards the pending render pipeline |
| `0c0faee0` | `kmiInitCallback` | `sdk_sig` | Initialises the callback table |
| `0c0faf30` | `kmi_set_default_callback` | `c_body` | Installs the default callback for one event |
| `0c0fb042` | `kmiRegisterCallback` | `sdk_sig` | Registers a callback for one event |
| `0c0fb0be` | `kmSetEORCallback` | `sdk_sig` | Sets the end-of-render callback |
| `0c0fb0da` | `kmSetVSyncCallback` | `sdk_sig` | Sets the vertical-sync callback |
| `0c0fb0fc` | `kmSetHSyncCallback` | `sdk_sig` | Sets the horizontal-sync callback |
| `0c0fb160` | `kmSetHSyncLine` | `sdk_sig` | Sets the scan line of the horizontal-sync interrupt |
| `0c0fb236` | `kmGetCurrentScanline` | `sdk_sig` | Returns the current scan line |
| `0c0fb3fe` | `kmfSetFatalErrorCallback` | `sdk_sig` | Sets the fatal-error callback |
| `0c0fb4e0` | `kmi_display_registers_commit` | `c_body` | Writes the shadow display registers to the hardware |
| `0c0fb53c` | `kmiWaitVlank` | `sdk_sig` | Waits for the vertical blank |
| `0c0fb54c` | `kmInitDevice` | `sdk_sig` | Initialises the graphics device |
| `0c0fb7b6` | `kmBlankScreen` | `sdk_sig` | Blanks or shows the screen |
| `0c0fb820` | `kmChangeDisplayFilterMode` | `sdk_sig` | Changes the display filter mode |
| `0c0fba00` | `kmStopDisplayFrameBuffer` | `sdk_sig` | Stops frame buffer display |
| `0c0fba80` | `kmAdjustDisplayCenter` | `sdk_sig` | Adjusts the display centre |
| `0c0fbfa2` | `kmSetPixelClipping` | `sdk_sig` | Sets the pixel clipping rectangle |
| `0c0fc04c` | `kmSetUserClipLevelAdjust` | `sdk_sig` | Sets the user clip level adjustment |
| `0c0fc212` | `kmResetRenderer` | `sdk_sig` | Resets the renderer |
| `0c0fc280` | `kmUseAnotherModifier` | `sdk_sig` | Selects the second modifier volume parameter set |
| `0c0fc2a6` | `kmSetWaitVsyncCount` | `sdk_sig` | Sets the number of vertical syncs per flip |
| `0c0fc2b0` | `kmGetGunTriggerPos` | `sdk_sig` | Returns the latched light-gun position |
| `0c0fc300` | `kmQueryFinishLastTextureDMA` | `sdk_sig` | Tests whether the last texture DMA has finished |
| `0c0fc360` | `kmSetStrideWidth` | `sdk_sig` | Sets the stride texture width |
| `0c0fc400` | `kmCreateCombinedTextureSurface` | `sdk_sig` | Creates a combined texture surface |
| `0c0fc4b2` | `kmCreateContiguousTextureSurface` | `sdk_sig` | Creates a contiguous texture surface |
| `0c0fc63c` | `kmLoadTextureBlock` | `sdk_sig` | Loads one block of a texture |
| `0c0fc6d6` | `kmLoadTexturePart` | `sdk_sig` | Loads part of a texture |
| `0c0fc746` | `kmLoadRectangleTexturePart` | `sdk_sig` | Loads part of a rectangle texture |
| `0c0fc812` | `kmLoadYUVTexture` | `sdk_sig` | Loads a YUV texture through the converter |
| `0c0fc99e` | `kmLoadVQCodebook` | `sdk_sig` | Loads a VQ code book |
| `0c0fca52` | `kmGetFreeTextureMem` | `sdk_sig` | Returns the free texture memory |
| `0c0fcb28` | `kmGetTexture` | `sdk_sig` | Reads a texture back from texture memory |
| `0c0fcb8a` | `kmGarbageCollectTexture` | `sdk_sig` | Compacts texture memory |
| `0c0fcbc0` | `kmtex_CheckTextureFormat` | `sdk_sig` | Checks a texture format and size |
| `0c0fcea0` | `kmtex_GetTextureLevel` | `sdk_sig` | Returns the mipmap level of a texture size |
| `0c0fcf46` | `kmtex_calc_surface_size` | `c_body` | Returns the byte size of a texture surface |
| `0c0fcfa0` | `kmtex_calc_linear_size` | `c_body` | Returns the byte size of a linear texture |
| `0c0fcff0` | `kmtex_calc_vq_size` | `c_body` | Returns the byte size of a VQ texture |
| `0c0fd04e` | `kmtex_calc_palette_size` | `c_body` | Returns the byte size of a palettised texture |
| `0c0fd0dc` | `kmtex_calc_small_vq_size` | `c_body` | Returns the byte size of a small VQ texture |
| `0c0fd160` | `kmtex_load_mipmap_chain` | `c_body` | Loads a full mipmap chain |
| `0c0fd18a` | `kmtex_get_mipmap_chain` | `c_body` | Reads a full mipmap chain back |
| `0c0fd1e0` | `kmtex_load_small_vq` | `c_body` | Loads a small VQ texture |
| `0c0fd240` | `kmtex_get_small_vq` | `c_body` | Reads a small VQ texture back |
| `0c0fd2ce` | `kmtex_reload_mipmap_4bpp` | `c_body` | Reloads one mipmap level of a 4-bit texture |
| `0c0fd496` | `kmtex_reload_mipmap_8bpp` | `c_body` | Reloads one mipmap level of an 8-bit texture |
| `0c0fd560` | `kmtex_reload_mipmap_16bpp` | `c_body` | Reloads one mipmap level of a 16-bit texture |
| `0c0fd660` | `kmtex_reload_mipmap_vq` | `c_body` | Reloads one mipmap level of a VQ texture |
| `0c0fd8c0` | `kmfSetVertexBufferBaseAddress` | `sdk_sig` | Sets the vertex buffer base address |
| `0c0fd8cc` | `kmfGetInternalSystemMetrics` | `sdk_sig` | Returns the internal system metrics |
| `0c0fdaca` | `kmfSetTimeOutCount` | `sdk_sig` | Sets the wait time-out count |
| `0c0fdb84` | `kmfInitializeYUVConverter` | `sdk_sig` | Initialises the YUV converter |
| `0c0fdc60` | `kmfSetVirticalFilterMode` | `sdk_sig` | Sets the vertical filter mode |
| `0c0fdda0` | `kmiMemCopy8` | `sdk_sig` | Copies memory in 8-byte units |
| `0c0fddbe` | `kmiMemCopy4` | `sdk_sig` | Copies memory in 4-byte units |
| `0c0fddce` | `kmiPurgeCache` | `sdk_sig` | Purges the operand cache |
| `0c0fddd4` | `kmiExCallBackFunc` | `sdk_sig` | Calls a registered callback |
| `0c0fde38` | `gd_subcode_crc16_update` | `c_body` | Updates the subcode CRC with one byte |
| `0c0fde72` | `gd_subcode_crc16_verify` | `c_body` | Verifies the CRC of a subcode frame |
| `0c0fdea0` | `gd_subcode_bcd_decode` | `c_body` | Converts a BCD byte to binary |
| `0c0fdeba` | `gd_subcode_msf_to_frames` | `c_body` | Converts minute, second and frame to a frame number |
| `0c0fdef0` | `gdDecSubcode` | `sdk_sig` | Decodes GD-ROM subcode data |
| `0c0fe8c0` | `pd_peripheral_copy_extra_data` | `c_body` | Copies the extra data of a peripheral |
| `0c0fe8fa` | `pd_peripheral_get_extra_data` | `c_body` | Returns the extra data of a peripheral |
| `0c0fe924` | `syCachePREF_s` | `sdk_sig` | Prefetches one cache line |
| `0c0fe938` | `syCacheInit_P2_` | `sdk_sig` | Sets the cache control register from uncached memory |
| `0c0fe978` | `syCacheOCBI` | `sdk_sig` | Invalidates operand cache lines of a range |
| `0c0feab4` | `cache_oc_invalidate_scan_indexed` | `c_body` | Invalidates a range by scanning the address array in index mode |
| `0c0fecd8` | `cache_oc_purge_scan_indexed` | `c_body` | Purges a range by scanning the address array in index mode |
| `0c0feefc` | `cache_oc_writeback_scan_indexed` | `c_body` | Writes back a range by scanning the address array in index mode |
| `0c0fefee` | `syCachePREF` | `sdk_sig` | Prefetches the cache lines of a range |
| `0c0ff02c` | `syCachePurgeAll` | `sdk_sig` | Purges the whole operand cache |
| `0c0ff15c` | `syChainInit` | `sdk_sig` | Initialises the interrupt chain |
| `0c0ff1ac` | `syChainAddHandler` | `sdk_sig` | Adds a handler to an interrupt chain |
| `0c0ff35a` | `syChainMasterHandler` | `sdk_sig` | Runs the handlers of an interrupt chain |
| `0c0ff37e` | `syChainMasterHandlerPVR_H` | `sdk_sig` | Interrupt chain entry for the PVR high-priority level |
| `0c0ff3c8` | `syChainMasterHandlerPVR_V` | `sdk_sig` | Interrupt chain entry for the PVR vertical-blank level |
| `0c0ff3ee` | `syChainClx1Handler` | `sdk_sig` | Interrupt chain handler for the CLX1 interrupts |
| `0c0ff4b4` | `syChainDeleteHandler` | `sdk_sig` | Removes a handler from an interrupt chain |
| `0c0ff620` | `syIntEnableInt` | `sdk_sig` | Enables interrupts |
| `0c0ff640` | `syIntInit` | `sdk_sig` | Initialises the interrupt controller |
| `0c0ff7e0` | `syHwInit_noop_hook` | `c_body` | Empty hook called by syHwInit |
| `0c0ff7e4` | `syHwFinish_noop_hook` | `c_body` | Empty hook called by syHwFinish |
| `0c0ff884` | `syTmrInit` | `sdk_sig` | Initialises the timer library |
| `0c0ff8aa` | `syTmrGetCount` | `sdk_sig` | Returns the free-running timer count |
| `0c0ff8b4` | `syTmrDiffCount` | `sdk_sig` | Returns the difference of two timer counts |
| `0c0ff8ba` | `syTmrCountToMicro` | `sdk_sig` | Converts a timer count to microseconds |
| `0c0ff90c` | `syTmrInt1SetEx` | `sdk_sig` | Sets up the timer 1 interrupt |
| `0c0ff9e0` | `sy_tmr_int1_handler` | `c_body` | Timer 1 interrupt handler |
| `0c0ffa04` | `sy_tmr_gen_handler` | `c_body` | General-purpose timer interrupt handler |
| `0c0ffa42` | `syTmrGenSetInt` | `sdk_sig` | Sets the general-purpose timer interrupt |
| `0c0ffaf8` | `syTmrGenSetClock` | `sdk_sig` | Selects the general-purpose timer clock |
| `0c0ffb32` | `syTmrGenSetCount` | `sdk_sig` | Sets the general-purpose timer count |
| `0c0ffb4c` | `syTmrGenGetCount` | `sdk_sig` | Returns the general-purpose timer count |
| `0c0ffb56` | `syTmrGenCountToMicro` | `sdk_sig` | Converts a general-purpose timer count to microseconds |
| `0c0ffbac` | `syTmrGenMicroToCount` | `sdk_sig` | Converts microseconds to a general-purpose timer count |
| `0c0ffc30` | `kdVbInHandler` | `sdk_sig` | Maple driver handler for the start of vertical blank |
| `0c0ffc72` | `kdDmaEndHandler0` | `sdk_sig` | First Maple DMA end handler |
| `0c0ffcda` | `kdExecGun` | `sdk_sig` | Runs the light-gun sequence |
| `0c0ffd90` | `kdDmaEndHandler1` | `sdk_sig` | Second Maple DMA end handler |
| `0c0ffd98` | `kdVbOverHandler` | `sdk_sig` | Maple driver handler for a vertical blank overrun |
| `0c0ffdba` | `kd_refresh_device_cache` | `c_body` | Refreshes the cached Maple device information |
| `0c0ffdfc` | `kd_setup_interrupt_state` | `c_body` | Registers the Maple driver interrupt handlers |
| `0c0fff10` | `kdInitSystem` | `sdk_sig` | Initialises the Maple driver |
| `0c0fff62` | `kdInitSystemEx` | `sdk_sig` | Initialises the Maple driver with explicit parameters |
| `0c0fffb8` | `kdSendFrame` | `sdk_sig` | Queues a Maple frame for sending |
| `0c100196` | `kd_scan_gun_triggers` | `c_body` | Checks the light-gun trigger buttons of every port |
| `0c100260` | `kdRecvFrame` | `sdk_sig` | Fetches a received Maple frame |
| `0c10073c` | `kdGetVersion` | `sdk_sig` | Returns the Maple driver version |
| `0c10077e` | `kdDevGetControllerInfo` | `sdk_sig` | Returns the controller information of a device |
| `0c10084c` | `kdDevGetSIPInfo` | `sdk_sig` | Returns the sound input information of a device |
| `0c101090` | `pdVmsLcdBltAsmFlipV` | `sdk_sig` | Copies a VMU LCD bitmap flipped vertically |
| `0c1010c2` | `pdVmsLcdBltAsmFlipH` | `sdk_sig` | Copies a VMU LCD bitmap flipped horizontally |
| `0c1010ee` | `pdVmsLcdBltAsmFlipHV` | `sdk_sig` | Copies a VMU LCD bitmap flipped both ways |
| `0c10111a` | `pdVmsLcdBltAsm` | `sdk_sig` | Copies a VMU LCD bitmap |
| `0c101140` | `vmsfs_setretry` | `sdk_sig` | Sets the VMU access retry count |
| `0c101148` | `vmsfs_mediainfo_retry` | `sdk_sig` | Reads the media information with retries |
| `0c10121c` | `vmsfs_read_retry` | `sdk_sig` | Reads a VMU block with retries |
| `0c1012f4` | `vmsfs_write_retry` | `sdk_sig` | Writes a VMU block with retries |
| `0c1013d8` | `vmsfs_c_init` | `sdk_sig` | Initialises the VMU command fiber |
| `0c101502` | `vmsfs_c_exit` | `sdk_sig` | Shuts the VMU command fiber down |
| `0c10151a` | `vmsfs_c_dispatch_fiber` | `c_body` | Fiber entry that waits for a VMU command and dispatches it |
| `0c101a22` | `vmsfs_init` | `sdk_sig` | Initialises the VMU file system |
| `0c101b1c` | `vmsfs_init_work_new` | `sdk_sig` | Builds the work area for a newly formatted card |
| `0c101b58` | `vmsfs_init_work_normal` | `sdk_sig` | Builds the work area from the card contents |
| `0c101cae` | `vmsfs_resetwork` | `sdk_sig` | Resets the VMU work area |
| `0c102556` | `vmsfs_fat_find_system` | `sdk_sig` | Finds a free block in the system area of the FAT |
| `0c1025e0` | `vmsfs_fat_find_in` | `sdk_sig` | Finds a free block in a FAT range |
| `0c102632` | `vmsfs_getinfo` | `sdk_sig` | Returns the information of a VMU card |
| `0c10274c` | `vmsfs_diskfree` | `sdk_sig` | Returns the free user blocks |
| `0c102862` | `vmsfs_sysdiskfree` | `sdk_sig` | Returns the free system blocks |
| `0c103874` | `vmsfs_drop_file` | `sdk_sig` | Removes a file from the FAT and directory |
| `0c103c40` | `vmsfs_fsettime` | `sdk_sig` | Sets the time stamp of a file |
| `0c103d56` | `vmsfs_fgettime` | `sdk_sig` | Returns the time stamp of a file |
| `0c103e50` | `vmsfs_fsetattr` | `sdk_sig` | Sets the attributes of a file |
| `0c103f6c` | `vmsfs_fgetsize` | `sdk_sig` | Returns the size of a file |
| `0c104006` | `vmsfs_xfind` | `sdk_sig` | Finds files that match a pattern |
| `0c1040be` | `vmsfs_isformat` | `sdk_sig` | Tests whether a card is formatted |
| `0c104168` | `vmsfs_getvolume` | `sdk_sig` | Returns the volume information of a card |
| `0c1042ba` | `vmsfs_first_used_block` | `c_body` | Returns the first used block in the FAT |
| `0c104308` | `vmsfs_last_free_block` | `c_body` | Returns the last free block in the FAT |
| `0c10435a` | `vmsfs_entry_starting_at` | `c_body` | Finds the directory entry that starts at a block |
| `0c1043c6` | `vmsfs_check_links` | `c_body` | Checks the block chain of a file |
| `0c1045b4` | `vmsfs_cache_dir` | `sdk_sig` | Reads the directory into the cache |
| `0c104622` | `vmsfs_rechain_dir` | `sdk_sig` | Rebuilds the directory block chain |
| `0c104742` | `vmsfs_flush_dir` | `sdk_sig` | Writes changed directory blocks back |
| `0c10486e` | `vmsfs_name_length` | `c_body` | Returns the length of a VMU file name |
| `0c10489c` | `vmsfs_name_equal` | `c_body` | Compares two VMU file names |
| `0c1048e6` | `vmsfs_unpack_entry` | `c_body` | Unpacks a directory entry |
| `0c104962` | `vmsfs_find_file` | `sdk_sig` | Finds a file in the directory cache |
| `0c105190` | `vmsfs_read_disk_image` | `sdk_sig` | Reads the whole card image |
| `0c10521a` | `vmsfs_write_disk_image` | `sdk_sig` | Writes the whole card image |
| `0c105438` | `vmsfs_save_file_verify` | `sdk_sig` | Saves a file and verifies it |
| `0c10563c` | `vmsfs_save_exec_file_verify` | `sdk_sig` | Saves an executable file and verifies it |
| `0c105878` | `vmsfs_scanfile` | `sdk_sig` | Scans the directory entries |
| `0c1058e2` | `vmsfs_rewrite_exec_file` | `sdk_sig` | Rewrites an executable file in place |
| `0c1059ac` | `kbCfgIni` | `sdk_sig` | Initialises the keyboard configuration |
| `0c105a14` | `syBtCfgSet` | `sdk_sig` | Writes the system configuration |
| `0c105b10` | `ADXCRS_Init` | `sdk_sig` | Initialises the ADX critical section |
| `0c105e60` | `ADXSJD_Destroy` | `sdk_sig` | Destroys a stream-joint decoder |
| `0c105e8a` | `ADXSJD_GetStat` | `sdk_sig` | Returns the state of a stream-joint decoder |
| `0c105e8e` | `ADXSJD_SetInSj` | `sdk_sig` | Sets the input stream joint |
| `0c105e9e` | `ADXSJD_SetMaxDecSmpl` | `sdk_sig` | Sets the maximum samples decoded per call |
| `0c105eb8` | `ADXSJD_Stop` | `sdk_sig` | Stops a stream-joint decoder |
| `0c105ed2` | `adxsjd_decode_prep` | `sdk_sig` | Decodes the header before decoding starts |
| `0c105fa4` | `adxsjd_get_wr` | `sdk_sig` | Returns the write position in the output joint |
| `0c106048` | `adxsjd_decexec_start` | `sdk_sig` | Starts decoding of one chunk |
| `0c106120` | `adxsjd_decexec_end` | `sdk_sig` | Finishes decoding of one chunk |
| `0c10624c` | `adxsjd_decode_exec` | `sdk_sig` | Runs the decode step |
| `0c1062f6` | `ADXSJD_SetTrapCnt` | `sdk_sig` | Sets the trap count |
| `0c106302` | `ADXSJD_SetTrapDtLen` | `sdk_sig` | Sets the trap data length |
| `0c106408` | `ADXSJD_GetSpsdInfo` | `sdk_sig` | Returns the SPSD header information of a decoder |
| `0c106432` | `ADXSTM_Finish` | `sdk_sig` | Shuts the ADX stream library down |
| `0c106436` | `ADXSTMF_Create` | `sdk_sig` | Creates an ADX stream handle |
| `0c1064b8` | `ADXSTMF_Destroy` | `sdk_sig` | Destroys an ADX stream handle |
| `0c1064c0` | `ADXSTM_OpenFname` | `sdk_sig` | Opens a stream by file name |
| `0c1065b8` | `ADXSTM_OpenFileRange` | `sdk_sig` | Opens a sector range of a file as a stream |
| `0c10660e` | `ADXSTM_Close` | `sdk_sig` | Closes a stream |
| `0c106636` | `ADXSTM_Start` | `sdk_sig` | Starts reading a stream |
| `0c106654` | `ADXSTM_Stop` | `sdk_sig` | Stops reading a stream |
| `0c106688` | `ADXSTM_Seek` | `sdk_sig` | Moves the read position of a stream |
| `0c1066a0` | `ADXSTM_EntryEosFunc` | `sdk_sig` | Registers the end-of-stream callback |
| `0c1066a6` | `ADXSTM_SetEos` | `sdk_sig` | Sets the end-of-stream sector |
| `0c1066f0` | `adxstmf_stat_exec` | `sdk_sig` | Runs the read state of a stream |
| `0c10683c` | `ADXSTMF_ExecHndl` | `sdk_sig` | Runs the server of one stream |
| `0c10687c` | `ADXSTM_GetStat` | `sdk_sig` | Returns the state of a stream |
| `0c1068b6` | `ADXSTM_SetBufSize` | `sdk_sig` | Sets the buffer levels of a stream |
| `0c1068e4` | `ADXSTM_Tell` | `sdk_sig` | Returns the read position of a stream |
| `0c1068fc` | `ADXSTM_GetGdfsStat` | `sdk_sig` | Returns the GD file system state of a stream |
| `0c106994` | `adxt_trap_entry` | `sdk_sig` | Loop trap callback of a voice |
| `0c106a86` | `adxt_set_outpan` | `sdk_sig` | Applies the output pan of a voice |
| `0c106ef4` | `ADXT_ExecErrChk` | `sdk_sig` | Checks a voice for read errors |
| `0c107048` | `ADXT_ExecHndl` | `sdk_sig` | Runs the server of one voice |
| `0c1070a0` | `mwRnaLockCs` | `sdk_sig` | Enters the renderer critical section |
| `0c1070b8` | `mwRnaUnlockCs` | `sdk_sig` | Leaves the renderer critical section |
| `0c1070ce` | `mw_rna_noop_hook` | `c_body` | Empty hook called by the renderer init and transfer paths |
| `0c1070d2` | `mwRnaInit` | `sdk_sig` | Initialises the sound renderer |
| `0c10710e` | `mwRnaFinish` | `sdk_sig` | Shuts the sound renderer down |
| `0c1071b4` | `mwlRnaSetInitMember` | `sdk_sig` | Sets the initial members of a renderer handle |
| `0c107206` | `mwlRnaAllocObj` | `c_body` | Finds a free renderer handle |
| `0c107234` | `mwRnaCreate` | `sdk_sig` | Creates a renderer handle |
| `0c10735c` | `mwRnaDestroy` | `sdk_sig` | Destroys a renderer handle |
| `0c1073ea` | `mwRnaStart` | `sdk_sig` | Starts a renderer |
| `0c107432` | `mwlRnaTransfer` | `c_body` | Copies sample data to the sound buffer |
| `0c10747e` | `mw_rna_stop_noop_hook` | `c_body` | Empty hook called when a renderer stops |
| `0c107482` | `mwRnaStop` | `sdk_sig` | Stops a renderer |
| `0c107508` | `mwRnaPause` | `sdk_sig` | Pauses a renderer |
| `0c10755a` | `mwRnaContinue` | `sdk_sig` | Continues a paused renderer |
| `0c1075e4` | `mwRnaIsPause` | `sdk_sig` | Tests whether a renderer is paused |
| `0c107602` | `mwlRnaIsCopyEnd` | `sdk_sig` | Tests whether the sample copy has finished |
| `0c1076ba` | `mwlRnaAddWrPos` | `sdk_sig` | Advances the write position |
| `0c1077d4` | `mwlRnaAddFlushPos` | `c_body` | Advances the flush position |
| `0c107872` | `mwRnaSetTransSw` | `sdk_sig` | Sets the transfer switch |
| `0c10796a` | `mwRnaSetPlaySw` | `sdk_sig` | Sets the play switch |
| `0c107a36` | `mwlRnaAddRdPos` | `sdk_sig` | Advances the read position |
| `0c107abc` | `mwlRnaStartCopy` | `sdk_sig` | Starts a sample copy |
| `0c107bbe` | `mwlRnaStartFlushCopy` | `c_body` | Starts the copy of silence after the last sample |
| `0c107cec` | `mwlRnaExecSvrHndl` | `sdk_sig` | Runs the server of one renderer |
| `0c107df0` | `mwRnaExecServer` | `sdk_sig` | Runs the renderer server |
| `0c107e30` | `mwRnaGetTime` | `sdk_sig` | Returns the play time |
| `0c107e60` | `mwRnaGetStat` | `sdk_sig` | Returns the renderer state |
| `0c107e7e` | `mwRnaGetTransSw` | `sdk_sig` | Returns the transfer switch |
| `0c107ea4` | `mwRnaGetPlaySw` | `sdk_sig` | Returns the play switch |
| `0c107ecc` | `mwRnaGetAutoSw` | `sdk_sig` | Returns the automatic switch |
| `0c107ef6` | `mwRnaGetNumData` | `sdk_sig` | Returns the samples held in the buffer |
| `0c107f24` | `mwRnaGetNumRoom` | `sdk_sig` | Returns the free room in the buffer |
| `0c107f44` | `mwRnaSetNumChan` | `sdk_sig` | Sets the channel count |
| `0c107fbc` | `mwRnaSetStartSmpl` | `sdk_sig` | Sets the start sample |
| `0c107fce` | `mwRnaSetBitPerSmpl` | `sdk_sig` | Sets the bits per sample |
| `0c108000` | `mwRnaSetSfreq` | `sdk_sig` | Sets the sampling frequency |
| `0c108010` | `mwRnaSetOutVol` | `sdk_sig` | Sets the output volume |
| `0c108094` | `mwRnaSetOutPan` | `sdk_sig` | Sets the output pan |
| `0c1080f0` | `mwRnaSetFx` | `sdk_sig` | Sets the effect send |
| `0c108188` | `mwRnaSetPitch` | `sdk_sig` | Sets the pitch |
| `0c1081d6` | `mwRnaGetBitPerSmpl` | `sdk_sig` | Returns the bits per sample |
| `0c1081f2` | `mwRnaGetSfreq` | `sdk_sig` | Returns the sampling frequency |
| `0c10822c` | `mwRnaGetOutPan` | `sdk_sig` | Returns the output pan |
| `0c108252` | `mwRnaGetFx` | `sdk_sig` | Returns the effect send |
| `0c108290` | `mwRnaGetPitch` | `sdk_sig` | Returns the pitch |
| `0c108304` | `mwRnaSetFilter` | `sdk_sig` | Sets the filter |
| `0c108358` | `mwRnaGetFilter` | `sdk_sig` | Returns the filter |
| `0c108372` | `mwRnaSetStmHdInfo` | `sdk_sig` | Sets the stream header information |
| `0c108474` | `SJMEM_Lock` | `sdk_sig` | Locks the memory stream joints |
| `0c10848c` | `SJMEM_Unlock` | `sdk_sig` | Unlocks the memory stream joints |
| `0c1084a4` | `SJMEM_Error` | `sdk_sig` | Memory stream joint error handler |
| `0c1084a8` | `SJMEM_Init` | `sdk_sig` | Initialises the memory stream joints |
| `0c1084b6` | `SJMEM_Create` | `sdk_sig` | Creates a memory stream joint |
| `0c108520` | `SJMEM_Destroy` | `sdk_sig` | Destroys a memory stream joint |
| `0c10853e` | `SJMEM_GetUuid` | `sdk_sig` | Returns the UUID of a memory stream joint |
| `0c108542` | `SJMEM_EntryErrFunc` | `sdk_sig` | Registers the error callback of a memory stream joint |
| `0c108548` | `SJMEM_Reset` | `sdk_sig` | Resets a memory stream joint |
| `0c108552` | `SJMEM_GetNumData` | `sdk_sig` | Returns the data held in a memory stream joint |
| `0c108582` | `SJMEM_GetChunk` | `sdk_sig` | Takes a chunk from a memory stream joint |
| `0c10860c` | `SJMEM_PutChunk` | `sdk_sig` | Puts a chunk into a memory stream joint |
| `0c10864c` | `SJMEM_UngetChunk` | `sdk_sig` | Returns an unused chunk to a memory stream joint |
| `0c1086cc` | `SJMEM_IsGetChunk` | `sdk_sig` | Tests whether a chunk can be taken from a memory stream joint |
| `0c108734` | `SJRBF_Lock` | `sdk_sig` | Locks the ring-buffer stream joints |
| `0c10874c` | `SJRBF_Unlock` | `sdk_sig` | Unlocks the ring-buffer stream joints |
| `0c108764` | `SJRBF_Error` | `sdk_sig` | Ring-buffer stream joint error handler |
| `0c108768` | `SJRBF_Init` | `sdk_sig` | Initialises the ring-buffer stream joints |
| `0c108776` | `SJRBF_Create` | `sdk_sig` | Creates a ring-buffer stream joint |
| `0c1087e0` | `SJRBF_Destroy` | `sdk_sig` | Destroys a ring-buffer stream joint |
| `0c1087fe` | `SJRBF_GetUuid` | `sdk_sig` | Returns the UUID of a ring-buffer stream joint |
| `0c108802` | `SJRBF_EntryErrFunc` | `sdk_sig` | Registers the error callback of a ring-buffer stream joint |
| `0c108816` | `SJRBF_GetNumData` | `sdk_sig` | Returns the data held in a ring-buffer stream joint |
| `0c10893a` | `SJRBF_PutChunk` | `sdk_sig` | Puts a chunk into a ring-buffer stream joint |
| `0c1089f4` | `SJRBF_UngetChunk` | `sdk_sig` | Returns an unused chunk to a ring-buffer stream joint |
| `0c108ac2` | `SJRBF_IsGetChunk` | `sdk_sig` | Tests whether a chunk can be taken from a ring-buffer stream joint |
| `0c108b48` | `SJRBF_GetBufPtr` | `sdk_sig` | Returns the buffer address of a ring-buffer stream joint |
| `0c108b4c` | `SJRBF_GetBufSize` | `sdk_sig` | Returns the buffer size of a ring-buffer stream joint |
| `0c108b50` | `SJRBF_GetXtrSize` | `sdk_sig` | Returns the extra buffer size of a ring-buffer stream joint |
| `0c108b60` | `kmiInitTimer` | `sdk_sig` | Initialises the Kamui timer |
| `0c108b64` | `kmiInitializeDriver` | `sdk_sig` | Initialises the Kamui driver |
| `0c108e58` | `kmiReleaseHardware` | `sdk_sig` | Releases the graphics hardware |
| `0c108e74` | `kmiInitializeHardware` | `sdk_sig` | Initialises the graphics hardware |
| `0c108fe8` | `kmiFatalErrorEntry` | `sdk_sig` | Reports a fatal error through the callback |
| `0c109020` | `kmiFBreset` | `sdk_sig` | Resets the frame buffer allocator |
| `0c1092e0` | `kmiFBalloc` | `sdk_sig` | Allocates frame buffer memory |
| `0c109382` | `kmiFBallocEx` | `sdk_sig` | Allocates frame buffer memory with options |
| `0c109440` | `kmiTAallocEx` | `sdk_sig` | Allocates tile accelerator memory |
| `0c1094a0` | `kmiTXalloc` | `sdk_sig` | Allocates texture memory |
| `0c109518` | `kmiCBalloc` | `sdk_sig` | Allocates a VQ code book |
| `0c109584` | `kmiABSalloc` | `sdk_sig` | Allocates memory at a fixed address |
| `0c1095c2` | `kmiMIPalloc` | `sdk_sig` | Allocates mipmap texture memory |
| `0c1096a2` | `kmiVQalloc` | `sdk_sig` | Allocates VQ texture memory |
| `0c109800` | `kmiFBfree` | `sdk_sig` | Frees frame buffer memory |
| `0c109890` | `kmiFBfreeEx` | `sdk_sig` | Frees frame buffer memory with options |
| `0c1098e0` | `kmiVQFBfree` | `sdk_sig` | Frees VQ texture memory |
| `0c1099e0` | `kmiFBgetfreemem` | `sdk_sig` | Returns the free frame buffer memory |
| `0c109c06` | `kmiFBgetfreememEx` | `sdk_sig` | Returns the free frame buffer memory with options |
| `0c109c8e` | `kmiFBSortQueue` | `sdk_sig` | Sorts the allocation queue |
| `0c109cce` | `kmiFBGarbageCollect` | `sdk_sig` | Compacts the frame buffer memory |
| `0c109d40` | `kmi_fb_place_mipmap` | `c_body` | Places a mipmap texture in frame buffer memory |
| `0c109e20` | `kmi_fb_find_dual_bank_offset` | `c_body` | Finds an offset that is free in both memory banks |
| `0c109f4c` | `kmi_fb_check_range_free` | `c_body` | Tests whether a memory range is free |
| `0c109fae` | `kmi_fb_alloc_at` | `c_body` | Allocates a block at a given offset |
| `0c10a2e0` | `kmi_fb_alloc_block` | `c_body` | Allocates a block from the free list |
| `0c10a47c` | `kmi_fb_alloc_texture` | `c_body` | Allocates a block for a texture |
| `0c10a5c0` | `kmi_fb_alloc_vq_page` | `c_body` | Allocates a page for small VQ textures |
| `0c10a7e0` | `kmi_fb_find_released_pair` | `c_body` | Finds a matching pair of released blocks |
| `0c10a8a0` | `kmi_fb_find_used_block` | `c_body` | Finds the used block at an address |
| `0c10a8de` | `kmi_fb_free_block` | `c_body` | Frees one block |
| `0c10aa20` | `kmytex_FBAllocEntry` | `sdk_sig` | Takes an entry from the block entry pool |
| `0c10aa80` | `kmytex_FBFreeEntry` | `sdk_sig` | Returns an entry to the block entry pool |
| `0c10aad4` | `kmytex_FBEnQueueTop` | `sdk_sig` | Inserts an entry at the head of a queue |
| `0c10ab20` | `kmytex_FBEnQueueEntry` | `sdk_sig` | Inserts an entry into a queue |
| `0c10ab3c` | `kmytex_FBDeQueueEntry` | `sdk_sig` | Removes an entry from a queue |
| `0c10ab6c` | `kmi_fb_move_block_data` | `c_body` | Moves the data of a block during compaction |
| `0c10ac40` | `kmi_fb_sort_by_address` | `c_body` | Sorts blocks by address |
| `0c10acec` | `kmi_fb_compact_bank` | `c_body` | Compacts one memory bank |
| `0c10af66` | `kmi_fb_alloc_vq_page_at` | `c_body` | Allocates a small VQ page at a given address |
| `0c10b260` | `kmytex_GetSmallVQprofile` | `sdk_sig` | Returns the layout profile of a small VQ texture |
| `0c10b388` | `kmi_vq_page_alloc_entry` | `c_body` | Allocates an entry inside a small VQ page |
| `0c10b3e0` | `kmytex_VQFreeEntry` | `sdk_sig` | Frees an entry inside a small VQ page |
| `0c10b434` | `kmi_vq_page_link` | `c_body` | Links a small VQ page into its list |
| `0c10b480` | `kmi_vq_page_unlink` | `c_body` | Unlinks a small VQ page from its list |
| `0c10b4b0` | `kmi_fb_find_released_vq_pair` | `c_body` | Finds a matching pair of released VQ blocks |
| `0c10b580` | `kmi_fb_find_common_free_offset` | `c_body` | Finds an offset free in both free lists |
| `0c10b5f2` | `kmi_convert_address_64to32` | `c_body` | Converts a 64-bit-area texture address to the 32-bit area |
| `0c10b614` | `kmi_convert_address_32to64` | `c_body` | Converts a 32-bit-area texture address to the 64-bit area |
| `0c10b680` | `kmiInitializeDMA` | `sdk_sig` | Initialises Kamui DMA |
| `0c10b740` | `kmiDMAHazardReset` | `sdk_sig` | Resets DMA after a hazard |
| `0c10b7b0` | `kmiDMAtoTARequest` | `sdk_sig` | Requests a DMA transfer to the tile accelerator |
| `0c10ba20` | `kmiExecuteDMAChain` | `sdk_sig` | Starts the next queued DMA transfer |
| `0c10bb58` | `kmiQueryFinishDMA` | `sdk_sig` | Tests whether DMA has finished |
| `0c10bbb4` | `kmiWaitForFinishDMA` | `sdk_sig` | Waits until DMA has finished |
| `0c10bc80` | `kmiGetProfileInt` | `sdk_sig` | Returns a default integer profile value |
| `0c10bce0` | `kmiResetBoard` | `sdk_sig` | Resets the graphics board |
| `0c10c01a` | `kmiInitializeFog` | `sdk_sig` | Initialises the fog registers and table |
| `0c10c08c` | `kmiUnloadDevice` | `sdk_sig` | Unloads the device |
| `0c10c0e0` | `kmi_display_frame_setup_store` | `c_body` | Stores the frame setup in the shadow display registers |
| `0c10c280` | `kmiFBControl` | `sdk_sig` | Sets the frame buffer control registers |
| `0c10c760` | `kmiDACControl` | `sdk_sig` | Sets the display output mode |
| `0c10ca40` | `kmiInitPAL` | `sdk_sig` | Sets the PAL display timing |
| `0c10cc84` | `kmiInitNTSC` | `sdk_sig` | Sets the NTSC display timing |
| `0c10cf60` | `kmiInitVGA` | `sdk_sig` | Sets the VGA display timing |
| `0c10d0a0` | `kmiEnableVSyncInterrupt` | `sdk_sig` | Enables the vertical-sync interrupt |
| `0c10d0a4` | `kmiEnableHSyncInterrupt` | `sdk_sig` | Enables the horizontal-sync interrupt |
| `0c10d0c0` | `kmiInitInterrupt` | `sdk_sig` | Initialises the Kamui interrupts |
| `0c10d114` | `kmi_show_rendered_frame` | `c_body` | Switches the display to the rendered frame |
| `0c10d240` | `kmi_start_ta_transfer` | `c_body` | Starts the transfer of the next scene to the tile accelerator |
| `0c10d4ea` | `kmi_start_render` | `c_body` | Starts rendering of the next scene |
| `0c10d760` | `kmi_vsync_interrupt` | `c_body` | Vertical-sync interrupt service |
| `0c10dabe` | `kmi_ta_done_interrupt` | `c_body` | Service for the end of a display list transfer |
| `0c10dbe0` | `kmi_grow_overflowed_area` | `c_body` | Enlarges a tile accelerator area after an overflow |
| `0c10dd58` | `kmi_isp_overflow_interrupt` | `c_body` | Service for a parameter buffer overflow |
| `0c10dd8c` | `kmi_ol_overflow_interrupt` | `c_body` | Service for an object list overflow |
| `0c10ddb4` | `kmi_strip_overrun_interrupt` | `c_body` | Service for a strip buffer overrun |
| `0c10ddd2` | `kmiInterruptHandlerSH` | `sdk_sig` | Kamui interrupt handler |
| `0c10e146` | `kmi_dispatch_callback` | `c_body` | Calls the callback of an interrupt event |
| `0c110320` | `kmi_get_opb_size` | `c_body` | Returns the object pointer buffer size of a list |
| `0c11035c` | `kmi_set_ta_registers` | `c_body` | Writes the tile accelerator registers |
| `0c110462` | `kmiCreateDummyTranslucentObject` | `sdk_sig` | Creates the dummy translucent object |
| `0c1104c8` | `kmiCreateRegionArray` | `sdk_sig` | Creates the region array |
| `0c110be0` | `kmiInitializeTA` | `sdk_sig` | Initialises the tile accelerator |
| `0c110ea8` | `kmiResetTA` | `sdk_sig` | Resets the tile accelerator |
| `0c110f04` | `syIntExpISRTop` | `sdk_sig` | Exception and interrupt entry stubs that jump to the master service routine |
| `0c110f6c` | `syIntMasterISR` | `sdk_sig` | Master interrupt service routine |
| `0c1110b8` | `syIntMasterISR_2` | `sdk_sig` | Second part of the master interrupt service routine |
| `0c111310` | `mpdrv_init` | `sdk_sig` | Initialises the Maple bus driver |
| `0c11142c` | `mpdrv_init_ex` | `sdk_sig` | Initialises the Maple bus driver with explicit buffers |
| `0c11163a` | `mpdrv_frame_make` | `sdk_sig` | Builds a Maple frame |
| `0c111c9c` | `mpdrv_autoflash` | `c_body` | Sets the automatic light-gun flash mode |
| `0c111ca6` | `mpdrv_get_autoflash` | `c_body` | Returns the automatic light-gun flash mode |
| `0c111cb8` | `mpdrv_init_globals` | `c_body` | Clears the driver globals |
| `0c1123f2` | `mpdrv_hreset` | `sdk_sig` | Sends the light-gun reset pattern |
| `0c112672` | `mpdrv_decide_presence` | `sdk_sig` | Updates which Maple devices are present |
| `0c1126ba` | `mpdrv_read_response` | `sdk_sig` | Reads the response of a device |
| `0c112718` | `mpdrv_update_root` | `sdk_sig` | Updates the root device of a port |
| `0c1127bc` | `mpdrv_update_expansion` | `sdk_sig` | Updates the expansion devices of a port |
| `0c1128ee` | `mpdrv_read_device_info` | `sdk_sig` | Reads the device information |
| `0c112f1e` | `mpdrv_v2p` | `sdk_sig` | Converts a virtual address to a physical address |
| `0c112ff8` | `vmsio_init` | `sdk_sig` | Initialises VMU block input and output |
| `0c113000` | `vmsio_exit` | `sdk_sig` | Shuts VMU block input and output down |
| `0c1136ee` | `fm_mng_load_partition` | `c_body` | Loads a flash memory partition block |
| `0c1137d4` | `fm_mng_rewrite_partition` | `c_body` | Rewrites a flash memory partition |
| `0c113890` | `fm_mng_append_block` | `c_body` | Appends a block to a flash memory partition |
| `0c113958` | `fm_mng_read_block` | `c_body` | Reads one flash memory block |
| `0c1139b0` | `fm_mng_write_step` | `c_body` | Advances a flash memory write |
| `0c113d18` | `ADXB_Init` | `sdk_sig` | Initialises the basic decoder |
| `0c113d2c` | `adxb_DefGetWr` | `sdk_sig` | Default callback that returns the write position |
| `0c113d4a` | `adxb_DefAddWr` | `sdk_sig` | Default callback that advances the write position |
| `0c113d5c` | `ADXB_Create` | `sdk_sig` | Creates a basic decoder |
| `0c113df4` | `ADXB_Destroy` | `sdk_sig` | Destroys a basic decoder |
| `0c113e3c` | `ADX_DecodeInfoWav` | `sdk_sig` | Decodes a WAV header |
| `0c113ef4` | `ADXB_DecodeHeaderWav` | `sdk_sig` | Sets a basic decoder up from a WAV header |
| `0c113fd2` | `ADX_DecodeInfoSpsd` | `sdk_sig` | Decodes an SPSD header |
| `0c11408a` | `ADXB_DecodeHeaderSpsd` | `sdk_sig` | Sets a basic decoder up from an SPSD header |
| `0c114182` | `ADXB_DecodeHeaderAdx` | `sdk_sig` | Sets a basic decoder up from an ADX header |
| `0c11428e` | `ADXB_DecodeHeader` | `sdk_sig` | Detects the format and decodes the header |
| `0c114320` | `ADXB_EntryGetWrFunc` | `sdk_sig` | Registers the write position callback |
| `0c11432a` | `ADXB_EntryAddWrFunc` | `sdk_sig` | Registers the write advance callback |
| `0c114334` | `ADXB_GetPcmBuf` | `sdk_sig` | Returns the PCM buffer |
| `0c114338` | `ADXB_GetFormat` | `sdk_sig` | Returns the data format |
| `0c11433e` | `ADXB_GetSfreq` | `sdk_sig` | Returns the sampling frequency |
| `0c114342` | `ADXB_GetNumChan` | `sdk_sig` | Returns the channel count |
| `0c1144b8` | `ADXB_EvokeDecode` | `sdk_sig` | Starts decoding of a block run |
| `0c114584` | `memcpy2` | `sdk_sig` | Copies 16-bit words |
| `0c114598` | `ADXB_CopyExtraBufSte` | `sdk_sig` | Copies the stereo overrun to the buffer start |
| `0c1145cc` | `ADXB_CopyExtraBufMono` | `sdk_sig` | Copies the mono overrun to the buffer start |
| `0c1145f4` | `ADXB_EndDecode` | `sdk_sig` | Finishes a decode run |
| `0c114a6c` | `ADXB_ExecServer` | `sdk_sig` | Runs the basic decoder server |
| `0c114ab8` | `mwRnaErrEntryFunc` | `sdk_sig` | Registers the renderer error callback |
| `0c114aec` | `mw_rna_snd_init` | `c_body` | Initialises the renderer sound ports |
| `0c114b10` | `mw_rna_snd_header_alloc` | `c_body` | Takes a stream header from the pool |
| `0c114b50` | `mw_rna_snd_header_free` | `c_body` | Returns a stream header to the pool |
| `0c114b78` | `mw_rna_snd_port_find_free` | `c_body` | Finds a free sound port |
| `0c114bae` | `mw_rna_snd_create` | `c_body` | Opens a sound port |
| `0c114c70` | `mw_rna_snd_destroy` | `c_body` | Closes a sound port |
| `0c114cba` | `mw_rna_snd_set_header` | `c_body` | Uploads the header of a sound port |
| `0c114d44` | `mw_rna_snd_start` | `c_body` | Starts a sound port |
| `0c114d8a` | `mw_rna_snd_stop` | `c_body` | Stops a sound port |
| `0c114da6` | `mw_rna_snd_stop_all` | `c_body` | Stops every sound port |
| `0c114dde` | `mw_rna_snd_get_freq` | `c_body` | Returns the frequency of a sound port |
| `0c114e00` | `mw_rna_snd_get_bits` | `c_body` | Returns the bits per sample of a sound port |
| `0c114e22` | `mw_rna_snd_get_volume` | `c_body` | Returns the volume of a sound port |
| `0c114e3e` | `mw_rna_snd_get_pan` | `c_body` | Returns the pan of a sound port |
| `0c114e5c` | `mw_rna_snd_get_fx` | `c_body` | Returns the effect send of a sound port |
| `0c114ea4` | `mw_rna_snd_get_filter` | `c_body` | Returns the filter of a sound port |
| `0c114ed2` | `mw_rna_snd_get_play_pos` | `c_body` | Returns the play position of a sound port |
| `0c114ef4` | `mw_rna_snd_set_volume` | `c_body` | Sets the volume of a sound port |
| `0c114f6e` | `mw_rna_snd_set_direct_level` | `c_body` | Sets the direct level of a sound port |
| `0c114f90` | `mw_rna_snd_set_fx` | `c_body` | Sets the effect send of a sound port |
| `0c114fcc` | `mw_rna_snd_set_pan` | `c_body` | Sets the pan of a sound port |
| `0c115032` | `mw_rna_snd_set_pitch` | `c_body` | Sets the pitch of a sound port |
| `0c1150aa` | `mw_rna_snd_set_num_chan` | `c_body` | Sets the channel count of a sound port |
| `0c1150cc` | `mw_rna_snd_set_filter` | `c_body` | Sets the filter of a sound port |
| `0c115108` | `mw_rna_snd_set_start_pos_stub` | `c_body` | Start position setter that does nothing and returns 0 |
| `0c115128` | `mw_rna_snd_set_freq` | `c_body` | Sets the frequency of a sound port |
| `0c115174` | `mw_rna_snd_set_bits` | `c_body` | Sets the bits per sample of a sound port |
| `0c11518e` | `mw_rna_snd_get_header_param` | `c_body` | Reads one header parameter of a sound port |
| `0c1151a8` | `mw_rna_snd_header_get_param` | `c_body` | Reads one parameter from a header |
| `0c1151b8` | `mw_rna_snd_copy_to_buffer` | `c_body` | Starts a copy to the sound buffer |
| `0c1151d6` | `mw_rna_snd_get_copy_stat` | `c_body` | Returns the state of the copy |
| `0c1151de` | `mw_rna_snd_get_buffer` | `c_body` | Returns the sound buffer of a port |
| `0c115270` | `mpdrv_swaplong` | `sdk_sig` | Swaps the byte order of a long word |
| `0c115284` | `buFbrInit` | `sdk_sig` | Initialises the fiber library |
| `0c1152a4` | `buFbrCreateServer` | `sdk_sig` | Creates a fiber server |
| `0c11533a` | `buFbrCreateFiber` | `sdk_sig` | Creates a fiber |
| `0c115416` | `bu_fiber_free_slot` | `c_body` | Frees a fiber slot |
| `0c115438` | `buFbrExit` | `sdk_sig` | Shuts the fiber library down |
| `0c115464` | `buFbrDestroyServer` | `sdk_sig` | Destroys a fiber server |
| `0c1154a2` | `buFbrEndFiber` | `sdk_sig` | Ends the running fiber |
| `0c1154dc` | `buFbrKillFiber` | `sdk_sig` | Kills a fiber |
| `0c11550a` | `buFbrKillFiberLevel` | `sdk_sig` | Kills every fiber of a level |
| `0c11554e` | `buFbrWakeupFiber` | `sdk_sig` | Wakes a sleeping fiber |
| `0c11556a` | `buFbrSleepFiber` | `sdk_sig` | Puts the running fiber to sleep |
| `0c1155a8` | `buFbrSleepVFiber` | `sdk_sig` | Puts the running fiber to sleep for a number of vertical blanks |
| `0c1155ac` | `buFbrExecFiberServer` | `sdk_sig` | Runs the fibers of a server |
| `0c11568c` | `fmcalccrc` | `sdk_sig` | Computes the CRC of a flash memory block |
| `0c1156c8` | `ADX_GetCoefficient` | `sdk_sig` | Computes the ADX prediction coefficients |
| `0c11574c` | `ADX_DecodeInfo` | `sdk_sig` | Decodes the basic ADX header |
| `0c115880` | `ADX_DecodeInfoExADPCM2` | `sdk_sig` | Decodes the extended ADPCM header |
| `0c1158e6` | `ADX_DecodeInfoExLoop` | `sdk_sig` | Decodes the loop header |
| `0c115a48` | `ADXPD_Init` | `sdk_sig` | Initialises the ADX packet decoder |
| `0c115a52` | `ADXPD_Create` | `sdk_sig` | Creates a packet decoder |
| `0c115c2e` | `ADXPD_ExecServer` | `sdk_sig` | Runs the packet decoder server |
| `0c115c70` | `ADX_DecodeMono2` | `sdk_sig` | Decodes mono ADX blocks |
| `0c115d7c` | `ADX_DecodeSte2` | `sdk_sig` | Decodes stereo ADX blocks |
| `0c115fb8` | `ADX_DecodeSteFloat` | `sdk_sig` | Decodes stereo ADX blocks with the FPU |
| `0c1082d4` | `mwRnaIsOverflow` | `c_body` | Returns the overflow flag of the renderer |
| `0c010652` | `thunk_buExit` | `thunk` | Jump thunk to `buExit` |
| `0c0203d0` | `thunk_hit_load_object_table` | `thunk` | Jump thunk to `hit_load_object_table` |
| `0c05d8aa` | `thunk_obj_destroy` | `thunk` | Jump thunk to `obj_destroy` |
| `0c099396` | `thunk_res_pl_textures_release_all` | `thunk` | Jump thunk to `res_pl_textures_release_all` |
| `0c0d465c` | `thunk_attract_check_start_button` | `thunk` | Jump thunk to `attract_check_start_button` |
| `0c0d48e4` | `thunk_bgm_unduck` | `thunk` | Jump thunk to `bgm_unduck` |
| `0c0e0810` | `thunk_kmSetFogTable` | `thunk` | Jump thunk to `kmSetFogTable` |
| `0c100490` | `thunk_mpdrv_stat` | `thunk` | Jump thunk to `mpdrv_stat` |
| `0c100742` | `thunk_mpdrv_ischanged` | `thunk` | Jump thunk to `mpdrv_ischanged` |
| `0c100748` | `thunk_mpdrv_recognize` | `thunk` | Jump thunk to `mpdrv_recognize` |
| `0c101514` | `thunk_vmsfb_exec` | `thunk` | Jump thunk to `vmsfb_exec` |
| `0c108ede` | `thunk_kmiWriteRegister` | `thunk` | Jump thunk to `kmiWriteRegister` |
| `0c112fca` | `thunk_buFbrSleepVFiber` | `thunk` | Jump thunk to `buFbrSleepVFiber` |
| `0c115234` | `thunk_SJ_SplitChunk` | `thunk` | Jump thunk to `SJ_SplitChunk` |
