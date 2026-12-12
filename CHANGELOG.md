# Changelog

## 0.338.1
### For players
- **FREE BATTLE+ 2XVARIABLE BATTLE, TAG COM: the computer partner never tags you in** (Dan, 12 Dec): the computer's fighter beside a person used to hand the fight back by its own rule (more often the lower its health). Now it stays on the stage and fights until the person standing by calls themselves in with the tag buttons, or it is knocked out. The press lands at once when the computer's fighter is on its feet and free (standing, walking, crouching), as your own tag does; pressed while it is in a move, a jump or being hit it is ignored, and nothing is remembered (the press used to wait up to a second for the computer to stand still). A pair that is all computer tags by its rule as before.
- **2X modes' VS screen: the second portrait on the left** (Dan's screenshots, 12 Dec): started from the 2P side (PLAYER SIDE 2P), the other pair is on the left of the VS screen and its second fighter's portrait sat hidden behind the first's, a sliver of it showing. It is now beside it towards the middle, as the pair on the right has always been. NORMAL, WIDE and WIDE NATIVE.
### Technical
- src/extensions/twovar.c: twovar_person_calls calls partner_call_in (0x08862164) on the computer's fighter itself at the press, when it is in routine 1, step 0 with no hold; the latch (`call_wanted`, CALL_KEPT) is gone. twovar_standing never rolls for a computer whose mate is a person's.
- src/extensions/twox.c vs_fourth: the fourth portrait is VS_PAIR_APART towards the middle of fighter 2's by the side fighter 2's is on (it was always to the left).

## 0.338.0
### For players
- **ARCADE MODE+** (new, EX. MODE MENU's first tile; EX. SETTING > EX. MODES > EXTRA MODES; Dan, 12 Dec): ARCADE's ladder at **12 stages**, using the game's unused stage markers 10, 11 and 12. Stages 1 - 4 and 7 - 9 are the ladder's usual random picks, **stages 5 and 10 are two new random opponents** (nobody already on the ladder, no clash with the stages around them), **stage 6 is the rival** (with the rival's dialogue), **stage 11 the second boss and stage 12 the final boss**. Every stage plays exactly as the ARCADE fight it copies: difficulty, ISM, music, stage and dialogue, so the bosses feel exactly as they do in ARCADE. The ladder screen shows all 12 boxes, and comes before stages 11 and 12 as well (ARCADE goes straight from the win to a boss's VS screen). ARCADE itself is unchanged.
- **Scores to a file:** an ARCADE MODE+ run (ALL CLEAR or GAME OVER) writes its score, character and stage to `arcade_plus_scores.txt` beside the saves, and skips ARCADE's ranking, until SCORE RANKING+.
- **EX. MODE MENU's new order:** ARCADE MODE+ top left with FREE BATTLE+ under it; 2X DRAMATIC BATTLE top middle with 2XVARIABLE BATTLE under it.
- **FREE BATTLE+ gets ARCADE MODE+** as its first item (then 2X DRAMATIC BATTLE, 2XVARIABLE BATTLE): for now it is FREE BATTLE's own arcade entry, unchanged, with the select screen titled FREE BATTLE MODE+.

### Technical
- src/extensions/arcadeplus.c (new; feature EXTRA_MODES, on while GAME + 0x72 is 0 after the tile): `arcadeplus_fight` maps the 12 stages onto the game's ten fights (0,1,2,3,3,4,5,6,7,7,8,9) wherever the game looks the fight up (task/fight.c kind_by_fight and game_round_pick, task/fight_round.c screen_wait_step, special_match_9, cpu_choice_a / _b, fight_tune.c, fighter/handicaps.c, misc.c growing_value_limit); `arcadeplus_last_fight` makes BATTLE + 72 11. `arcadeplus_route` (after arcade_route_make, now wrapped) turns the ten-entry route at 0x09517988 into twelve, the two new picks by the game's random number, refusing characters already on it, a neighbour's kind and the avoid lists at 0x08A0EA24. The ladder screen's icon row (hud/icon_row.c icon_row_start, hud/bar_numbers.c bar_icons_fill, both wrapped) draws from its own 12-entry table. object/ranking.c run_ranking (wrapped): `arcadeplus_ranking` writes the score line and leaves the ranking out.
- task/fight.c win_screen_sub: BATTLE + 17 (a boss's stage chosen) no longer ends the ladder screen at once in ARCADE MODE+ (`arcadeplus_ladder_before_bosses`; 0 in extensions_off.c).
- src/extensions/exmodemenu.c: the tiles reordered and ARCADE MODE+'s (amber); src/extensions/freeplus.c: item 1 ARCADE MODE+, items 2 and 3 the 2X kinds; tools/data/pictures.txt and italiano.txt: arcade_plus texts. src/platform/ext_features.c: prefix `arcadeplus_`.
- Full ctest (-j 4): 101 of 101 passed, parity included.

## 0.337.2
### For players
- **EDIT MODE: no stray letters or button icons after the Lv number** (Dan's screenshot, 11 Dec): after the language was changed (ITALIANO back to ENGLISH, say), the first EDIT MODE of that run could draw a line of leftover text in the level's yellow font after "Lv 1", across the ISM PLUS EDIT panel and past the screen's edge. In that font lowercase letters are the PSP buttons and arrows, hence the "icons". It stayed for the rest of that run and was gone after a restart, which is why it looked random. Reproduced (ITALIANO, then ENGLISH, then EDIT MODE: "Lv 1 POTENZA") and gone with the fix.

### Technical
- src/extensions/chartags.c saves_tag_edit_level: 0x08842014 (number_to_text) writes no 0 byte after a number other than 0 (record_info_draw's buffer has one after its places). Ours, a 16-byte rt_alloc_ext block, got the byte after the two places from whatever was there before: the translations' text block (translations.c unload frees it on a language change) when the level's block landed in its place. The level's text now ends at its third byte.
- src/platform/mem.c rt_alloc_ext: each block handed out is cleared to 0, so no extension's buffer starts with a freed block's bytes (only our memory past 0x0A000000; the game's allocator, rt_alloc, is unchanged).

## 0.337.1
### For players
- **2X DRAMATIC BATTLE's L+R ladder: no boss fought twice over** (Dan, 11 Dec): its last two stages are R.DRAMATIC's own rows, M.Bison with M.Bison and then Shin Akuma with Shin Akuma. 2X's pairs are two characters, so those two now bring their 2XVARIABLE BATTLE partner: **M.Bison and Vega**, then **Shin Akuma and Evil Ryu**. Every other stage of both 2X DRAMATIC ladders is unchanged (none of them repeats a character), and 2XVARIABLE BATTLE's ladders were already free of repeats.
- **FREE BATTLE+ 2XVARIABLE BATTLE: each pad plays only its own side** (Dan, 11 Dec): with the pad that started on the 3P side and another pad on 1P, 1P's tag brought 2P in under the starter's pad, which then played 2P and its own 4P while the 1P pad played nothing. A person alone on a side now plays whichever of its pair is on the stage with their own pad, on either side, whoever started; the computer's pairs and a person playing alone against the computer are unchanged.
- **FREE BATTLE+ 2XVARIABLE BATTLE: the 4P seat's pad plays its fighter** (Dan's videos, 11 Dec): with three or four pads, the pad in the 4P seat could pause but not move, attack or tag, so its fighter stood still (and with it, in some line-ups, its whole side). It now plays like the other three. Checked with one to four pads on either side: every pad walks, tags and pauses its own fighter and nobody else's.
- **Any connected pad works the menus** (Dan, 11 Dec): OPTION MODE and its pages, ENTRY MODE, NETWORK, EDIT MODE and SCORE RANKING take every connected pad's buttons, to move, confirm and back out, as the MODE MENU already did. Before, only the pad that chose the tile and the next one could (pad 3 and up did nothing there). A PREVIEW's fight is still played by its own pads.
- **2X modes: TIME OVER counts both fighters of each pair** (Dan, 11 Dec): the game's two-against-one rule weighed the players' pair against the first enemy's health twice over, so the fourth fighter's health counted for nothing. Each pair's health is now added up (a knocked-out fighter's as none) and the pair with more wins the round; level is a draw. 2X DRAMATIC, 2XVARIABLE, their FREE BATTLE+ kinds and the 2X ladders.
- **SIDE SELECT: Circle bows out** (Dan, 11 Dec): a pad that has not locked a side leaves with Circle (the cancel sound) and its seat is free for another pad's START, or its own again. Circle on a locked side still unlocks it first. START on a pad that already has a seat does nothing. FREE BATTLE+'s 2XVARIABLE and 2X DRAMATIC alike.
- **FREE BATTLE+ 2XVARIABLE BATTLE: TAG, PLAYER or COM** (new; Dan, 11 Dec): each side is its own, and each side's boxes say who plays its partner, **TAG** over the side's ISM, always. Nobody on the side: COM, the computer plays both. Two people: PLAYER, one fighter each. Neither is a choice, so the row is skipped. One person: TAG is a row of their box, chosen right before its ISM: up and down change it, an attack button chooses with the rows' own sound, the rows' blue highlight under the value and, with PAD ICONS, the pad's bubble left of it; nothing blinks. PLAYER (the default) is as it was: that person plays whichever of the pair is on the stage. **COM** gives the partner to the computer: the person plays their own fighter, the tag hands over to the computer's one, which fights on its own and tags back by the computer pairs' rule, and the person can call themselves back in at any time with the tag buttons. The choice is kept from one match to the next. The same in NORMAL, WIDE and WIDE NATIVE.

### Technical
- src/extensions/twox.c stage_pair: a PAIR_ROWS row whose two characters are the same (rows 18 and 19, second set) takes `twovar_partner_for(first)` (twovar.c's PARTNERS table) as the fourth fighter.
- src/extensions/freeplus.c freeplus_fighter_pad: in 2XVARIABLE (tags) a fighter whose box nobody joined takes its pair mate's pad on the players' side too (only the enemy side did). The Variable kinds have every fighter without a pad read the starter's slot (playercfg.c variable_slot), which is only that side's person while the starter is on the 1P side.
- src/extensions/playercfg.c playercfg_read_pad: in the Variable kinds every fighter reads the starter's slot, and a fighter's own pad's word is copied into that place for the read. The 4P seat's pad has no slot (it was read from a fourth slot's place the game doesn't have): its word, already put in slot 1's place for 2X DRAMATIC's fourth fighter, is copied on into the starter's place with START's entry (L2 / R2).
- src/extensions/hooks.c: `menu_mode()` (GAME + 0x72 is 4, 5, 11, 12 or 14, no PREVIEW on): hooks_input_records feeds every pad to the PLAYER SIDE slot there, as on the MODE MENU (menu_pads).
- src/extensions/twox.c: `twox_time_up` after vitality_lead_by_mode (0x08828184, now wrapped): BATTLE + 12 from life 0 + 1 against 2 + 3 in line-up 3 with the fourth fighter in. freeplus.c pads_step: Circle unlocked clears the seat; freeplus_pads_frame ignores an unseated pad's Start in the frame a seated pad's comes (one controller shown twice by the host); freeplus_select_tasks seats the starter again when every pad left.
- src/extensions/freeplus.c: `assist_com[seat]` and `asking[seat]`; sides_settled marks every person whose box's partner nobody joined. The row runs from the game's ism_enter (0x088A382C), whose wrapper is now `ism_presentation_bselect_ism_enter` (anthology_select.c, any feature, each part its own switch): freeplus_assist_row returns 1 while TAG is chosen (the names in the code are from its first name, ASSIST), so the ISM's row is entered after it. assist_step draws the two lines in the game's font 3 centred on the side's ISM word (BOX_PLACES), freeplus_draw the highlight (a white block of our texture in the rows' blue, layer 12 as anthology_select.c's TYPE), padicons.c the bubble (freeplus_assist_choosing). freeplus_fighter_pad gives the partner the person's pad only with ASSIST PLAYER. New text `tag` ([free_battle_plus] in tools/data/pictures.txt, limits.txt; italiano CAMBIO); PLAYER is the game's own word, COM stays as it is in every language.
- src/extensions/twovar.c: in FREE BATTLE+ every fighter no pad plays is kept the computer's (was: the players' pair only when nobody played it), so a computer partner comes in as the computer's. twovar_person_calls (twox.c, after the fighters' frame): a person's fighter standing by beside a computer partner, with the tag's buttons pressed (partner_may_come's test), is called in the next time the computer's one stands free, within a second (twovar_standing).
- src/extensions/hooks.c hooks_pause: in FREE BATTLE+'s 2XVARIABLE the second pair's fighters also pause from their tagged-out mate's pad, as fighters 0 and 1 do (with four pads, the pad whose fighter 4 stood by could not pause). playercfg_read_pad: there, a fighter no pad plays reads an empty word in place of the starter's buttons (the starter's tag buttons brought a computer partner standing by on the other side in).

## 0.337.0
### For players
- **One ISM PRESENTATION switch** (EX. DISPLAY; was I-ISM PRESENTATION; Dan, 11 Dec): it now covers the I-ISM's and the S-ISMs' looks. EX. ANTHOLOGY's S-ISM PRESENTATION row is gone: with S-ISM SELECT on, ISM PRESENTATION brings the S-ISMs' wipes, finish colours and S-ISM D's pink. Your old `sism_presentation` setting is no longer read.
- **Every ENTRY gets the I-ISM wipe** with ISM PRESENTATION on, whatever it plays underneath: an X-ISM or V-ISM entry rolled into its own X or V with the gold logo on top (Dan's screenshot), and S-ISM and Final M.Bison entries got their own wipes. Outside World Tour an ENTRY is I-ISM throughout: the I wipe, the yellow I-ISM gauge and health bars (no S-ISM D pink), I-ISM on the VS screen. With it off, each gets its own ISM's wipe, as on the PSP.
- **S-ISM looks outside World Tour are for MODE SELECT's S-ISMs only** (ALPHA3 > MODE SELECT > S-ISM A / B / C / D): their S wipe, finish colours, S-ISM writing on the VS screen and S-ISM D's pink.
- **World Tour:** an S-ISM character always gets its S wipe (with S-ISM SELECT, whatever ISM PRESENTATION is), and keeps the game's yellow I-ISM gauge and health bars, S-ISM D too. Final M.Bison keeps X-ISM's wipe there.
- **A made Final M.Bison** (an ENTRY, or World Tour's) always shows I-ISM under his name on the VS screen; picked from the character select he shows none, as the game does.

### Technical
- `anthology_select.c`: `sism_presentation()` (FEAT_I_ISM_DISPLAY && rt_sism_select) replaces `rt_sism_presentation`; `sism_looks()` adds World Tour; `plays_saved_entry()` (the side's record in use, outside World Tour) keeps entries off the S-ISM labels (`label_for`) and the S-ISM HUD (`hud_sism`, which also returns 0 in World Tour).
- `i_ism_display.c`: `ism_presentation_logo_start` sets an I-ISM entry's +386 to A-ISM (0) for the logo's start, so the I replaces A's shapes for any ISM (put back after), as an S-ISM borrows its ISM's; a Final Bison ENTRY gets it too; `wipe_sism` skips entries outside World Tour.
- `wt_boss_view.c`: the VS banner's boss rules swap (I-ISM label for a made Final Bison) no longer needs ISM PRESENTATION.
- `exsetting.c` / `settings.c` / `ext_features.h`: the rows and a3mx.cfg (`ism_presentation` kept; `sism_presentation` ignored on load). `assets/translations/italiano.txt`: PRESENTAZ. ISM and its description.
- Drawing and presentation only: no parity run (Dan checked the build, 11 Dec).

## 0.336.2
### For players
- **A Final M.Bison ENTRY stays Final Bison in every mode** (GitHub issue 5): a Final Bison made in WORLD TOUR or EDIT MODE and played from ENTRY in another mode (ARCADE, VERSUS and the rest) fought as an ordinary A-ISM M.Bison, while ENTRY still showed BOSS. He now gets the same boss rules he has in WORLD TOUR (the bosses' rule set and the Final Bison flag), on either side. His gauge keeps the "I-ISM Lv" every ENTRY shows there, as in WORLD TOUR.

## 0.336.1
### For players
- **FREE BATTLE+ 2XVARIABLE BATTLE: no stuck 3P PAUSE** (Dan's video, 11 Dec): with a pad in the 4P seat on the starter's side (e.g. pad 1 as 1P and pad 3 as 4P against pad 2), the game paused as the round began and nothing could carry on. Fighters 0 and 1 also pause from their tagged-out partner's pad, and the 4P seat's pad was read as a fourth game slot the game doesn't have, whose memory looked like a Start press. That pad's Start now reaches the pause through slot 2 on the frame it is pressed, as 2X DRAMATIC's pad 4 does; every pad still pauses with its own Start and its pause says its own number.

## 0.336.0
### For players
- **2XVARIABLE BATTLE** (new, EX. MODE MENU's third tile; EX. SETTING > EX. MODES > EXTRA MODES; Dan, 10 Dec): VARIABLE BATTLE's ladder, both of its sets (Cross, and L+R held on Cross; their first stages drawn at random as on the PSP, the bosses fixed), where **every opponent brings a partner** and tags in and out as yours does. One enemy is on screen at a time; the side loses when both of its fighters are out, as in Variable. The partners are always the same: Ryu and Ken, Akuma and Evil Ryu, Charlie and Guile, Chun-Li and Gen, Juni and Juli, Cammy and Ingrid, Guy and Maki, Sodom and Rolento, Cody and Eagle, Sagat and Adon, M.Bison and Vega, Balrog and Birdie, Sakura and Karin, Zangief and R.Mika, E.Honda and T.Hawk, Dhalsim and Rose, Dee Jay and Blanka, Yun and Fei Long (both ways round); Dan brings Sakura, Shin Akuma Evil Ryu and Final M.Bison Vega.
- The **VS screen shows all four** profiles. With HEALTH BARS MULTI or MULTI NARROW the HUD shows both bars of each pair (the standby fighter's too); a fighter's bar never refills while it waits. The enemy's main bar follows whichever enemy is on screen.
- **The computer tags**: the game's own AI never calls its partner (it has no such step), so the mode adds one rule: an enemy standing free in neutral, facing its opponent, at least about 8 seconds after the last tag, with its partner waiting and not knocked out, may call the partner in with the game's own tag-in; more likely the lower its health is than its partner's. The roll uses the game's random numbers, so a replay is the same.
- Players: alone, the controls are exactly VARIABLE BATTLE's; with pad 2 joined on the select screen, pad 1 plays the first character and pad 2 the partner.
- **Partners by stage** (Dan, 10 Dec): the boss stages bring their own: Cross ladder 6 Akuma + Evil Ryu, 7 Balrog + Birdie, 8 Vega + Juni, 9 Sagat + Adon, 10 M.Bison + Vega; L+R ladder 4 Akuma + Gen, 5 Balrog + Birdie, 6 Vega + Juni, 7 Sagat + Adon, 8 Evil Ryu + Ken, 9 M.Bison + Juli, 10 Shin Akuma + Evil Ryu. On stages 1 - 9 a partner already seen on the enemy side that run gives way to the first unseen one of a fixed list (Juli, Juni, Rose, Karin, Maki, Gen, Ken, Ryu...), so a run's pairs never repeat and never come at random.
- **Both enemies on screen at the round's start**, the partner then leaving the stage with yours, as VARIABLE's pair does.
- **Health bars on a tag**: a bar that changes fighter shows its true health at once (both sides, main and partner bars); a hit on the fighter on screen shows its red damage as usual, the players' side too (VARIABLE's own keeps it off).
- **EX. MODE MENU tiles, a colour each** (Dan, 10 Dec): 2X DRAMATIC BATTLE purple, FREE BATTLE+ blue, 2XVARIABLE BATTLE crimson, in every language; FREE BATTLE MODE+'s own two tiles have their EX. MODE MENU tile's colours.
- **FREE BATTLE+ 2XVARIABLE BATTLE** (Dan, 10 Dec): FREE BATTLE MODE+ has a second tile, 2XVARIABLE BATTLE, under 2X DRAMATIC BATTLE. The same SIDE SELECT, four boxes, pads and fourth fighter as FREE BATTLE+'s 2X DRAMATIC BATTLE; the match is FREE BATTLE's VARIABLE with 2XVARIABLE's rules: a tag pair a side, both on screen at the round's start, one then leaving. Its SIDE SELECT goes by pairs (Dan, 10 Dec): the pad that started has 1P and 2P, 2P moving with it; the next pad to press Start has 3P and 4P, 4P moving with it; the third pad to press Start takes over 3P (the second pair's person moving to 4P, where it was), its box snapping back to the middle with GO! to pick a side, and a fourth pad does the same with 2P. Once two people are on one side, the boxes nobody has joined jump across to the other (2X DRAMATIC BATTLE's SIDE SELECT too). A pair there is all people or all computer: a box of a person's pair shows that person's pad (or JOIN, for another pad to take it), and COM only on a side nobody is on. FREE BATTLE+'s 2X DRAMATIC BATTLE seats the same way: the second pad to press Start has 3P, with 4P going along, then 2P and 4P for further pads; each person still plays one fighter there. A person alone on a side chooses and plays both of its fighters (whichever is in, tagging as in VARIABLE BATTLE), and both its boxes show their pad; two people on a side each play their own; a side nobody joined is the computer's and tags by the computer's rule. One match, then FREE BATTLE's own after-match menu.
- **EX. FIGHTERS 1P - 4P in the 2X modes** (2X DRAMATIC BATTLE, 2XVARIABLE BATTLE, FREE BATTLE+'s 2-on-2; Dan, 10 Dec): each row acts on its slot: 1P player 1's fighter, 2P the players' second (pad 2 when joined), 3P the first enemy, 4P the second. Before, 2X DRAMATIC's 2P and 3P went by DRAMATIC's line-up (2P the first enemy) and 2XVARIABLE's 4P did nothing. A pair has one super meter: it follows the SUPER row of the one on screen (2X DRAMATIC: the first slot's), or its partner's when that row is NORMAL.
- **INGRID's specials in her own colours** as the fourth fighter (4 x Ingrid: one Ingrid's fire was green): her effect palette lines are loaded with the rest.
- The ending says **2X VARIABLE BATTLE COMPLETE** (Dan, 10 Dec), styled as 2X DRAMATIC BATTLE's, and each clear's score is written to saves/2x_scores.txt as 2X DRAMATIC's are. ITALIANO: 2X VARIABILE.
- The EX. MODE MENU's cursor moves once per press of up / down (it skipped while held).
- **INGRID as the fourth fighter** (2XVARIABLE's Cammy and Ingrid, FREE BATTLE+'s fourth box, 2X DRAMATIC): her data is larger than the fourth fighter's room was, and ran over into other data, so the fight could freeze before round 1 (Dan, 10 Dec). The room is now 4 MB, in the memory past the PSP's 32 MB: every character fits, with plenty to spare for modded ones.

### Technical
- src/extensions/twovar.c (new, feature EXTRA_MODES, `twovar_` prefix): the mode's rules, on only while it was chosen and GAME +0x72 is VARIABLE (15). The partner table (`PARTNERS[]`); the enemy pair is fighters 2 and 3 linked by +1168, fighter 3 loaded by twox.c's fourth-fighter code (own heap, palette line, voices, VS fourth portrait) and put on standby as Variable's partner (state 1/9/2/0, x -768, +270, +373); each round re-standbys it. Targets (+92) go to the other side's fighter on stage; hit sides and both-down follow the pair.
- Hooks (all return at once unless the mode is on): step_choosers.c next_move_a (0x08859E80, `twovar_standing`, the CPU tag through partner_call_in 0x08862164 and game_random 0x08821368); state.c knockback_fall_start (0x088613C8, `twovar_coming_in`) and partner_or_2210 (0x08861300, `twovar_takes_over`) keep the computer pair computer-played.
- twox.c: the fourth fighter shared (`fourth_on` = 2X DRAMATIC or 2XVARIABLE), `twox_fourth_reset`, partner index both ways for Variable's pairs, the ending's mode name. health_bars.c: layout 3's enemy bar from `twovar_enemy_lead` (extensions_off.c stand-ins). exmodemenu.c: third tile, texture 256 high, fresh presses.
- twox.c: the fourth fighter's heap 4 MB (0x400000, was the game's 0x170C00; INGRID's pl29_u.pac keeps 0x17A340); an entry that would not fit is not loaded (`fourth_full`, fighter 3 stays a copy of fighter 2) instead of running past the heap.
- New strings (pictures.txt, italiano.txt): two_x_variable, two_x_variable_1, two_x_variable_2 (the ending name can take records.two_x_variable_battle, as 2X DRAMATIC's, none written yet).

## 0.335.1
### For players
- **2X DRAMATIC BATTLE in SCREEN SIZE NORMAL: the WALLPAPER border no longer turns to noise** once the fight starts (Dan, 10 Dec). The fourth fighter's colours went into the palette lines that hold the wallpaper's colours, so the border stayed broken until the wallpaper was chosen again in OPTIONS.
- **FREE BATTLE+ SIDE SELECT: the see-through overlay stays inside the 4:3 picture** in NORMAL and WIDE, never over the wallpaper beside it; in WIDE NATIVE it still covers the whole 16:9 screen (Dan, 10 Dec). Each box now shows **the pad's bubble at the top and its word under it** (JOIN, GO!, the Cross button, OK, COM), the box's label still at the bottom (they were the other way round).
- **PAD ICONS on the Dramatic kinds' select** (Free Battle DRAMATIC, R.DRAMATIC, FREE BATTLE+): the bubble under a box sits one line lower, a little clear of the box's underline (Dan, 10 Dec).

### Technical
- twox.c: FOURTH_PALETTE is 0x78 (lines 0x78 - 0x7F), was 80 (0x50): lines 0x50 - 0x5F are the wallpaper's 256 colours (select_portrait_colours 0x088155C0, gfx/textures.c), loaded only when one is chosen. 0x78 - 0x7F were empty in palette RAM and in no texture record's palette in 38 fight / stage runs and on the select and VS screens (probe of 10 Dec); still below 0x80 for FADE_BY_SLOT.
- freeplus.c side_select_draw: the panel, banner and foot band span x 0 - 384 (SS_PICTURE_W) in NORMAL and WIDE, -48 - 432 in WIDE NATIVE (rt_widescreen); the pad's bubble at the box's top (WORD_UP), its word in the middle (WORD_DOWN).

## 0.335.0
### For players
- **PAD ICONS** (EX. DISPLAY, was MODE MENU ICONS; on by default, Dan 9 Dec): on the select screens, the small numbered bubble of the pad that has to choose sits just left of the choice it is making, and moves on as each choice is made. It is still, not blinking, and never on the character grid. Only on the selects with boxes and highlighted rows (Survival, Free Battle, Training, World Tour, EDIT MODE), in NORMAL and WIDE NATIVE alike: TYPE (ALPHA SELECT), MODE, ISM (or MANUAL / AUTO), TEAM BATTLE's GAUGE RESET, Free Battle's difficulty (before DIFF), SPEED and the stage, each 3 - 4 pixels clear of its highlight. On the same selects a bubble sits centred **under each player's box** (the portrait of the character that player chooses; in TEAM BATTLE under its column of team-size pictures): the starter's always, another player's only once a pad has joined it (also while it says WAIT), never a computer's and never while it says JOIN (Dan, 10 Dec). Not on the Arcade-style select (Arcade, Dramatic, Variable, Final Battle and the like), which has its own arrows. An a3mx.cfg from before keeps its old MODE MENU ICONS setting for it.
- The **MODE MENU and EX. MODE MENU no longer show the pad bubbles.** The SMOOTH / ORIGINAL frame timing badge on the MODE MENU bar is always shown now (it was part of MODE MENU ICONS).
- **PLAYER CONFIG**: a first row of the eight pads' bubbles, those plugged in lit and the others dimmed (the cursor doesn't go to it). On CONTROLS, **whichever pad presses Cross or START opens its own P1 - P8 CONFIG page.**
- **The pause title says the number of the pad that paused**: PLAYER CONFIG's PREVIEW played by pad 3 pauses as 3P PAUSE (it said 1P PAUSE, while editing and saving P3 CONFIG correctly). The same for a pad playing another side's slot (pad 2 on 1P's side says 2P PAUSE), and 2X's pad 4 still says 4P PAUSE.
- **TEAM BATTLE: the blinking JOIN (and WAIT) on 2P's box is drawn straight over the game's box**, without the empty grey box under it that hid the team-size picture (Dan, 10 Dec).
- **Arcade: another pad's Start in the fight brings in HERE COMES A NEW CHALLENGER** (Dan, 10 Dec). It only paused the game (pad 2 starting Arcade: pad 1's Start said 2P PAUSE, pad 3's 3P PAUSE). Now any plugged-in pad that plays no fighter comes in as the challenger on the computer's side and plays it (pad 3 - 8 too, until a mode is chosen again); the player's own Start still pauses.
- **PAD ICONS on the Dramatic kinds' taller boxes** (Free Battle DRAMATIC, R.DRAMATIC and FREE BATTLE+'s 2X DRAMATIC select; also a joined box still saying WAIT): the bubble under the box sits 4 lower, clear of the box's frame (it overlapped it; Dan, 10 Dec).
- **FREE BATTLE+ SIDE SELECT** (Dan, 10 Dec): the see-through panel is **dark blue on the left (SIDE 1P) and dark red on the right (SIDE 2P)**, split down the middle of the column of boxes; the boxes are closer together (34 apart, was 42) and start just under the SIDE 1P / SIDE 2P headings; the grey left / right arrows are bigger (4 x 7, were 3 x 5); and each box shows, between its word and its label, the bubble of the pad in it (with PAD ICONS).
- **FREE BATTLE+: the boxes are seats filled in the order pads join** (Dan, 10 Dec): whoever started the mode, any of pads 1 - 8, has 1P (2P when it started on the 2P side); the next pad to press Start, whichever it is, has the next free seat, and so on. A free seat says JOIN while there are that many plugged-in pads still to join, COM after that, and has no bubble. The fight's buttons, the bubbles, the pause title and P<n> CONFIG all go by the pad in the seat (pad 3 starting, then pad 5: 1P is pad 3, 2P pad 5, who pauses as 5P PAUSE). Pad 1 starting and pad 2 joining is as before. Joining late and taking over a computer fighter with Start in the fight take the next free seat too. Before, box n was pad n's. Also: a free box no longer shows the starter's bubble under it on the select (it did when pad 1 went to SIDE 2P).
- **MODE MENU SHORTCUT** (EX. GAME) is **OFF, P1 ONLY or ALL PLAYERS** (Dan, 9 Dec): with ALL PLAYERS any pad's SELECT + START goes back to the MODE MENU; P1 ONLY (the default, and what ON was) is pad 1's alone. F2 works with either. ITALIANO: NO / SOLO P1 / TUTTI.

### Technical
- ext_features.h: FEAT_MODE_MENU_ICONS is FEAT_PAD_ICONS (`--features pad_icons`, a3mx.cfg `pad_icons`; `mode_menu_icons` still read). padicons.c: bubbles asked for each frame (`padicons_bubble` big, `padicons_mark` small with PAD ICONS, `padicons_row` PLAYER CONFIG's eight, dimmed by vertex colour), the badge with any extension. The Survival-style select's marks come from each box's state and choose step at the game's own text places (BOX_PLACES), the pad from `hooks_box_decider` (the box driver's slot, the Dramatic kinds' and FREE BATTLE+'s own). anthology_select.c: `anthology_bselect_type_choosing`, `anthology_bselect_guard_row`.
- padicons.c: GAUGE RESET's mark (state 5, its value's place by +441, as box_team draws it); `box_marks`, the bubble under each box, its place from the game's display tasks: battle_display.c wraps the portrait's run (0x088A781C, which 0), TEAM's column (0x088A7A4C, the lowest drawn) and the Dramatic kinds' portrait (0x088A8174) with `padicons_portrait` / `padicons_member` / `padicons_dportrait` (a task's x is its box's centre, 240 - y its middle), and selectscreen.c's `selectscreen_box_place` for a joined box with no portrait in it yet (WAIT). selectscreen.c `box_xy`: no box of ours under TEAM's word. Found while there: TEAM BATTLE's team-size choice (the 1 / 2 / 3 pictures) is the box's state 0 (the game's own code, not decompiled yet), separate from GAUGE RESET (state 5); it has no bubble (Dan's list).
- hooks.c `arcade_challenger` / `arcade_fight_cpu_side`: in an Arcade fight (mode 0) against the computer only the player's fighter runs the pause check (`hooks_pause`), so Start on the computer's side's slot reaches the game's challenger check (0x08834604, 0x08833C8C, 0x08833DDC); a plugged-in pad that feeds no fighter's slot and presses Start is put in that slot (`hooks_slot_host`, cleared by `hooks_mode_chosen`).
- hooks.c `hooks_pause_pad` and preview.c `preview_player_pad`: translations.c's pause title takes the pausing pad's number (was 2X's 4P only). exsetting.c: PLAYER CONFIG draws four rows (PL_PADS_ROW), the cursor on the last three. main.c: SELECT + START per pad with ALL PLAYERS (rt_feature_setting[FEAT_QUITKEY] 2, a3mx.cfg `mode_menu_shortcut=ALL`).
- freeplus.c: SIDE SELECT's seats (`seat[]`, the host pad in each; `freeplus_seat_host`, which hooks.c's `hooks_slot_host` and `hooks_pad_host_buttons` follow while FREE BATTLE+ is on; a free seat is fed by a pad in no seat, as before); `free_start` / `take_seat` for Start from any of the eight pads; `freeplus_box_joined` for padicons' `box_played`. The panel's colour reads with red in the high byte (it was symmetrical grey: the ABGR note was wrong). padicons.c: DBOX_HALF (15) for `padicons_dportrait` and for a WAIT box on the Dramatic kinds. hooks.c `hooks_host_plugged`; `--pads` (tests) now also counts as plugged in for joining.
- New strings (italiano.txt): pad_icons, the_choosing_pad_s_bubble_by, each_choice_on_select_screens, each_pad_s_buttons_the_pad_that, presses_cross_gets_its_own_page, p1_only, all_players.

## 0.334.1
### For players
- No change in the game.

### Technical
- Builds again: 0.334.0's src/platform/disc_image.c (the .iso / .chd reader) was picked up by the game's src/platform/*.c glob, and the game target has no libchdr, so every build stopped at 'libchdr/chd.h' file not found (CI's ci preset and the no-extensions build too). The game's list now leaves it out; the launcher and a3mx-chd still build it with libchdr, as before. The game never reads a disc image (it reads work/iso/).

## 0.334.0
### For players
- **Your disc can be a .chd** (GitHub issue 28; Dan, 9 Dec): MAME's compressed disc images, as PPSSPP and PCSX2 read them, work everywhere an ISO does: in `imports/psp/` (and `A3MX_IMPORTS_DIR`'s), with `--iso`, and in the launcher's **PSP ISO** field and **Browse...**, whose disc check shows the flag as for an ISO. The same for the Street Fighter Alpha Anthology disc (`imports/ps2/`, `--anthology-iso`, the **PS2 ISO** field). A .chd gives exactly the bytes of the ISO it was made from (Dan's US, Japanese and European PSP CHDs and his Anthology CHD, a createcd one, give exactly their ISOs' bytes), so what is extracted, the asset pack and the game are the same either way. Any chdman codecs (zstd, lzma, zlib, huff, flac); made with `createdvd`, or `createcd` from the ISO. A CHD that needs a parent CHD is not read.

### Technical
- third_party/libchdr (new, vendored at 72db197, BSD-3-Clause; with its decoders: LZMA SDK public domain, miniz MIT, zstd BSD, dr_flac public domain / MIT-0), built by cmake/libchdr.cmake from a fixed list of files (nothing fetched, no assembly). docs/DEPENDENCIES.md, ACKNOWLEDGMENTS.md, tools/data/pins.json.
- src/platform/disc_image.c (new): an .iso or a .chd as the disc's data (2048-byte sectors from 0, the ISO's size); a CD CHD gives its first track's data from each frame (MODE1, MODE1_RAW, MODE2_FORM1, MODE2_RAW). Told apart by the first bytes, not the name. Never linked into the game.
- tools/a3mx_chd.c (new, a3mx-chd: info / serve / extract), built by every preset and alone by the new chd preset (build-chd/). tools/disc_image.py (new): `open_disc()`, a file object over either kind (a .chd through `a3mx-chd serve`, as Python has no zstd before 3.14 and no FLAC); builds a3mx-chd when none is there. tools/build.py builds it first when a .chd is given or in imports/.
- tools/extract_assets.py, tools/anthology.py (and so anthology_hawk / hud / numbers / d06), tools/build.py's same-disc check: read through `open_disc()`, and look for *.chd beside *.iso. The ISO SHA-1 they print and keep in work/disc.json is of the data, so a CHD of the known dump matches it.
- src/launcher/disc_check.cpp reads through disc_image.c (and hashes the data for the exact-dump check); launcher.cpp scans imports/psp/ for *.chd too and Browse... offers .chd (the two tooltips in italiano.txt).
- docs/BUILDING.md: "Your disc image: .iso or .chd".

## 0.333.0
### For players
- **FREE BATTLE+, a new tile on the EX. MODE MENU** (Dan), to the right of 2X DRAMATIC BATTLE (EX. SETTING > EX. MODES > EXTRA MODES ON): free battles for up to four pads on one PC. It opens FREE BATTLE MODE+, which for now has one tile, **2X DRAMATIC BATTLE**, and EXIT: one match of two against two, all four fighting at once, on 2X DRAMATIC BATTLE's rules and with the HEALTH BARS setting of EX. MODES.
- Its select screen has **four boxes**: 1P and 2P on one side, 3P and 4P on the other, under **SIDE 1P** and **SIDE 2P**, each one line over its two boxes (in place of PLAYER and ENEMY with 1P and 2P under them; the title says FREE BATTLE MODE+), 4P's in a yellow square with its label in the game's own letters. Where 3P's and 4P's cursors are on the same character 4P's label moves to the bottom or the top, and with all four on one character the label says **ALL**, in a dark grey outline. On this screen 3P's letters have an outline of its square's darkest green and 4P's of its darkest yellow, as 1P's and 2P's have their red and blue. The screen opens with **SIDE SELECT** (Dan, 9 Dec), a dark grey see-through panel over the whole screen (at any SCREEN SIZE) with BUTTON CONFIG's banner behind the title, SIDE 1P and SIDE 2P over the sides, the help in one line in a band at the bottom (the game's left, right, Cross and Circle symbols), and each pad's box down the middle: the select screen's own boxes, drawn by the game's own routine on the same pixel lines as at the top (they are not at the top while SIDE SELECT is up). A square whose pad is plugged in says **JOIN** (on and off): Start joins, with the confirm sound. In the middle a square says **GO!**; left and right move it to SIDE 1P or SIDE 2P (two a side at most), where it shows the game's own Cross button (BUTTON CONFIG's symbol): Cross locks it there (OK, the confirm sound) and Circle unlocks it (the cancel sound). The help shows the game's Cross and Circle symbols. JOIN, GO!, OK and ALL are the same in every language. A moment after every pad that joined has locked, the box closes and **everyone chooses at once**, each pad with its own cursor: its character, then the computer's on its side if it has one to choose for, then the ISMs and the other options. It is always two against two: a box nobody joined is the computer's, and its character is chosen by the person on its side, or by 1P if there is none, as FREE BATTLE has it. A pad that missed SIDE SELECT, or was plugged in after it, can **still join**: its box says JOIN until its character is chosen, and Start takes it. Leaving for the MODE MENU from SIDE SELECT (SELECT + START, F2) left the box on the menu: fixed.
- **Joining with Start plays the confirm sound** on every select screen that has JOIN (Dan, 9 Dec).
- In the fight each fighter is played by the pad that has its box, pad 4 with P4 CONFIG's buttons. A pad that didn't join can still take its box's fighter by pressing Start in the fight if its PRIORITY (EX. GAME) is PLAYER.
- Each EX. MODE MENU tile now has its own description (the second tile showed the first's).
- **Fixed: leaving with F2 or SELECT + START from a VS screen while it loaded could crash the game** on Direct3D 12 and Vulkan ("Failed to map buffer pool", 0x887A0006: Dan, 9 Dec), in 2X DRAMATIC BATTLE as in FREE BATTLE+, since 0.313.0.

### Technical
- extensions/freeplus.c: SIDE SELECT (`siding`, `pads_step`, `sides_settled`, `side_select_draw`) is written for up to eight pads (`ss_pads`, `ss_a_side`; Dan: TEAM BATTLE's eight and VARIABLE's six will use it), its title and sides' names lifted from font 2 and its help from font 1 into our texture in the language (new strings in [free_battle_plus]); `freeplus_select_turn` gives every pad that is in a cursor at once; the select screen's title and PLAYER / ENEMY are replaced in `freeplus_title_text`. The pads' boxes are the boxes' markers, their draw state noted in place of the game's draw (`ss_note`, from `freeplus_picture`, which now returns 1 to skip the draw) and drawn by the game's cell drawer 0x08810D84 at the pad's place on our layer (`ss_box`), rows a multiple of 14 units from the game's own so the 224 to 272 scaling lands on the same lines; the button symbols are font 5's (`font5_texel`); `late_joins`; hooks.c `hooks_join_sound`, played from the text pass.
- platform/gpu_timer_sdlgpu.c: a frame's timer slot is no longer taken over while the frame it holds is still with the GPU (its fence not signalled); frames go untimed until it is done. A load off screen sends its frames at full speed (about 200 in a few milliseconds from a VS screen), the slots' queries were written again before the earlier frames ran, and the device was lost.
- extensions/freeplus.c (new, feature EXTRA_MODES): the tile's mode is FREE BATTLE (16) with its flag on. FREE BATTLE MODE+ is the game's FREE BATTLE MODE menu with item 1's piece showing our tile (tiles_make, texture page 0x34; `freeplus_quit`, from quitkey.c, takes the page out before F2 has the game free its pages: with our texture in the list the next screen crashed), items 2 - 5 out of sight, the cursor kept to item 1 and EXIT, and the title's + drawn as a quad (font 2 has none). Item 1 starts FREE BATTLE's DRAMATIC kind (line-up 3) with `freeplus_two_on_two()`.
- The select screen: the fourth box's five display tasks (kind 0x47) are made beside the game's three boxes' and its cursor run after theirs; `free_battle_turn` (in its place: the four characters first, then each box's rows, then the closing rows), `expected_done`, `box_on_right` and `colours_differ` take the fourth box in. Who has which box is the mode's own (`owner[box]`, `state[pad]`: OUT, SIDE, IN): the cursors' buttons (0x088A507C / 0x088A5100, wrapped) are the box's driver's, the frames' and markers' pictures and palette lines follow the label each frame, and 4P's are 3P's on palette line 44 (empty on this screen; 3P's line with its greens made yellows, so the glow is the same). The labels are part of the pictures (white letters in a dark outline, inside the white frame), and a picture is cached by its palette line, so a line of our own (44 - 50) gives a copy we write the label into before it is drawn (`freeplus_picture`, from 0x0880E150's hook in wt_boss_view.c): 4P in the game's letters in the middle, at the bottom or at the top, and each pad's thinner label in its quarter. `fighters_pads` (0x08820DE8) is wrapped: it gives every fighter its pad slot by the line-up each frame (the fourth none), where this screen needs the labels'.
- extensions/twox.c is the template for two against two: `twox_on()` is true for 2X's ladder and for FREE BATTLE+; `ladder()` keeps R.DRAMATIC's ladder and DRAMATIC's ending to 2X; `twox_fourth_is(character, ISM, colour)` gives the fourth fighter its box's choice (2X: the ladder's second enemy with fighter 2's ISM and colour, as before). The fourth shares fighter 2's palette slot only with the same character and colour.
- hooks.c: `hooks_join_kind()` is none in FREE BATTLE+ (its own joining); `apply_local_players` asks `freeplus_fighter_pad`; pads 1 - 3 on fighters 0 - 2 go through `give_to`, pad 4 on any fighter and any pad on fighter 3 are read in place (`hooks_direct_pad`, playercfg.c: the pad's word and config put in for the read, as 2X's fighter 3 under pad 4). Pad 4's pause works for whichever fighter it plays.
- exmodemenu.c: tiles have a place (column, row) and the cursor moves between columns; `exmodemenu_description_key` for translations_menu.c. tiles.c: a + in the tiles' font (tools/data/limits.txt). New strings: `mode_menu.free_battle_plus_1/2`, `mode_menu_tiles.free_battle_plus` (pictures.txt, italiano.txt). Core: wraps only (select/battle_select.c, select/battle_display.c, task/fight_round.c, task/fight.c, object/lists.c, fighter/palettes.c); every hook returns at once outside FREE BATTLE+, so the game's modes and 2X run as before.
- docs/PLAYERS.md: the new mode's row, 3P / 4P PRIORITY and the 4P fighter rows.

## 0.332.1
### For players
- MODE MENU: the pad that chooses a mode now really plays PLAYER SIDE. In 0.332.0 the choice was never noticed, so pad 1 always played it.
- MODE MENU ICONS: the eight bubbles are in two rows of four (1 - 4 above 5 - 8). Eight in a row covered the M of MODE.

### Technical
- hooks.c menu_pads: the confirm is read through the game's button masks (game_bits): the pads are still PSP bits there, so the game's 0x8080 never matched. padicons.c: ROW_STEP 11, four a row.

## 0.332.0
### For players
- Eight pads (Dan, 9 Dec). The game now reads up to eight controllers. The launcher's Inputs tab has players 1 to 8 (two rows of four), and an inputs.cfg from before has players 5 to 8 set to None. OPTION MODE > PLAYER CONFIG > CONTROLS has P1 CONFIG to P8 CONFIG, one page per pad (CONFIG. P5 - P8 in ITALIANO).
- MODE MENU: any pad, 1 to 8, can press Start, move the cursor, choose a mode and go to the EX. MODE MENU page. The pad that chooses plays GAME OPTION's PLAYER SIDE. The game's other player slots go to the other pads, lowest number first, skipping that pad (the 2X DRAMATIC BATTLE fourth fighter goes to the next pad). With PLAYER SIDE 1P, pad 8 choosing Arcade plays 1P and pad 1 is 2P. When pad 1 chooses, nothing changes. Before, only pads 1 and 2 had the menu, and pad 2 choosing played the side opposite PLAYER SIDE.
- Each pad keeps its own buttons on whichever side it plays: P1 CONFIG is pad 1's on PLAYER SIDE 2P too (before, pad 1 used P2 CONFIG there). The pause menu's BUTTON CONFIG edits the pausing pad's own CONFIG.
- MODE MENU ICONS: the pad bubbles are smaller (9 across, from 13) so all eight fit in one row where four were. 5 is orange, 6 purple, 7 pink and 8 silver; 1 to 4 keep red, blue, green and yellow. PLAYER CONFIG's pages and the launcher show the same eight colours at the old size.

### Technical
- host.h HOST_PADS 8: host_sdl.c opens eight gamepads, rt_pad_buttons[8], controls.h CONTROLS_PLAYERS 8 (inputs.cfg [player5] - [player8]), scripted input p1: - p8:, recordings write eight pads only when pads 5 - 8 have a button (older recordings read as before).
- hooks.c: hooks_slot_host follows the starter (the pad that confirmed on the MODE MENU, hooks_mode_chosen) instead of always pad 1; on the MODE MENU every pad's buttons go to PLAYER SIDE's slot (menu_pads; the running state and the Press Start screen mark the frames). The pause's config swap for 2X's pad 4 is now general (pause_cfg). playercfg.c puts each slot's pad config in its place for the fighter's pad read only, so the saved configs never move. a3mx.cfg has [p5 config] - [p8 config] and l2_p5 - r2_p8.
- padicon_art.h: padicon_small (12 x 12) and the colours for 5 - 8; padicons.c draws the small ones on the MODE MENU bar (texture 128 x 48).

## 0.331.1
### For players
- No change in the game.

### Technical
- CI fixed: the build without the extensions (cmake -DA3MX_EXTENSIONS=OFF, built by every CI run on Windows, Linux and macOS) did not link since 2X DRAMATIC BATTLE's calls went into core code directly (twox_on, twox_hud_*, twox_bars_*, twox_effect_bank, twox_fourth_*, twox_next_stage). src/platform/extensions_off.c now gives them the game's own answers (no 2X fight), as it does for the other extensions.
- The nightly is asked for at 01:17 UTC (01:17 London in winter, 02:17 in summer) instead of 02:47 UTC. GitHub starts a scheduled run late when it is busy (lately by 2 to 13 hours, and 3 Dec not at all); the workflow can't change that, so the comments and docs/BUILDING.md now say so.
- GitHub Actions moved off Node.js 20 (deprecated, forced onto Node.js 24 with a warning): actions/checkout v7.0.1, actions/setup-python v7.1.0, actions/cache v6.1.0, actions/upload-artifact v7.0.2, actions/download-artifact v8.0.2, all on Node.js 24 and still pinned to commit SHAs. Their inputs as used here are unchanged.

## 0.331.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.90% of the code the game runs is plain C (12,964 / 13,955), unchanged; 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers that read a caller's s-register take it as an argument (argpass.py, as in 0.297.0, now over the newer liveness live10.pkl): voice_pitch_update (s2) and send_block (s3, s4; its last call now runs at the original's return address with run_at). Their users (voices_update_rest, music_stream_thread) are still register-level, so the count does not move. Snapshots of both users equal build-ref's. argpass's 64 refusals are kept as they were (the helper writes the register, a callee may change it, or a register is set for the caller); the 84 routines listed as "sN read before it is set: an input" are PSP entry points whose callers hand them that register, not static helpers, and stay as they are.

## 0.330.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.90% of the code the game runs is plain C (12,964 / 13,955, from 92.88%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- By hand, from the leftovers' "other" kind: fighter_next_frame and hit_set_575 no longer set and restore s0 / s1 or bump sp around their calls (2 routines). Each one's snapshot equals build-ref's. Tried and put back: fighter_walk_step (memory differed in one case), hit_effect_step (its comment says the steps may read s0 / s1) and substep_then_wrap_96 (not checkable: snapshot stops in case 0).

## 0.329.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.88% of the code the game runs is plain C (12,962 / 13,955, from 92.87%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- By hand, from the leftovers' "other" kind: call_3df50_0 (its frame only kept the return address) and step_76d8_then_frame (only an sp bump) drop their frames (2 routines). Each one's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves. Tried and put back: call_cbf44 (1 register differed), record_setup_from_tables (not checkable: stack overflow on build-ref too), and stage_palette_slots, fighters_palettes, fighter_palettes: these fail the snapshot on build-ref already (they return with ra still set to their last call's return address, which the original puts back), and the run_at form would fix that; a change in behaviour against build-ref, so left for a decision.

## 0.328.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.87% of the code the game runs is plain C (12,960 / 13,955, from 92.82%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- By hand, from the leftovers' "other" kind: fighter_stand_or_step, flash_white, net_state_12, link_send_a, link_send_b, name_rows and reset_then_palette_08A03C00 lose the frame (and s0 kept) that only stood around their calls, which now run at the original's return addresses (7 routines). Each one's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves. call_089E141C was tried and put back: its callee writes in the caller's frame (the snapshot showed ra differing), which frm.pkl had not caught.

## 0.327.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.82% of the code the game runs is plain C (12,953 / 13,955, from 92.79%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, tenth batch: ride_owner_at (two copies; the owner a local instead of s1) and grab_start (the fighter and its partner locals instead of s0 / s1) drop their frames and call with the original's return addresses (4 routines). Each user's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves.

## 0.326.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.79% of the code the game runs is plain C (12,949 / 13,955, from 92.78%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, ninth batch: draw_three_aea8_at keeps the fighter and its sheet in locals instead of s0 - s2 and calls with the original's return addresses (2 routines). Each user's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves.

## 0.325.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.78% of the code the game runs is plain C (12,947 / 13,955, from 92.76%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, eighth batch: super_430 drops its frame and saved s0 / s1 (its answer, 1 after the start, a local rather than s1) and calls with the original's return addresses (2 routines). Each user's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves. by_119_two_calls_handler_at was tried and put back: one user differed in 1 register.

## 0.324.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.76% of the code the game runs is plain C (12,945 / 13,955, from 92.72%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, seventh batch: by_119_handler_1424_at, next_c074_a5dc and next_bf60_c074_a5dc (two copies each, object/screen_pieces.c and task/ending.c) keep the object and its partner in locals instead of s0 / s1 and call with the original's return addresses (6 routines). Each user's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves. e1ec_then_a754 stays: 0x0883A754 may leave s1 changed, which only its frame puts back.

## 0.323.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.72% of the code the game runs is plain C (12,939 / 13,955, from 92.65%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, sixth batch: jump_attack_run (three copies) and special_chain_run (two copies) take the fighter from a0 instead of a frame that kept s0, and start_dash8 / start_696_543_21 lose their enter / leave frame; calls with run_at1 at the original's return addresses (9 routines). Each user's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves.

## 0.322.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.65% of the code the game runs is plain C (12,930 / 13,955, from 92.59%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, fifth batch: knockdown, crouch_or_tick (three copies), end_release (two copies) and start_22_or_end (two copies) drop the frame that only kept the return address and call with run_at1 / run_at2 at the original's return addresses (9 routines). Each user's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves.

## 0.321.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.59% of the code the game runs is plain C (12,921 / 13,955, from 92.55%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, fourth batch: step_4_show_by_player_at (two copies; the player's record a local), up_16ec_by_flag (the move_starts copy, as the effect_steps copy already was), step_with_second and hit_check_box (enter3 / leave3 gone) drop their frames and saved registers and call with the original's return addresses (5 routines). Each user's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves. menu_item_select was tried and put back: its snapshot failed on memory in one case.

## 0.320.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.55% of the code the game runs is plain C (12,916 / 13,955, from 92.49%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, third batch: move_2b_or_2f (seven copies) with state1_move_2b and step7_move_2b keep the fighter in a local and call with the original's return addresses (run_at); the frame and saved s0 go (9 routines). Their callees read no s-register and work in no caller's frame. Each user's snapshot counts equal build-ref's except the stack below sp the dropped frame leaves. step_7_by_192_at was tried and put back: one copy differed in 1 register, and one could not be checked (stack overflow on build-ref too).

## 0.319.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.49% of the code the game runs is plain C (12,907 / 13,955, from 92.35%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, second batch: start_with_partner, text_line_step, bottom_text_then_step (two copies), step_while_parent (two copies), setup_falling, screen_step_by_kind, run_character_routine, flag_then_step_by_3 and step_by_4_after_owner_38 drop their frames and saved registers; the calls they make, pointer calls included, have no reader of those registers and no callee working in its caller's frame. Each user's snapshot counts equal build-ref's. arrive_x_then_show and step_or_free were tried and put back: each differed in 1 register.

## 0.318.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.35% of the code the game runs is plain C (12,887 / 13,955, from 92.23%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- Helpers by hand, first batch: draw_until_game_16, animate_then_count_82, slide_kept_x, cpu_first_frame, offset_jittered_copy, queue_record and count_then_make_next (16 routines) keep their values in locals instead of saved registers, and their frames go. None of their callees reads those registers or the caller's frame. Each one's snapshot counts equal build-ref's. effect_setup was tried and put back: its snapshot differed in 2 registers.

## 0.317.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.23% of the code the game runs is plain C (12,871 / 13,955, from 92.19%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- The 0.316.0 reading of t0 - t3 (a callee reads only the t0 - t3 its caller set for that call, no caller reads them after a call returns), now over the liveness with the pointer tables resolved in 0.306.0 - 0.308.0, frees 6 more routines: child_launch_start, child_shot_start, launch_steps, effect_on_parent_frame, move_in_bounds, order_four_sides. Their t-registers become locals and their frames go (calls with the original's return addresses). The snapshot test's IGNORED list has them as the 9 Dec extension, t0 - t3 only.
- Comments of the converted routines (0.316.0 and these) no longer describe the PSP frame they no longer have.

## 0.316.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.19% of the code the game runs is plain C (12,865 / 13,955, from 92.07%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- 16 routines that left t0 - t3 (the PSP ABI's fifth to eighth argument registers) set as scratch are plain C: script_next_175c, follow_parent_piece, grab_check_3bf0_aae8, pick_move_40, home_to_owner, start_triple_3fa8_by_192, dodge_or_jump_back, jump_arc_pick, hop_arc_pick, player_joins, config_green_bar, store_record_slot, panel_pulse_step, cell_glow_set, bar_colours_by_slot, round_colour_pick. The t-registers become locals and the frames that only held the return address go (calls with the original's return addresses, run_at). Nothing reads those t-registers in the original program when calls through pointers whose targets are unknown are read as the ABI has them: a callee reads only the t0 - t3 its caller set for that call, and no caller reads them after a call returns (fifth readable pass live4.py; check6.py).
- The snapshot test's IGNORED list leaves t0 - t3 out of the comparison for 13 of them (the other three leave them as the original does); everything else is compared as before.

## 0.315.0
### For players
- No change in the game.

### Technical
- Readable pass: 92.07% of the code the game runs is plain C (12,849 / 13,955, from 91.92%); 61 more plain C but for a guest stack buffer and 106 kept as the PSP code has them (waits), as before; never reached 268 / 926 as before.
- 22 routines that left v1 (the second result register) set as scratch are plain C: opponents_list, time_text, the soft-float unpack / pack routines and their tails (float_unpack, double_unpack, float_pack, tail_float_pack, tail_float_small_round, tail_float_small_exponent), the sound routines channel_value_get, tail_copy_two_words, tail_f1974, voice_reset, sound_core_stop, channel_steps_get, channel_release_zero_a / _d, and the display / frame-end setters list_material, record_72_set_24, word_8e69c38_flip, three_words_1c48, two_words_1c4c, table_4084_set. Nothing reads that v1 in the original program (no caller after the return, no callee or tail: liveness over the whole program), so the C keeps the value in a local or drops it.
- The snapshot test (snaptest.c) has a named list, IGNORED, of the functions for which a scratch register is not compared, with the reason: v1 for exactly these 22. Everything else (memory, saved registers, v0, f0 and every other register) is compared as strictly as before, and for every other function nothing changes; their "ok" line says "v1 not compared".
- The other 21 routines of the "v1" leftovers also leave t-registers set (t0 - t9) or read one, or call the system: not converted.

## 0.314.0
### For players
- No change in the game.

### Technical
- Readable pass: the 106 routines that wait (a task waiting for frames, a thread waiting on the system, or a step routine entered again later) stay as the PSP code has them, by decision: they keep their PSP frame and / or the caller's return address so every wait, resume and return is the original's. They are listed by address in the new tools/data/kept_waits.txt, with the reason and a kind for each (14 task, 15 thread, 77 step), and tools/progress.py counts them on a line of their own, "kept as the PSP code has them (waits)": 106 / 13,955 (README and docs/ROADMAP.md). Plain C stays 91.92% (12,827 / 13,955).
- No game code changes.

## 0.313.0
### For players
- **The frame log has the GPU's own time on Vulkan, Direct3D 12 and Metal** too ([GitHub issue 24](https://github.com/theweathervane/a3mx/issues/24)), not only on OpenGL: `--perf-log`'s gpu_us column, gpu_ms in `logs/last_run.txt` (the launcher's bug report shows it as "GPU ... ms") and the summary every 600 frames. It is the time the graphics card spends on a frame's drawing, FILTER and the draw into the window, without the wait for vsync. Metal's is built but not yet tried on a Mac. Nothing changes in how the game looks or plays.

### Technical
- platform/gpu_timer_sdlgpu.c: GPU timestamps through the project's SDL patch (the native device and command buffers): Vulkan a timestamp query pool (vkCmdWriteTimestamp, vkGetQueryPoolResults; the queue family's timestampValidBits and the device's timestampPeriod), Direct3D 12 a timestamp query heap resolved into a readback buffer (the queue's GetTimestampFrequency), Metal the command buffers' GPUStartTime / GPUEndTime (gpu_timer_mtl.m, a completed handler). Each command buffer is a pair, from its acquire (ge_sdlgpu.c `cb`) to its submit (`submit`, shader_sdlgpu.c's FILTER submit, the readbacks); a frame's time is what its pairs cover, a shared stretch once, so the CPU's wait for the swapchain between FILTER's command buffer and the present's isn't counted. Read three frames later once the frame's last fence has signalled (SDL_QueryGPUFence): the CPU never waits. Without the patch or timestamps the log says why and gpu_ms stays out, as before.
- vk_min/vulkan.h: the query pool, physical-device properties (VkPhysicalDeviceLimits field for field; size 504 and timestampPeriod at 424 checked against vulkan_core.h) and queue-family declarations. CMakeLists.txt: gpu_timer_mtl.m on Apple.

## 0.312.1
### For players
- The guides name EX. SETTING's pages as the game now shows them: docs/PLAYERS.md's PRIORITY rows are on EX. GAME (not "page 5/5"), the unlocks are EX. UNLOCKS, and the old "Page 4/5, World Tour and EDIT MODE" table is now EX. WORLD TOUR and EX. EDIT MODE, with their FINAL M.BISON and EXTRA ISM EXP rows (BOSS EXP before 0.311.0). ALPHA SELECT, S-ISM SELECT and T.HAWK WALKBACK are said to be OFF by default (from 0.311.0).

### Technical
- Text only, no code changes: docs/PLAYERS.md, BUILDING.md (EX. UNLOCKS for "page 1"), ANTHOLOGY_EXTENSION.md, HYPER_ALPHA.md; cheats_unlocks.c's header comment and tools/anthology_hawk.py's docstring name the pages; italiano.txt's EX. FIGHTERS 1 - 4 comment.

## 0.312.0
### For players
- **New MASH DEFENSE rows** ([GitHub issue 16](https://github.com/theweathervane/a3mx/issues/16)), one for each fighter, 1P to 4P. In the game, a person who presses any button as a hit lands (while the attacker isn't pressing one) takes less damage from it (half on a combo's first hit, then less on later hits) and less stun, and the fighter flashes red. **NORMAL** (the default) keeps that as the game has it. **OFF** stops it for that fighter: every hit does its full damage and there's no red flash. The computer never gets the cut, and Training's own DAMAGE REDUCTION setting still works as before.
- **EX. FIGHTERS is now four pages, one for each fighter** (Dan): EX. FIGHTERS 1 to EX. FIGHTERS 4, each with that fighter's HEALTH, GUARD, SUPER and MASH DEFENSE. DEFAULT puts back only the page on screen.
- The page number in the bottom corner keeps to the screen with two-digit counts (EX. SETTING now has 11 pages: "5/11" was cut off).

### Technical
- core/fighter/hit.c `hit_scale_by_count` (0x08873160, the damage cut) and core/fighter/guard.c `guard_damage_cut` (0x08871ED0, the stun cut) also skip a person's cut when `fight_mash_defense_off(fighter)` says so. Training's forced branch and its random number come first and are unchanged, so with every row NORMAL the game runs exactly as before (parity unaffected).
- cheats_unlocks.c: `rt_cheat_mash[4]` and `fight_mash_defense_off` (rows to fighters as the other fighter cheats: `row_slot`, 4P only while `twox_on()`, never in the network battles); platform/extensions_off.c stub answers 0. settings.c: `p1_mash` - `p4_mash` (NORMAL / OFF) in [cheats and unlocks]. exsetting.c: PG_FIGHTERS1 - PG_FIGHTERS4. menulist.c `menu_page`: the count right-aligned to the old three-letter end (one-digit counts drawn where they were).
- assets/translations/italiano.txt: EX. LOTTATORI 1 - 4, DIFESA MASH 1P - 4P and their descriptions. docs/PLAYERS.md: the fighter pages and the new row.

## 0.311.0
### For players
- **EX. SETTING's defaults revised** (Dan). A new a3mx.cfg, or DEFAULT on a page, now gives:
  - EX. WORLD TOUR and EX. EDIT MODE: FINAL M.BISON **ON**, as the unlocks are. BOSS EXP is renamed **EXTRA ISM EXP** (it fills Final Bison's and S-ISM D's EXP).
  - EX. MODES: EXTRA MODES **ON** and HEALTH BARS **MULTI NARROW**, which the new modes want.
  - EX. ANTHOLOGY: every row OFF, ALPHA PRESENTATION too (it was ON, so it came on with ANTHOLOGY).
  - EX. DISPLAY: the rows that are OFF by default go last (I-ISM PRESENTATION, STAGE EXTENSIONS, FPS COUNTER). ISM PRESENTATION is renamed **I-ISM PRESENTATION**.
- **EX. FIGHTERS' 4P rows work:** 4P HEALTH, GUARD and SUPER act on 2X DRAMATIC BATTLE's fourth fighter (the enemy pair's second). In the game's own modes there is no fourth fighter and they do nothing.
- Saved settings keep their values: only a row with nothing saved, or DEFAULT, takes the new defaults.
- **EX. SETTING's pages reorganised** (Dan):
  - FINAL M.BISON is the first row of EX. WORLD TOUR and EX. EDIT MODE. It is greyed and OFF while the Final Bison unlock is off (EX. UNLOCKS > FINAL M.BISON OFF and Arcade not cleared).
  - EX. ANTHOLOGY is the last page.
  - The ANTHOLOGY DATA row is gone: ANTHOLOGY itself shows NOT FOUND, greyed, until the launcher has imported the Anthology disc.

### Technical
- exsetting.c: the pages' rows, DEFAULT and descriptions; settings.c: p4_health / p4_guard / p4_super in [cheats and unlocks], health_bars defaults to MULTI NARROW; cheats_unlocks.c: the fighter cheats 1P - 4P, 4P on fighter 3 only while twox_on(); wt_boss.c / anthology_select.c / ext_features.h: the new defaults (extra_modes on by default). a3mx.cfg keys unchanged (wt_boss_exp, edit_boss_exp, ism_presentation), so older files load as they were.
- tests/parity.py: TEST_FEATURES adds -extra_modes, so the scenarios run as before.
- assets/translations/italiano.txt: the renamed and new rows (ESP. ISM EXTRA, PRESENTAZ. I-ISM, the 4P descriptions, the DEFAULT lines).
- cheats_unlocks.c: `cheats_unlocks_final_bison()` (the unlock forced or Arcade's clear bit earned); wt_boss.c's `wt_final_bison_allowed` / `edit_final_bison_allowed` go by it. exsetting.c: a row's `absent` text (NOT FOUND) in place of OFF while it can't apply; the pages' order (PG_ANTHOLOGY last). docs/ANTHOLOGY_EXTENSION.md.

## 0.310.1
### For players
- **The pause menu's BUTTON CONFIG comes up whole on its first frame.** It used to build up over about six frames: the banner, then the green bar alone (too far left and in the wrong place), then the rows with the bar not yet on them, and the attack pictures last. Now the banner, the rows, the green bar and every picture (L2 / R2's too) show together; the menu still waits its usual moment before it takes a button.

### Technical
- exsetting.c: `exsetting_pause_frame` wraps the pause BUTTON CONFIG's once-a-frame (0x088BA028, now SFA_FUNC_WRAPPED): during its five-frame wait (PB + 2 < 5), when the game draws no rows, ours are drawn. The opening (0x088B8ED0's wrapper) draws the banner and rows that frame, starts the attack pictures (kind 0 of the pause pool, 0x088D0974) and skips their own four-frame wait (step 1, 0x088D0D34), and runs the green bar's start (0x088884C8) with PB_CFG + 5 set, so all of them draw on the first frame (text and these objects show the frame after they are drawn). Checked headless (pause_config's input, frame dumps 4760 - 4790): the first BUTTON CONFIG frame matches the settled ones.

## 0.310.0
### For players
- **S-ISM characters in World Tour and EDIT MODE** (EX. ANTHOLOGY > S-ISM SELECT), as in Hyper's own World Tour. The select box's ISM row goes on past X, A and V to S-ISM A, S-ISM C, S-ISM B and S-ISM D; EDIT MODE can make every one of them. An S-ISM character levels on an ISM panel: S-ISM A on X-ISM's, C on A-ISM's, B on V-ISM's, and moving it to another panel on SET UP changes its S-ISM.
- **S-ISM D follows the BOSS rules:** one S-D plate, its own EXP table (1.05 x A-ISM's, as Final Bison), the ISM cursor locked, and a new pink background on SET UP, ENTRY VIEW and EDIT MODE. BOSS EXP (EX. WORLD TOUR / EX. EDIT MODE) now fills S-ISM D's EXP too. It never has a super bar, also when a saved S-ISM D is played in the other modes.
- What shows: the results texts use the S-ISM's name (S-ISM A EXP, S-ISM D LEVEL UP!, ...), the map and results headers read S-A / S-B / S-C / S-D in the S-ISM's colour, the VS screen shows I-ISM as for any World Tour character, and with S-ISM PRESENTATION on the wipe into the fight is the S-ISM's. In World Tour S-ISM A, B and C have the game's I-ISM gauge.
- A new icon beside the World Tour / EDIT MODE icon on the save, ENTRY and EDIT MODE cards: the swipe's S, gold for S-ISM A, B and C, pink for S-ISM D. Both icons now come up together on a first save.
- An S-ISM or Final Bison ENTRY has no style to choose in the other modes: MODE SELECT (ARCADE's select) and the MODE row (SURVIVAL's and TRAINING's) are skipped, NORMAL, as the game does for its own Final Bison.
- The select box's ISM row highlight under a longer value (S-ISM A ... D, MANUAL / AUTO) now pulses with the game's own, as one bar.

### Technical
- wt_boss.c: kinds 2 - 5 (S-ISM C, B, A, D) per World Tour slot in a3mx.dat; the record's panel and the ISM played set each round (0x08831558's start); S-ISM D with Final Bison's EXP table and BOSS EXP; the kind of a fighter's ENTRY kept from the select (wt_boss_entry_chosen) for S-ISM D's rules outside World Tour; a copy of the character being played takes its kind at once (the save screen's row).
- wt_boss_view.c: S-ISM plates, headers and results texts; the pink background (0x0883CE48 / 0x089E0B64 colours); SET UP's ISM confirm (0x0883CD5C) switching the S-ISM. anthology_select.c: the S-ISM rows in the World Tour / EDIT MODE box, the game's I-ISM label kept on the World Tour VS screen, World Tour's I-ISM gauge for S-ISM A / B / C, the entries' MODE skip (0x08894990, 0x088A34A8), the ISM row highlight from the game's panel object (kind 0xA). chartags.c: tag_sism.png and tag_sism_d.png. i_ism_display.c: the S-ISM wipe in World Tour.
- docs/ISMS.md: a page on every ISM, what is only how the HUD looks (I-ISM), what a World Tour / EDIT record adds (STATUS EDIT rates, the GAUGE stat's per-ISM bonus, ISM PLUS flags), the S-ISMs and S-ISM characters.

## 0.309.2
### For players
- **S-ISM C (green) has A-ISM's three gauge levels too,** as S-ISM A since 0.309.1: every super combo at level 1, 2 or 3 (a third, two thirds or the full gauge), and the Alpha counter at A-ISM's price. Since 0.240.0 it had one bar: a super or an Alpha counter only once full, and either emptied it. Its gauge stays Hyper's one continuous green bar with no marks between the levels. S-ISM B keeps its one bar; the other ISMs and the original modes are unchanged.

### Technical
- anthology_rules.c: `one_bar()` is S-ISM B only; S-ISM C's supers go through the game's own A-ISM test (0x0886C6EC), and its Alpha counter's input (0x0886A264) is no longer held to a full bar. Checked headless: Arcade, Ryu, S-ISM C, gauge held at 48 by SUPER LV1, the S.COMBO1 LV1 button gives a Shinkuu Hadoken.

## 0.309.1
### For players
- **S-ISM A (red) plays as A-ISM again:** every super combo, with A-ISM's three levels (a level 1 super from a third of the gauge, level 2 from two thirds, level 3 full), and the Alpha counter as A-ISM's. Since 0.240.0 it had one bar: a super only once full, and any super emptied it. Its gauge stays Hyper's one continuous red bar with no marks between the levels, so the stock is read by eye from the fill. Its meter still fills half as fast again (the game's own boss mode, which S-ISM A is). S-ISM B and C keep their one bar; every other ISM and the original modes are unchanged.

### Technical
- anthology_rules.c: `one_bar()` (the super gauge test 0x0886C6EC held to 144, meter_gain's spend emptying the bar) is S-ISM B and C only; S-ISM A goes through the game's own A-ISM test (its ISM is A; rule set 2 doesn't touch the levels). Checked headless: Arcade, Ryu, S-ISM A, gauge held at 48 by SUPER LV1, the S.COMBO1 LV1 button gives a Shinkuu Hadoken twice.

## 0.309.0
### For players
- Final M. Bison as a World Tour or EDIT MODE character. EX. SETTING's EX. EXP page is now two, EX. WORLD TOUR and EX. EDIT MODE, each with its EXP cheats (EXP, X-ISM, A-ISM and V-ISM EXP, and the new BOSS EXP). Each page has a FINAL M.BISON row (OFF by default, as on the PSP): with it ON, holding SELECT on M. Bison when making a character makes a Final Bison.
- He plays World Tour with the boss's rules, as the game's own Final Bison, and earns on A-ISM's EXP. Each level needs 1.05 x A-ISM's EXP for that level (Lv 2 at 42,000, MASTER at 3,675,000: about one World Tour playthrough). BOSS EXP MAX fills his EXP to MASTER and puts him at Lv 32.
- He shows as BOSS wherever the game would show his ISM, whatever ISM PRESENTATION is set to: the World Tour map, SET UP and ENTRY VIEW (one BOSS plate, his ISM kept), the results screen (BOSS EXP, BOSS LEVEL, BOSS LEVEL UP!) and EDIT MODE, with X-ISM's red background on SET UP, ENTRY VIEW and EDIT MODE. A winged Shadaloo skull marks him next to the World Tour / EDIT MODE icon on the save, ENTRY and EDIT MODE cards.
- In his fights the gauge shows I-ISM and his level as for any World Tour character, and the wipe into the fight is X-ISM's. With ISM PRESENTATION on, the VS screen shows I-ISM under his name (blank otherwise, as the game shows a boss), and the select box's ISM row reads BOSS in red for Final Bison and EX Balrog in the Survival, Training, World Tour and EDIT MODE selects.
- A Final Bison made earlier stays one, and goes on levelling as one, with FINAL M.BISON turned off later.

### Technical
- extensions/wt_boss.c: the character's kind (normal or Final Bison; the S-ISM kinds reserved) kept beside the game's data: per World Tour slot in a3mx.dat ([a3mx wt_variants]), for the character being played or made (battle_select.c's as_himself tells it; a loaded one is found by its record). World Tour's fights set the boss's rule set (+371 2, +430) for him at 0x08831558's end. His level-ups (0x088394E8) count against his own table. EDIT MODE's SAVE names the slot it writes, so a character as the game makes them clears the kind of the one it replaces.
- extensions/wt_boss_view.c: the BOSS screens (0x08841214 map panel, 0x0883F6C0 results panel, the record screen's plates, the results texts through translations_text, 0x0883CE48 / 0x089E0B64 the clear colours), the gauge (0x0888DB10) and VS banner (0x08898F5C) around the boss's rule set, and X-ISM's wipe (i_ism_display.c).
- chartags.c: the winged skull (assets/extensions/saves/tag_boss.png); cheats_unlocks.c / exsetting.c / settings.c: the two pages, BOSS EXP (wt_boss_exp, edit_boss_exp) and FINAL M.BISON (wt_final_bison, edit_final_bison) in a3mx.cfg; Italian texts for the new rows.

## 0.308.1
### For players
- WIDE NATIVE: stage props and background characters past the 4:3 sides are drawn again, so they no longer pop in as the camera scrolls (Guy's stage: the two women, the crouching man and the stand at the left; Dan's stage: the posts at the left). Since 0.295.8 an object in the 48 pixels added on each side was marked not drawn and the sprite drawer skipped it, on every stage and both sides.

### Technical
- object/frame.c keeps the objects it leaves at +1 = 0 in the margins in a list outside game memory (restarted with the frame's sprite lists, 0x088224DC; kept while the fight is halted, as the halted queues are); object/sprite.c draws a queued object on that list as shown, in WIDE NATIVE only. Game memory and the fight are as in 0.295.8 (the object stays off the lists of objects that hit or can be hit, +1 = 0), and NORMAL / WIDE are unchanged.

## 0.308.0
### For players
- No change in the game.

### Technical
- Readable pass: 91.92% of the code the game runs is plain C (12,827 / 13,955, from 91.91%), and 61 more are plain C but for a guest stack buffer (as before); never reached 268 / 926 as before.
- The other calls through a fighter's routine table now have known targets in the liveness data (fifth pass fighter_routine_64.txt): the words at +0x4C / +0x50 / +0x58 / +0x5C (41 targets each) and the first word of the list at +0x8C where hit.c, small_steps.c and state.c call it (10 targets), all from the same 41 character set-ups as 0.307.0; no other code stores at those offsets. A temporary log over the 38 parity scenarios (not committed) saw only targets in the sets.
- With them one more routine is plain C (move_start_196). The rest of the "callee reads an s-register" routines behind these calls are held by a real hand-over: a cycle through 0x0886DB2C that reads s1.
- Checked: no new routine that reads a caller's s-register (audit, 141 as before). The snapshot test of move_start_196: passes as on 0.299.4, v0 / v1 and other registers unchanged. Parity 38/38.

## 0.307.0
### For players
- No change in the game.

### Technical
- Readable pass: 91.91% of the code the game runs is plain C (12,826 / 13,955, from 91.67%), and 61 more are plain C but for a guest stack buffer (as before); never reached 268 / 926 as before.
- The two calls through a fighter's routine table that held up most of the "callee reads an s-register" routines now have known targets in the liveness data (fifth pass fighter_routine_64.txt, read by live5.py --manual):
  - 0x0885B814 (the table's +0x40, every fighter's tick): 42 routines. The table is filled only by the 41 character set-ups the table 0x08A19040 names (each copies 39 words from its own data; characters 0x11 / 0x13 copy 34 to +0x14) and by 0x0894CC44 (0x11 / 0x13). The lists unpacked into the table write only addresses inside the character's data.
  - 0x088644E0 (the first word of the list at +0x8C, the 0x11 / 0x13 swap): 0x0894CC44 only.
  - Cross-checked with a temporary log over the 38 parity scenarios (not committed): the 23 targets seen at +0x40 are all in the set, 0x0894CC44 is the only one seen at +0x8C, and every list unpacked below +0x9C (characters 0x11 and 0x13 included) is one word, so none reaches +0x40 or +0x8C.
- With them, conv13h takes the frame out of 33 more routines; deadsv.py drops the s-register locals left unused (10).
- Checked: no new routine that reads a caller's s-register (audit, 141 as before). The snapshot test of the 33 routines: all pass as on 0.299.4, with v0 / v1 and other-register counts no higher. Put back: throw_grab_1p (0x089B8B34), whose other-register count rose. Parity 38/38.

## 0.306.0
### For players
- No change in the game.

### Technical
- Readable pass: 91.67% of the code the game runs is plain C (12,793 / 13,955, from 91.24%), and 61 more are plain C but for a guest stack buffer (as before); never reached 268 / 926 as before.
- More calls through a pointer are resolved in the liveness data (fifth pass live5.py): a table read with an index that has a bias (object_draw's drawer table, whose first words are not code) and a table whose base a routine holds in an s-register (the object-list loops). With those, the converters show that 60 more routines need no frame and no s-register hand-over: 52 lose their frame (conv13h) and 8 their s-register copies (conv14h). Where the compiler then found s-register locals set but never used, they went too (deadsv.py, 15 routines).
- Checked: no new routine that reads a caller's s-register (audit, 141 as before). The snapshot test of the 60 routines: all pass as on 0.299.4, with v0 / v1 and other-register counts no higher. Put back: other_77_look (0x089A9078), whose other-register count rose by one. Parity 38/38.

## 0.305.0
### For players
- No change in the game.

### Technical
- Readable pass: 91.24% of the code the game runs is plain C (12,733 / 13,955, from 90.84%), and 61 more are plain C but for a guest stack buffer (as before); never reached 268 / 926 as before.
- 16 kinds of static helper that worked on registers, most of them copying a PSP frame (s0 / s1 / ra kept, sp moved, a value handed on in s0) around their calls, are plain C: their calls get the original's return addresses (`run_at` / `run_ptr_at`, a `back` argument per caller), and the frame and s-register steps go where live2.pkl shows no callee reads the s-register, leaves it changed or works in its caller's frame. 56 routines become plain C through them:
  - enter2 / leave2 (four files): screen_skip_2, screen_skip_next, screen_pick_2_5, screen_pick_5_next, screen_next_82, screen_item_done, screen_press_or_7f (whose last call now restores the return address as the original's frame does). screen_next_b824 keeps its frame: 0x0882B824 may leave s0 / s1 changed.
  - count_down_then_fade_out, call_handler (now run_ptr_at), storm_wait and leaf_start (their tables are C arrays instead of copies in the stack frame), director_step, run_by_game, step_by_4, table_enter (the argument words by ARG()), spawn_50_jitter_at, menu_cursor_at (reads the pad word it needs instead of copying all 11), up_16ec_by_flag, if_77_b144_by_193_at, tick_77_speeds and end_or_ptick (each copy).
  - copy_palettes runs its call with run_at(): the four stage_palette_* routines no longer leave the return address changed. The snapshot test failed them on main (r31 differs); they pass now.
- Checked: no new routine that reads a caller's s-register (audit); 141 such routines are left, from 155. The snapshot test of the 56 routines: all pass or fail as on 0.299.4 (step_by_4_6148 and step_by_4_6348 fail the same case there). Its v0 / v1 and other-register counts are no higher than 0.299.4's, except for the four stage_palette_* routines, which had no counts there because they failed. Parity 38/38.
- Tried and put back: 16 routines that the sharper liveness data (fifth pass live4.py, which treats t0 - t3 at a call through a pointer as the PSP ABI does) shows convertible. They leave t0 - t3 changed differently, so the snapshot's other-register counts rise. That is for Dan to decide. The patch is in C:\_Notes\readability-tools\fifth-pass\t_regs_group1.patch. arrive_x_then_scroll (6 routines) was also put back: the snapshot test hangs on its first cases on 0.299.4 too, so it could not be checked.

## 0.304.0
### For players
- No change in the game.

### Technical
- Readable pass: 90.84% of the code the game runs is plain C (12,677 / 13,955, from 90.61%), and 61 more are plain C but for a guest stack buffer (from 57); never reached 268 / 926 as before.
- 18 routines where the original calls one routine from two or three places (an if / else) and the C makes one call: the return address is chosen by the same test (`run_at(c, f_X, cond ? BACK1 : BACK2)`), so the frame copied from the PSP code goes (by hand, then conv18 / conv13h / conv14h). up_6_163c_by_round_76, fighter_keep_on_screen, record_set_name, round_606_16ec_by_696, grab_dive_5d, fighter_pick_script_by_opponent, fighter_script_routine_1_5, fighters_order, move_inputs_431d8, gauges_fill_after_hit, pick_2c8c_timer, name_from_mac (its digits stay in a guest stack buffer) and others; player_line_show and demo_screen_steps get the right return addresses but keep their frames.
- 9 routines whose frame held only data of their own: the data is C (a static table, a value worked out directly): fighter_by_775, sequence_file_open, stage_object_repeats, move_98_wrap_left / _right, bob_and_timer, pose_by_chance_820, by_settings_word3_180_set_1_5; screen_backdrop_picture keeps its quad list in a guest stack buffer (it is handed on by address).
- 11 routines that kept the return address around a call through a pointer or a plain call by hand (`ra = return_address(c); set_return_address(c, BACK); ...`) use run_ptr_at() / run_at(): fighter_running, fighter_ask_by_492, part_5_at_stage_5, parts_until_119, parts_then_draw_until_119, fade_layout_60, spark_start, stage_object_kind_73, parts_until_119_undrawn, pool_7_run and fighter_anim_tick_main (the animation tick, whose frame held only the return address).
- shortcut_buttons keeps its copy of the fixed button sets in a guest stack buffer (the copy routine is given its address) and no longer keeps s0 / s1.
- Checked: no new routine that reads a caller's s-register (audit), the same 155 as before; the snapshot test of the 39 routines this touches: all pass, with v0 / v1 and other-register counts no higher than 0.299.4's (screen_backdrop_picture failed one case there and passes now); parity 38/38.

## 0.303.0
### For players
- No change in the game.

### Technical
- Readable pass: 90.61% of the code the game runs is plain C (12,644 / 13,955, from 90.30%), and 57 more are plain C but for a guest stack buffer (from 55); never reached 268 / 926 (from 267).
- 29 routines that call through a pointer (a step or handler from a table) run that call with run_ptr_at() and the return address the original's jalr sets, so their copied PSP frame goes (fifth pass conv17.py, conv13 / conv14's checks with live2.pkl's union over every routine whose address is taken: none reads an s-register the caller sets or may leave a kept one changed). ticker_frame, object_run_two_parts, run_lists_0950ffb0, the hit checks' other-handler calls, director_make_every_8th, fighter_run_script, lib_exit and others.
- 10 routines with the s0 / s1 frame steps (frame_s0_s1_in / frame_s0_s1_keep / set_s1 ... tail_s0_s1) lose the frame (conv18.py writes the steps out for conv13). a2f4_then_ae58, count_82_step_3_e138_show, spawn_pair_sparks and others.
- By hand: command_checks, special_input_checks and timer82_pad_pick (calls through a table or a chosen routine, with their return addresses) lose their frame; five routines around HLE system calls (hcount_fetch, save_status_fetch, ge_break, link_message_pass, dump_blocks_file, conv13h / conv14h / conv15h: hle_ calls taken like f_ calls) too. Routines that set v1 are left out on purpose.
- Names: s-register variables the conversions left that only mirrored a named value are that name (o, table, state, other, second; tidy_s.py and by hand).
- A lone `return;` the earlier conversions left at the wrong indent (48 places) is indented with the statement before it (whitespace only).
- Checked: no new routine that reads a caller's s-register (audit), the same 155 as before; the snapshot test of the 150 routines this touches, with the v0 / v1 and other-register counts compared against 0.299.4: game_page_step (other registers differed in 15 of 50 cases) and a10c_or_c8c_by_random (one case of 50 failed) are as before, the rest as on 0.299.4 (one FAIL, one HANG and one CRASH there too); parity 38/38.

## 0.302.0
### For players
- No change in the game.

### Technical
- Readable pass: 90.30% of the code the game runs is plain C (12,601 / 13,955, from 89.91%), and 55 more are plain C but for a guest stack buffer (from 44); never reached 267 / 926 as before.
- 50 routines with no PSP frame that set s-registers and put them back from C copies (`gaddr s16 = c->r[16]; ... c->r[16] = X; ... c->r[16] = s16;`, or a `s[4] = { c->r[16], ... }` array) keep their values in C variables (or drop them where nothing reads them), and their calls get the return address the original sets (fifth pass conv14.py, conv13's checks: no callee reads an s-register set here or may leave a kept one changed, none read before it is set). fighter_start_place, fighters_push_apart, fighter_chance_by_level, the fighter script's if_random / if_layout / restart, the screen steps' setup_* and gauge_markers, and others.
- 4 routines that kept the return address in a C copy around plain calls (`uint32_t back = c->r[31]; ... c->r[31] = back;`) run those calls with run_at() as the original's jal does (conv15.py): count_then_fade_out, backdrop_three_texts, fight_step_reset, fight_frame_framed. Routines whose comments say they keep the return address on purpose (task steps, waits) are left as they are.
- The four files' own `stack_take` / `stack_give` helpers (network/state.c, fight_round.c, move_starts.c, step_choosers.c) are frames.h's `stack_buffer` / `stack_buffer_free`, the same code under the documented name: 11 routines move to the stack-buffer line.
- Checked: no new routine that reads a caller's s-register (audit), the same 155 routines read one as before; the snapshot test of the 70 routines this touches: all pass, with the same v0 / v1 results as 0.299.4; parity 38/38.

## 0.301.0
### For players
- No change in the game.

### Technical
- Readable pass: 89.91% of the code the game runs is plain C (12,547 / 13,955, from 89.35%), and 44 more are plain C but for a guest stack buffer (below); never reached 267 / 926 (from 265).
- 118 more routines lose their copied PSP frame (fifth pass conv13.py: conv11 for every framed routine, plus scratch registers check5 passes (t0-t9, at, v1 through get_reg / set_reg) as C variables, register save / restore loops written out, and frames whose address is handed on turned into a stack buffer). game_draw_cells_paletted16, special_move_allowed, ranking_insert_3004, menu_fade_out, side_pick_char, object_place_on_grid and others. Routines whose comment says they wait keep their frame, as before.
- frames.h `stack_buffer(c, size)` / `stack_buffer_free(c, size)`: a named step for data a routine hands to its callees by address, which must be in PSP memory (the guest stack). tools/progress.py counts routines whose only register code is such a buffer on a line of their own ("plain C but for a guest stack buffer") and leaves them out of the plain-C bar. Nine helpers and routines that opened such a block by hand use it (draw_element, match_trio_key_at, the stage draw_layer_16 / 32 ones).
- 48 comments that still described a frame the C no longer keeps are updated (framecomments.py).
- Checked: no new routine that reads a caller's s-register (audit), the same 155 routines read one as before; the snapshot test of the 456 routines this touches: 431 pass, 17 fail and 7 hang the same way on 0.299.4; path_segments failed (it passes on 0.299.4), channel_call_checked and sequence_slot_call returned other v0 / v1 values than 0.299.4 in 39 and 50 of 50 cases, so those three are as before; four more were put back because their converted C gave warnings; parity 38/38.

## 0.300.0
### For players
- No change in the game.

### Technical
- Readable pass: 89.35% of the code the game runs is plain C (12,469 / 13,955, from 89.00%); never reached 265 / 926 as before.
- 49 routines that kept their own return address by hand (`uint32_t ra = return_address(c); frame_alloc(...); *W(frame_at(c, 16)) = ra; ... f_X(c); ... set_return_address(c, ra); frame_free(...)`) lose the copied PSP frame: each call the PSP code makes with jal is run_at() with the return address the original sets there (read from the original's generated code), the calls the original makes as tail jumps stay plain calls, and s-registers the frame kept become C locals (fifth pass conv11.py, with conv10's checks: no callee touches its caller's frame, reads an s-register the routine sets, or may leave a kept one changed). pick_opponent_team, throw_any_state, the fighters' hold_* steps, lib_malloc, save_dialog_poll and others.
- Routines whose comment says they wait and keep their frame and the caller's return address (network link / lobby / room steps, the sound thread calls, the boot's disc and archive loading) are left as they are.
- Comments that still described a PSP frame the C no longer keeps are updated: 109 from earlier rounds (framecomments.py: "0x20 frame", "s0, s1 kept") and five of tonight's ("A frame keeping s0..s2", "behind a frame of its own").
- Checked: no new routine that reads a caller's s-register (audit); the snapshot test of the 155 routines this touches: 153 pass, columns_copy and hold_toss_4a fail the same way on 0.299.4; hold_wall_50 / hold_wall_50b passed but returned other v0 / v1 values in about 30 of 50 cases (none on 0.299.4: a callee reads its stack as the frame left it), so they are as before; parity 38/38.

## 0.299.4
### For players
- **A scripted run says so in its title bar.** When the game is started with `--frames N` (tests and benchmarks, such as the AMD hand test), the window is titled "A3MX - scripted run (--frames N)". Those runs show the boot's original NOW LOADING... instead of the save-icon notice, on purpose (the notice is left out of scripted runs so they don't change), and without the title that looked like a regression. Normal starts are unchanged.

### Technical
- src/platform/host_sdl.c window_title(): used by host_init and host_reopen_gl. Nothing drawn in the game changes, so dumped frames and hash logs are the same.

## 0.299.3
### For players
- Nothing changes in the game. Vulkan now has an automatic test, like OpenGL's: every frame of a whole arcade fight is checked to play exactly as with the software renderer, and the pictures to match it (GitHub issue 23).

### Technical
- `--headless --renderer vulkan` (and d3d12 / metal) now uses the SDL GPU renderer with no window: it draws into its render targets only, for `--dump` and tests. It used to fall back to OpenGL. host_sdl.c starts SDL's video with the `offscreen` driver (unless SDL_VIDEO_DRIVER is set) so the Vulkan library can load; ge_sdlgpu.c doesn't claim a window, presents nothing and makes its present pipeline for RGBA8.
- tests/gl_test.py `--renderer vulkan`; CMake option A3MX_VK_TESTS adds ctest `vk_renderer_normal` / `vk_renderer_wide` (label vk). On Mesa 25.2 lavapipe: all 6,000 frames identical, worst picture 0.07% at scale 1 and 0.39% at scale 2; 5½ min each. They need the disc, so they're not in GitHub's CI. docs/TESTS.md, docs/BUILDING.md.

## 0.299.2
### For players
- **The launcher's Repack button is gone.** Run already brings the asset pack up to date before every game (0.299.1), so the button had nothing left to do. The line under "In work/" still says whether there is a pack.

### Technical
- src/launcher/launcher.cpp: repack(), pack_exe() and RUN_PACK removed; the pack line shows whenever work/ is extracted. Italian strings for the button removed. docs/ASSET_LOADING.md.

## 0.299.1
### For players
- **The launcher's Run keeps the asset pack up to date by itself.** Before the game starts, any archive you've edited in `assets/` since the last pack is built into it (a few seconds; nothing to do when nothing changed), so the game always loads from the pack. The Repack button is still there to do it by hand.
- **The Repack button shows with the player build too.** It was missing when the game the Run button starts (the player build, by default) had no `a3mx-pack` beside it; the launcher now also looks in the other build folders.

### Technical
- tools/build.py pack_assets: after every build (so also `--run`, which the launcher uses), `<build>/a3mx-pack` for assets/<region> into work/assets-<region>.pack; incremental; a failure is only a note (the game then builds from the folders).
- src/launcher/launcher.cpp pack_exe: beside run_exe, else build/, build-player/, build-debug/, build-headless/. Pack line and Repack tooltip say Run updates it (Italian too).

## 0.299.0
### For players
- **Faster loading after a restart: the asset pack.** Every archive in `assets/` is now built ahead of time into one file, `work/assets-us.pack` (about 150 MB), so the game opens one file instead of the 6,000 small files in `assets/`. The first fight or stage after a reboot (or a virus scanner update) no longer waits on hundreds of file opens, and the 20 - 27 s of background file opening at start-up (0.179.1) is gone when the pack is there.
- **Mods and edits work as before, without repacking.** The game checks each archive's files when it loads it; an archive you've edited since the pack was made is built from its folder, exactly as before. The launcher's new **Repack** button (beside the "In work/" line) makes the pack again, and only the archives you changed are rebuilt. The build makes it too.
- Extracting the disc no longer dates about 15% of the PNGs a second after their raw files, which made every load convert them back for nothing.
- The pack is never shipped: it's made on your machine from your disc.
- Measured from files the virus scanner had not seen yet (arcade into the first fight, at normal speed): the time spent opening archives went from 1.27 s to 22 ms, the worst frame in the first 10 seconds from 634 ms to 19.5 ms, and the background opening of 6,665 files is no longer needed.

### Technical
- src/platform/asset_pack.c/.h (new): the pack format (header, a table of archives sorted by name, each with its image's offset, size and FNV-1a hash, the asset_pac_check result and report, the build notes, the disc archive's stamp, and the list of files the build read or looked for with size and nanosecond time; images at 4 KB). Reader, freshness check (stat only) and writer.
- src/platform/asset_pac.c: asset_file_stamp (GetFileAttributesEx on Windows, st_mtim elsewhere); asset_pac_record reports every file asset_pac_build reads or looks for (read_file, mtime_of); asset_index_stem lists index.json's archives.
- tools/a3mx_pack.c (new, the a3mx-pack target): builds each archive with asset_pac_build, checks it against the disc, reuses the old pack's image when nothing changed; --depfile, --verify, --status, --force. CMakeLists.txt: a Ninja custom command with DEPFILE makes work/assets-<region>.pack after the game when assets/ exists at configure.
- src/platform/hle_io.c: pack_open at rt_io_init (default <work>/assets-<region>.pack; not used if made by another version or for another index.json); asset_archive_ex takes a fresh archive from the pack (sceIoGetstat: size only, no read), otherwise builds from the folder as before and logs why once. The warm-up thread runs only without a pack. End-of-run report counts opens from the pack and from folders, and times them (asset_archive_ex, perf_now_us): "archive opens took N ms in all, slowest M ms (stem)", and each open over 20 ms once ("stem.pac took M ms (from the pack|from its folder)"). main.c: --pack FILE, --no-pack.
- tools/asset_pack.py (new): list / extract / compare; Pack.close() and `with` (on Windows an open pack cannot be replaced). tests/asset_pack_test.py (new ctest asset_pack; closes the pack before making it again). tests/assets_test.py: with --pack-exe the identity run goes through a pack it makes, plus a --no-pack run; both must match the disc run.
- tools/pac.py unpack: PNG / TXT views get their raw file's modified time.
- src/launcher/launcher.cpp: pack line and Repack button (runs a3mx-pack beside the game the Run button starts). Italian strings added.
- docs/ASSET_LOADING.md "The pack", docs/TESTS.md.

## 0.298.1
### For players
- **2X DRAMATIC BATTLE: your fighter turns to the nearer enemy, as in R. DRAMATIC BATTLE.** It is now the game's own rule, run by the game's own routine: the nearer of the two enemies, in front or behind, looked at again every half second (every second on the 2P side) and at once when one is knocked out. Before, an enemy in front of you beat a nearer one behind, so a CPU that jumped over you and landed close behind was not turned to, and walking back from it kept you facing away.
- **2X DRAMATIC BATTLE: a throw no longer sends the thrown fighter across the screen.** A thrown fighter is placed and let go against its own opponent, which in a fight of four could be the other enemy, not the one throwing it.
- The CPU's fighters still take one enemy each, now by distance alone; a CPU partner of yours takes the enemy you are not on.

### Technical
- src/core/task/fight_round.c: targets_by_layout (0x08859418) wrapped (twox_targets). With four in the fight it is skipped and src/extensions/twox.c retarget runs in its place (before the note of each opponent's side, +697; it ran before the fighters' frame, and the game's own pick for fighter 2 then ran after it, each 60 frames turning a CPU fighter 2 for a frame).
- retarget: a player's fighter (+373 clear), not in a throw (+135 clear), is given to the game's fighter_pick_target (0x088594D0) with the two enemies: nearest, +574's 30 / 60 frame count. The 4 Dec reading "an enemy in front first" was pick_opponent (0x0886A3FC), whom a throw takes. A held fighter (+135 bit 7) takes as +92 the enemy that holds it (+135 set, its +92 the held one), as the game's routine does for its lone fighter: the thrown one's steps read "the thrower's (+92)" (counters.c, landings.c). A holder is left alone. CPU pairs: cost is distance only.
- Checked in a logged headless 2X fight (positions, +92, +697, +135 every 10 frames): the player's opponent is the nearer enemy on either side, and thrown by fighter 3 its opponent is fighter 3. parity_free_battle_dramatic, parity_free_battle_rdramatic and parity_arcade_fight pass.

## 0.298.0
### For players
- **FPS COUNTER (new):** OPTION MODE > EX. SETTING > EX. DISPLAY > FPS COUNTER (OFF by default). ON shows a small white number at the top centre of the screen, above the fight's clock: the frames that reached your monitor in the last second. 60 (59 or 60 as the seconds fall) is right; a steady lower number means frames are being shown late even if the game feels only a little slow. It is on every screen that has text, in NORMAL, WIDE and WIDE NATIVE, in the game's own small font. Kept in `a3mx.cfg` (`fps_counter=ON`).

### Technical
- src/extensions/fpscounter.c (new): before each text pass (selectscreen.c textpass_after) asks the game's text queue (0x0880A6CC) for the number: font 0, colour 9 (white in a dark red outline), centred on 192 of the 2D library's 384 x 224, row 1. The reading is taken every 30 frames.
- src/platform/perf.c perf_fps: the swaps that came back in the last second, from a ring of perf_shown's times (frames a held display keeps on screen are not swapped, so not counted; headless shows 0).
- src/extensions/settings.c rt_fps_counter (`[ex setting] fps_counter`), exsetting.c's EX. DISPLAY row (DEFAULT sets it OFF), Italian in assets/translations/italiano.txt.

## 0.297.3
### For players
- **DirectX 12 / Vulkan on a laptop with two GPUs, after 0.297.1:**
  - **The launcher's GPU row is obeyed again.** A card picked there is the card the game draws on. Since 0.297.1 the game chose the GPU its monitor is plugged into whatever the row said, and the launcher then warned that the game had run on the wrong one.
  - **Automatic is the fast GPU again**, FILTER on or off, so any downloaded filter can be switched to in the game. 0.297.1 made Automatic the GPU the monitor is plugged into, to stop a window tearing; but that GPU can be the processor's own, which can't keep up with the heavier CRT filters at 4K (full screen with CRT ROYALE or CRT GUEST on an AMD 780M, half the MODE MENU's frames came late). If a window tears, pick the card the monitor is plugged into on the launcher's GPU row (`--gpu saving`).
- **Full screen with a FILTER, the picture drawn on one GPU and shown by another: the game no longer runs slow.** It could settle at about 56 frames a second instead of 60, steadily, with no hitch reported. The frame timing now notices frames that are each a little longer than the monitor's refresh and has them ready earlier.

### Technical
- src/launcher/launcher.cpp: a card picked on the GPU row is passed as `--gpu fast` / `--gpu saving` (its Windows preference), beside the UserGpuPreferences setting OpenGL needs; Automatic passes nothing.
- src/platform/gpu_adapter.c: `--gpu auto` asks for the high-performance GPU again (Dan, 7 Dec 2026); the log still says when the window's monitor is plugged into the other one, and that `--gpu saving` draws there.
- src/platform/pacing.c: swap-paced, a check whose median frame is more than 4 % longer than the refresh (none late enough to count as missed: a swap whose queue never fills doesn't wait) widens the margin by the overrun + 0.5 ms and keeps it there (margin_floor, until the window changes); at the widest margin twice in a row, the timer, as for missed refreshes. Before, the margin shrank to its 2 ms minimum and the work after the wait (FILTER, the swap's 3.3 ms copy to the other GPU) overran it for good. (4 %: the slow lock measured 6-8 % over; 1 % misfired in a window, whose median wanders up to 2.4 % over, and ended on the timer.)
- Measured on Dan's laptop (RTX 4070 + AMD 780M, two 4K monitors on the 780M's USB4 dock), DirectX 12, arcade_fight's fight frames: in a window and in full screen with FILTER OFF both GPUs hold 16.7 ms with no late frame; full screen with CRT ROYALE / CRT GUEST the 780M waits 14.5 ms a frame on the GPU and falls back to the timer on the MODE MENU (11 / 40 hitches against 5 / 1); the 4070 with CRT ROYALE went from 18.1 ms a frame to 16.7.

## 0.297.2
### For players
- 2X DRAMATIC BATTLE's VS screen: the enemy pair's name strips and names sit exactly where the players' pair has theirs, on every VS screen (the names had drifted low, and on a rematch the second enemy's strip could slide off the screen). Every strip and name is drawn in front of the portraits (a strip could end up behind them). When the strips slide in from the sides instead of rising (the VS screen does either), the enemy pair's blue strips stay on their own side: they had stopped on top of the players' strips, so the enemy side showed none (Dan: "sometimes the bars show and other times they do not").
- 2X DRAMATIC BATTLE's fight HUD (HEALTH BARS MULTI): while the HUD slides in at a round's start, each partner's bar is only its empty box, as the main bar is (it showed full); the partner bar's empty part is see-through as the main bar's is (it was solid); the partner bar's frame has no stray corner pixels by the clock.
- EX. SETTING > EX. MODES: SEPARATED BARS is now HEALTH BARS, with three choices (Dan): NORMAL (SEPARATED BARS OFF: one bar a side, as DRAMATIC BATTLE), MULTI (ON: a bar for each 2X fighter) and the new MULTI NARROW, the same bars three rows thinner each, the main bars too, with a strip of the guard gauge's green background between a side's two bars by the clock; the clock and the guard graphics stay where the game draws them. Your old setting carries over (a3mx.cfg's health_bars=, which replaces separated_bars=). In Italian: BARRE ENERGIA, NORMALE / MULTI / MULTI SOTTILI.
- 2X DRAMATIC BATTLE's NEXT STAGE ladder: each rung is named by its pair's first fighter, crossed out once beaten (only a stray rung showed, from DRAMATIC BATTLE's own list).

### Technical
- src/extensions/twox.c: the VS screen brings its strips in one of two ways, by timing: rising (O_TARGET, +114, is the row they stop at) or sliding in from the sides (O_TARGET is the column: the players' 0, the enemies' 384). vs_follow no longer copies O_TARGET: rising (the players' two targets differ), fighter 2's and 3's pieces take the players' rows; sliding, fighter 2's keeps its own column and the copy takes it and fighter 2's x. Reproduced headless with `--io-faults poll=3`, which gives the sliding style. twox_draw_layer moves every VS strip, then every name, to the end of layer 0's queue.
- MULTI NARROW's strip: object/hud.c hud_guard_boxed draws the guard marks again NARROW_CUT rows higher, clipped (sprite_grid_box) to the rows the thinner main bar leaves and to the bar's frame (twox.c twox_hud_guard).
- MULTI and MULTI NARROW: the guard graphics no longer show inside a partner's bar (Dan, 7 Dec). They lie under it and its empty part is see-through, so their green showed through at the bar's end by the clock once the partner had lost that much health. twox_hud_guard draws the guard marks a side at a time around the partner bar's rows and columns (the HUD's columns are 384 across: the middle is 192); the stun bar's fill, a rectangle the box doesn't clip, is drawn once after (hud_guard_fill).
- src/extensions/twox.c: vs_fourth makes fighter 2's and fighter 3's strip and name follow fighter 0's and fighter 1's pieces each frame (y, speed, its change and the target row, O_Y / O_VY / O_AY / O_TARGET), in place of an offset added and taken back each frame, which drifted when object_move_y_to_target set y to the target. twox_draw_layer (around frame.c's game_draw_layer, 0x0880BCBC, SFA_FUNC_WRAPPED): before layer 0's queue is drawn, the copies are moved to its end, in front of the portraits (the text pass did it before, when the queue was not always complete). twox_hud_partners: the empty part drawn as part_bars draws the main one (alpha 0x80, the HUD's own colours); fill and red part held at 0 while the main bar has no length yet (health_bars.c not run, its fighter not down); boxed_copy draws the frame's top and bottom lines one column short at the inner end. HEALTH BARS: rt_health_bars (settings.c, 0 NORMAL, 1 MULTI, 2 MULTI NARROW; health_bars_names in exsetting.c so strings.py picks the names up; separated_bars= still read). MULTI NARROW: object/hud.c part_bars draws each bar's parts NARROW_CUT (3) rows shorter (bar_rect) and asks twox_hud_picture for the HUD's picture, which twox.c draws as it is outside the two bars' frames and, over each frame, with the rows from NARROW_KEEP (4) under the bar's top drawn 3 rows higher (frame_cut, which the partners' frames use too, COPY_DY less the cut lower). stage_pair writes R.DRAMATIC's first characters into DRAMATIC's enemy list (0x09517988), which the ladder's rungs (bar_icons_fill) name and cross out. Only in 2X: other modes unchanged.

## 0.297.1
### For players
- **DirectX 12 / Vulkan on a laptop with two GPUs: no more tearing in a window from the copy between them.** When the window's monitor is plugged into the processor's own GPU (the built-in screen, or a USB-C / USB4 / Thunderbolt dock on many laptops), the game now draws there instead of on the NVIDIA / AMD GPU, so frames are no longer copied from one GPU to the other, which Windows can show torn in a window (the character select's ticker tapes, on an RTX 4070 laptop with two 4K monitors on a Thunderbolt dock). `--gpu fast` keeps the high-performance GPU.
- `logs/last_run.txt` says when the run started, and each hitch where its time went: the game's own work, the wait for Windows to show the frame, or the frame timing's sleep. A hitch of a second or more is written to the log as it happens.

### Technical
- src/platform/gpu_adapter.c (new): the SDL GPU device is made with SDL_PROP_GPU_DEVICE_CREATE_PREFERLOWPOWER_BOOLEAN when the window's monitor is driven by the power-saving adapter (DXGI's EnumAdapterByGpuPreference MINIMUM_POWER, matched by PCI vendor / device to the monitor's display device from GDI). Not from DXGI's outputs: in a process that exports NvOptimusEnablement, NVIDIA's driver lists the iGPU's monitors under the NVIDIA adapter. `--gpu auto|fast|saving`, `A3MX_GPU`.
- perf.c: hitch_N gains busy_ms, swap_ms, idle_ms; `started=` (local time); hitches of 1 s or more are logged.
- Investigation: the 160-180 ms fight hitches of Dan's 28-minute DX12 session all line up, 7 of 7, with Windows' UcmUcsiCx (USB-C controller) failures and live kernel dumps; for the 3 s one (hitch_53) the run's longest game work on any frame was 697 ms, so at least 2.3 s of it was the wait for Windows to take the frame. The game's own frames of the ticker tape are whole (soft renderer dumps: 3 pixels a frame on every row, top and bottom).

## 0.297.0
### For players
- No change in the game.

### Technical
- Readable pass: 85.24% of the decompiled functions are plain C (12,685 / 14,881, from 81.85%).
- tools/progress.py counts the plain-C bar over the code the game runs: the 926 functions the PSP analysis found only by sweeping the code (`why` unreached in analysis.json: no call, jump or table reaches them; none runs in the 38 parity scenarios) have a line of their own. Now 89.00% (12,420 / 13,955) and 265 / 926 never reached. README.md says so.
- src/core/frames.h: run_ptr_at(), run_at() for a routine reached through a pointer (a handler from a table). No routine whose address the game takes reads s0 - s7 or leaves them changed (checked over the original program), so a caller keeps its s-registers as C locals around it.
- 91 static helpers lose their PSP frame and s-registers: step_while_below (object/one_liners.c, 43 users) and the table steps in fighter/ (character_setups, counters, hit, landings, move_ends, move_leaves, move_starts, move_ticks, rushes_and_charges, step_choosers), hud/ (menu_screen, round_banner), network/state.c, object/ (effect_steps, entry_screen, object_steps, screen_pieces, small_steps, steps, steps_fighters, survival_ranking) and task/ (ending, fight_round).
- push_along (fighter/landings.c, object/effect_steps.c) takes the fighter instead of reading s0, which its callers no longer set.
- frames.h's ra20_pick (a 0x20 frame around one of two calls) is gone: its 25 uses are run_at, the frame dropped (no routine they call touches its caller's frame).
- Static helpers that read a caller's s-register take it as an argument (54, fifth pass argpass.py): only where the helper never writes that register and nothing it calls may leave it changed; each call passes the caller's own variable for it. Then conv5 / conv6 / conv8 once more over the routines this freed.
- Helpers that keep their caller's registers in C copies around a frame of their own (`uint32_t s0 = c->r[16], ra = c->r[31]; ...`: run_checks, pressed_mask and 40 more) lose the copies and the frame (fifth pass conv9.py: conv8's checks, with every routine in the tables of the routines that use them).
- The same shape in routines (fifth pass conv10.py: `uint32_t sv[4] = { c->r[16], ... }` copies around a frame_alloc / frame_free of their own, pads_pressed and about 140 more).
- conv10 also reads frames.h's set_s / get_s / return_address / frame_keep_* / frame_take_* in those routines (a `gaddr s0 = set_s(...)` variable is the register while every write of it is a set_s), 80 more.
- A routine's own frame words used as variables become locals (slot_K) when nothing takes the frame's address (8 routines).
- The converters' tidy step no longer turns `for (;;)` into `for (;)`.
- Checked: no new routine that reads a caller's s-register, the snapshot test of the 1,383 routines this touches (seven routines and one helper that differed are as before; the rest pass or fail as before), parity 38/38.

## 0.296.0
### For players
- **2X DRAMATIC BATTLE, a new mode on the EX. MODE MENU** (EX. SETTING > EX. MODES > EXTRA MODES ON, then left / right past the MODE MENU's tiles): DRAMATIC BATTLE's select screen, then two against two. You and your partner (the computer, or player 2 who joins on the select screen) fight an enemy pair, then R.DRAMATIC's ladder of pairs, one stage after another. Each fighter picks the nearer enemy in front of it, as R.DRAMATIC's do; the pairs swap enemies together. The fourth fighter is a character of its own, with its own voices, colours, VS screen portrait and name strip, and it darkens with its side in a super. The L + R variant needs no unlock. The ALL CLEAR screen names 2X DRAMATIC BATTLE, and clears are noted.
- **Pads 3 and 4 can take the enemy pair**: with 3P PRIORITY / the new 4P PRIORITY on PLAYER (EX. GAME), pad 3 or 4 presses Start in a fight to play the first or second enemy (pad 4 with P4 CONFIG's buttons). Pad 4's Start pauses the fight, titled 4P PAUSE, and pad 4 has the pause menu. On COM the computer keeps them.
- **The HUD shows both fighters of each side.** The enemy pair shares one super meter. EX. SETTING has a new page, **EX. MODES** (2/8), with EXTRA MODES (moved from EX. GAME) and **SEPARATED BARS** (OFF by default): ON, each partner has a health bar of its own under the first one (a copy of it, frame and all), its name under the first name and its portrait behind the first; OFF, one bar a side that switches between the pair as DRAMATIC BATTLE's does (the fighter the other side is facing), with its name and portrait.
- ITALIANO for the new rows and descriptions.

### Technical
- src/extensions/twox.c (new): the mode. The fourth fighter is slot 3 (a record and lists of its own, put in at the fight proper's first frame and restored whole when it goes out), its own place in the pair (+122 = 1), its side's palette and darkening, its voices (group 2 and up from its own bank), the enemy choice (R.DRAMATIC's rule, pick_opponent 0x0886A3FC; no turning while holding, held or mid-move), R.DRAMATIC's ladder after the first fight, the VS screen's portrait and name strip, the shared super meter, and the HUD: twox_hud_partners (the copy bar: the side's empty part, red part and fill moved 12 rows down, solid empty in the main bar's colours, and the HUD's picture 0x34 drawn again cut to the bar's frame) and twox_hud_portrait.
- Hooks for it in fighter (fighter_frame.c, hit.c, hit_check.c, hit_pass.c, round_setup.c, state.c), task (fight.c, fight_round.c, mode_menu.c), loader/async.c, object/small_steps.c, reset.c, select/battle_display.c and syslib/tables.c.
- src/core/hud/health_bars.c: 2X's layout 3: each side's first fighter, or with SEPARATED BARS off the fighter the other side faces (+92), its palette (+13) and the red part restarted on a switch. src/core/object/hud.c: the partners' bars drawn after the guard gauges (hud_guard); hud_element_boxed draws an element cut to a box (src/core/object/sprite_grid.c: a box clip of the cells, as the WIDE NATIVE x cut).
- src/extensions/hooks.c, playercfg.c, settings.c (p4_priority, separated_bars), main.c (--p4), netplay.c, padicons.c, extensions_off.c: rt_human / rt_join_in for 4 pads; pad 4 read into slot 2's place while it pauses or plays fighter 3. src/extensions/translations.c: 4P PAUSE from the translated 3P PAUSE.
- src/extensions/exsetting.c: EX. MODES page; src/platform/ext_features.h: WHERE_EX_MODES for EXTRA MODES. src/extensions/exmodemenu.c: pages on left / right, the tile page out before the game's dispatch frees layer 0x12; F2 / SELECT + START do nothing there.
- docs: PLAYERS.md (3P / 4P PRIORITY, 2X DRAMATIC BATTLE), BUILDING.md (EX. MODES).
- Checked headless (soft renderer) along the way: the mode through several stages, pads 3 and 4 taking the enemies, pad 4's pause, the HUD with SEPARATED BARS on and off in a fight, a super and the pause, and the EX. MODES page.

## 0.295.8
### For players
- **WIDE NATIVE no longer changes a fight.** An object coming onto the screen (a stage prop, an effect) was already counted as on the screen, and could be hit or touch a fighter, while it was still in the 48 pixels WIDE NATIVE adds on each side, before it would be on the 4:3 screen. It is still drawn there, but now plays as on the 4:3 screen.

### Technical
- src/core/object/frame.c: the two "drawn when on the screen" tests (0x08821424, 0x088214E8) take in 48 more pixels each side in WIDE NATIVE (0.97.0). Drawing an object (0x088215C4) also marks it drawn (+1) and puts it on the fight's lists (0x08821600), among them the objects that hit and can be hit (0x09517700 / 0x09517760, counts 0x095177C0 / C1), which fighter/hit_pass.c tries against the fighters. An object drawn only in the added margin is now taken off those two lists and left at +1 = 0, as off the 4:3 screen (draw_in_margin_only). Its layer's draw queue keeps it, so it is still drawn. parity_wide_walls failed at frame 5633 (player 1's box-test scratch at +714 / +716 written by an object at x 705 one frame early); it had failed since before 0.289.0.
- tests/assets_test.py: the disc run is `--assets assets/us --disc-archives` (new, src/platform/main.c and hle_io.c: every archive from the disc, the folder's own files still read) instead of `--no-assets`. Since the save corner's icon (0.267.0) and the English text in place of pictures (strings.txt), a run without assets/ draws differently, and assets_in_game's identity run differed from frame 217 (LOADING... in words against the icon). The texture and larger runs' folders get strings.txt and the extensions' pictures too.
- docs: WIDESCREEN.md, ASSET_LOADING.md, BUILDING.md.
- Checked: parity_wide_walls, parity_wide_fight, parity_wide_left_wall, parity_arcade_fight, parity_free_battle, assets_in_game, stage_strips pass (one at a time).

## 0.295.7
### For players
- **PLAYER SIDE 2P SIDE with one pad (or the keyboard): no JOIN on the other box any more.** In Dramatic Battle, Variable Battle, Survival's DRAMATIC and VARIABLE and every Free Battle kind (ARCADE, TEAM, VARIABLE, DRAMATIC, R.DRAMATIC), the 1P box said JOIN though nobody else could play: the keyboard was counted as a second player. JOIN now shows only when another pad is plugged in, as on the 1P SIDE.
- On the 2P SIDE the pads now go by side everywhere: the second pad plugged in is 1P's (it joins with Start and plays the 1P box), the third 3P's. Before, your own Start on Survival's and Free Battle's select screens could join the 1P box for you, and 1P PRIORITY PLAYER gave the 1P fighter to a pad that wasn't there (it stood still).
- 1P SIDE, the network modes and PSP original (extensions off) are unchanged.

### Technical
- src/extensions/hooks.c: hooks_slot_host (k): the host pad feeding the game's player slot k, as hooks_input_records already fed them (the local pad, host pad 0 with the keyboard, to the slot 0x08AD8FE4 names, PLAYER SIDE; the other slots the next host pads), and hooks_slot_plugged (k): that pad is plugged in (host pad 0 always). The select-screen Start join (apply_local_players) reads slot k's own host pad, and PRIORITY's plugged-in check uses hooks_slot_plugged instead of treating slot 0 as the keyboard's. hooks_input_records uses hooks_slot_host (the same numbers).
- src/extensions/selectscreen.c: plugged (k), which decides JOIN on Survival's / Free Battle's boxes (selectscreen_speed) and Dramatic / Variable Battle's (selectscreen_frame), is hooks_slot_plugged: it said slot 0 was always plugged in (the keyboard), which on the 2P SIDE is the other player's slot.
- docs/PLAYERS.md: the pads on the 2P SIDE (PLAYER SIDE section, Mode by mode).

## 0.295.6
### For players
- **EX. FIGHTERS: the 1P / 2P / 3P rows (HEALTH, GUARD, SUPER) go by the fighters on screen in the fights of two against one**: DRAMATIC, R.DRAMATIC (its other versions too), Free Battle's DRAMATIC and R.DRAMATIC, and World Tour's matches laid out the same way. 1P and 2P are the first fighter on each side, 3P the pair's second. Playing 1P against a computer pair, 2P is the pair's first fighter and 3P its partner, so 2P and 3P HEALTH NONE make both one-hit knock-outs (before, 2P acted on nobody, as that fighter slot is not in play there). In Dramatic Battle 2P is now the boss and 3P the partner.
- Every other mode keeps the plain 1P / 2P (/ 3P) as before. Who is in which slot, the line-ups and the knock-out rules are the game's own, unchanged (in World Tour some pairs still lose as soon as the first fighter is down: the original rule). PSP original (extensions off) is unchanged.
- **GAME OPTION > PLAYER SIDE says which cheat numbers you get**: its description is now FIGHT FROM THE 1P OR 2P SIDE. and, by the value, CHEATS: YOU 1P, CPU 2P, PAIR 3P. (1P SIDE) or CHEATS: YOU 2P, CPU 1P, PAIR 3P. (2P SIDE). ITALIANO: COMBATTI DAL LATO 1P O 2P. and TRUCCHI: TU 1P, CPU 2P, SOCIO 3P / TRUCCHI: TU 2P, CPU 1P, SOCIO 3P. docs/PLAYERS.md has a PLAYER SIDE entry with the line-ups.

### Technical
- src/extensions/cheats_unlocks.c: row_slot (k, mode): the fighter slot a row acts on. Slot k, except in the pair line-ups (modes 8, 17, World Tour 3, and Free Battle 16 with kind BATTLE + 159 4 or 5), by the layout BATTLE + 56 (round_setup.c): 1 -> slots 0, 2, 3; 2 -> 2, 1, 3; 3 -> 0, 2, 1, or 2, 1, 0 when the 1P side's leader (BATTLE + 136) is slot 2. Only the lookup in cheats_unlocks_frame changes; hud_guard_off already goes by HUD side, which now matches the 1P / 2P rows in these modes.
- src/extensions/gameoption.c: PLAYER SIDE's description: line 1 in `what`, line 2 from `side_cheats` by the value (SYS + 511: 0 1P, 1 2P), chosen in gameoption_text. assets/translations/italiano.txt: the three new lines (the old the_side_a_single_player / fights_from_1p_or_2p removed).
- docs/PLAYERS.md: the fighter rows' paragraph; a new GAME OPTION: PLAYER SIDE section.

## 0.295.5
### For players
- **World Tour's ISM PLUS gain screen is translated:** YOU GOT, KEEP IT (TENERLO?), ARE YOU SURE? (SEI SICURO?) and their YES / NO (SI / NO) in ITALIANO, and the ISM PLUS's description beside it uses our Italian descriptions, fitted to that box as on EDIT MODE.
- **World Tour's condition lines in the INFO box are drawn in our own font, in every language, English included** ("Simply defeat the opponent who is challenging you!" and the 24 others), with Italian for every one; a long line is made a little smaller so it fits the box. When the ISM PLUS gain screen puts its description in the box, the condition line goes, as with the game's pictures. When GO NEXT / SET UP comes up and the screen dims behind it, the line (and the ISM PLUS description) dims with it.
- **ENTRY MODE's CHARACTER DATA rows (DELETE and MANAGE's lists, every language): "LV 14" no longer shows as "LI 4" and "ISMPLUS 12" no longer runs into its label.** The two numbers sit right-aligned clear of their labels, as in the slot list above them.
- **The same rows' slot numbers have a dot** ("1.", "2.", "7."), as the slot list above and the rest of the game.
- PSP original (extensions off) is unchanged.

### Technical
- tools/data/strings.txt: a new section `[ism_plus_gain]` (0x08A12DF0 - 0x08A12DF8, 0x08A12E20 - 0x08A12E3E): YOU GOT, KEEP IT, ARE YOU SURE? (the help box 0x08843DB0 draws them, with `world_tour.yes_2` / `no_2`). New ids only; no id moved.
- tools/data/pictures.txt: `[world_tour_info]`, the English of sprite set 29's pictures 216 - 230 and 18 - 27 (`info_NNN_1` / `_2`); assets/translations/italiano.txt: their Italian, `[ism_plus_gain]`, `world_tour.yes_2` / `no_2`.
- tools/data/limits.txt: `[ism_plus_gain_you_got] width 18`, `[ism_plus_gain_question] width 16`, `[world_tour_info] width 36` (`ids world_tour_info.`: a longer line is drawn smaller, past 36 too small).
- src/extensions/translations_menu.c: captions for kind-0x80 objects in set 29: the ISM PLUS descriptions on the gain screen (ISM_GAIN, as the record screen's, on the text grid) and the INFO lines (WT_INFO, `en` set, scaled to WT_INFO_FIT_W 232); info_box_shows: the INFO box (the type-7 object at 0x08B01F80) draws only the two it holds at +40 / +44, so a line the gain screen has replaced, still live, is no longer captioned. The INFO lines are white (cap_fill). translations_shade_at also takes World Tour's whole-screen dim behind GO NEXT / SET UP (a black see-through box of kind 0x16, 384 x 256; a smaller one of that kind is a panel's backdrop and does not count).
- src/core/object/small_steps.c: record_list_line (0x088CEEEC) is wrapped (SFA_FUNC_WRAPPED, saves_record_line_numbers in src/extensions/chartags.c, Enhanced saves): after the game queues a row's texts (0x08A3C748, 18 bytes a row: slot +0, level +3, ISM PLUS count +6, font 2), the level is moved 16 and the count 12 to the right, and the slot's " 7" becomes "7." a letter on (the digit where it was).
- Checked: headless frame dumps of the gain screen (an ISM PLUS forced by a temporary hook, since removed) in ENGLISH and ITALIANO, its KEEP IT and ARE YOU SURE? steps; all 25 INFO lines in both languages; ENTRY MODE's LOAD / VIEW / MANAGE / DELETE in both languages with a Lv 14 World Tour character and a 12-ISM PLUS EDIT MODE one.

## 0.295.4
### For players
- **ITALIANO (and any translated language): Air Chain Combo's description is translated**, and so are the two others that had no line at all, Restart Knock Down's and Restart Damage's.
- **ENTRY MODE > VIEW: the ISM PLUS descriptions show in the language** (before, always English), as on EDIT MODE.
- **The translated ISM PLUS descriptions use the box's width:** their lines are wrapped again to the box (as few lines as they take, evened out), all at one size, centred across and down, on EDIT MODE and ENTRY MODE's VIEW (before, a narrow column, left of the middle for the descriptions whose picture is narrower: Status Plus, Supreme Guard Smash, Alpha Power, Auto Guard, Multiple Taunt).
- **WIDE NATIVE: World Tour's screens after a fight keep their 4:3 layout**, centred: the see-through boxes of the result / level-up screen no longer run 48 pixels out each side (over Ryu's face), the SET UP reached from PREPARA dims its panels in place (before, the dark boxes were shifted and stretched past them), and the button pictures on screens reached from there stay where the game puts them (before, moved out to the screen's edges with HUD MESSAGES at EDGES). Seen on 0.295.2 too: World Tour had not been played through in WIDE NATIVE.
- **ITALIANO: World Tour's "LIVELLO FINALE" is "LIV.FINALE"**, so it no longer runs into "VS" and the rival's name.
- PSP original (extensions off) and the English pictures are unchanged.

### Technical
- src/extensions/widescreen.c: tour_after_fight (the game's mode 0x08E75982 is 3, World Tour; the fight's screen at step 4 or later): World Tour's own screens after a fight run where the other modes show the win screen, so the win screen's rules (the quote's band 48 out each side and in two halves, widescreen_plain_adjust / widescreen_plain_halves; the fight's messages at the edges, hud_edges) are not applied there.
- tools/data/limits.txt: `[wt_stage_header] width 11` for World Tour's stage header ("FINAL STAGE").
- src/extensions/translations_menu.c: the ISM PLUS captions cover sprite set 29's pictures 66 - 90 and 116 - 118 on both screens, EDIT MODE's (kind 0x9B) and the record screen's (kind 0x7E). Their lines are joined and wrapped again in the fewest lines of up to 32 letters (ISM_WRAP), then the narrowest width that keeps that many (ism_wrap), drawn at one scale (ISM_SCALE 0.56), centred on the box: the middle of a 176-wide picture (67), as some are 144 or 160 wide and placed each its own way (ISM_REF_PIC, ISM_DX, ISM_DX_RECORD, ISM_DY_RECORD).
- tools/data/pictures.txt: the English of pictures 116 - 118 (desc_116 - desc_118); assets/translations/italiano.txt: their Italian.
- tools/data/limits.txt: `[ism_plus] width 32 ... wrap 3` and `[no_ism_plus] width 20`; tools/strings.py --check reads a place's `wrap N`: a text's lines joined and wrapped at the width must fit in N lines. docs/TRANSLATIONS.md says so.

## 0.295.3
### For players
- **ITALIANO (and any translated language): EDIT MODE's SALVA / ESCI dim like the English SAVE / EXIT** when they are not the chosen button. Before, the translated button names stayed at full brightness. The chosen button stays bright, as in English.
- **EDIT MODE: the globe / notepad icon and the Lv box go under the QUIT MODE? box**, tinted purple with the rest of the panel, instead of staying bright on top of it.
- **EDIT MODE's Lv box: no stray lines.** Its left and right edges stopped below its foot; now they meet it, as on World Tour's record screen.
- PSP original (extensions off) is unchanged.

### Technical
- src/extensions/translations_tabs.c: EDIT MODE's two buttons (sprite set 29, pictures 111 / 112) take the shade of the game's see-through black box over the button not chosen (the third list's kind 0x1B, type 1, alpha 128), as the game's own pictures under it do; the ENTRY tabs are drawn as before.
- src/extensions/translations_menu.c: shade_at is now translations_shade_at, shared with translations_tabs.c.
- src/extensions/chartags.c: the icon and Lv box on the character's own screens are drawn on the layer below a see-through box of the game's that is over them (layer_under: a plain third-list piece, alpha under 0xFF, by its depth +55 in 0x08AE03B8: the QUIT MODE? box is on layer 16), elsewhere on layer 22 as before (the record screen's panel is above 15). solid() places the Lv box's far corner through PX / PY too (its heights had been left unscaled, so the columns ran 272 / 224 too long).
- Checked: headless frame dumps before / after of EDIT MODE in ITALIANO with SAVE / EXIT not chosen and SAVE chosen, against ENGLISH; EDIT MODE with QUIT MODE? closed and open; ENTRY VIEW and World Tour SET UP (icon still shown); parity 38/38.

## 0.295.2
### For players
- **The FILTER library (librashader) is now downloaded, not compiled.** The launcher's **Get librashader...** and the build fetch the ready-made file for Windows, Linux or macOS from the project's GitHub release in seconds, so they no longer need Rust or Visual Studio's C++ tools. A copy you already have is kept.

### Technical
- tools/data/pins.json: librashader's `prebuilt` SHA-256s, for the files `.github/workflows/librashader.yml` put on the pre-release `librashader-0.12.1-full` (each checked against the release download). tools/librashader.py, the launcher and the pipelines now download and check that file; Rust builds only with `--build`, or if the download fails or doesn't match. The pipelines' kept librashader is keyed on pins.json, so their next run downloads it once.

## 0.295.1
### For players
- **The globe / notepad icon on a character's own screens:** ENTRY MODE's VIEW (the character's data) and World Tour's SET UP show the World Tour globe or the EDIT MODE notepad at the bottom right of the portrait panel, right of the EXP and under the Lv box, by the character's kind.
- **EDIT MODE shows the Lv box:** editing a character from an ENTRY slot shows its level in the same Lv box as World Tour's (Lv 2 for a level 2 World Tour character), with its globe or notepad under it. A new EDIT MODE character shows Lv 1 and the notepad.
- **ITALIANO (and any translated language): "Non possiedi l'ISM-PLUS." fades like the English** when the ISM-PLUS panel is not the one chosen (World Tour's SET UP), and so do EDIT MODE's ISM-PLUS descriptions. Before, the translated words stayed at full brightness over the dimmed panel.
- PSP original (extensions off) is unchanged.

### Technical
- src/extensions/chartags.c: saves_tag_record_info (around record_info_draw 0x08842108, now SFA_FUNC_WRAPPED in src/core/object/object_steps.c) notes the icon by the shown record's +58 (0x0951CE28 +16). saves_tag_edit_level (around stat_editor_draw 0x08885328, also wrapped) writes the level as record_info_draw does (0x08842014, font 2, colour 0xB) and draws the record screen's sunk Lv box (its edge colours as the record screen shows them) and its "Lv" (sprite set 29's picture 29, unpacked from the game's tile by 0x088D2B64) beside EDIT MODE's portrait. Places are given on the 480 x 272 screen and turned into the 2D library's units (272 / 224 down).
- src/extensions/saves.c: saves_edit_character gives the edited ENTRY slot's level and EDIT MODE mark (a new character: level 1, EDIT MODE's).
- src/extensions/translations_menu.c: our caption lines take the shade of a black see-through box of the third list over them (kind 0x13 / 0x1B, plain, alpha under 0xFF), as the game's pictures under it do (shade_at), since ours are drawn after the text pass, over the box.
- Checked: headless frame dumps before / after of ENTRY VIEW (World Tour and EDIT MODE characters), World Tour SET UP in ENGLISH and ITALIANO, EDIT MODE with a World Tour ENTRY character, an EDIT MODE ENTRY character and a new one (and ITALIANO); parity 38/38.

## 0.295.0
### For players
- No change in the game. This is a readability batch (the code is rewritten, the game behaves as before).

### Technical
- Readable pass, plain-C bar 80.36% -> 81.85% (12,180 / 14,881): routines with an s0/s1 frame rewritten with frame_s0_s1_save / keep (conv5), copied-frame notes dropped from routines' and helpers' comments, then conv6 / conv7 / conv5 once more.
- After the 0.292.0 EDIT MODE SAVE crash: every s-register read the new code makes before setting it was checked against the original's live-in registers (audit_s_inputs3.py, mm_detail.py): all saves, put-backs or values never used. Six routines whose s0 local was read before it was set (0x0887E10C, 0x089CD7D4, 0x089DE61C, 0x089DEB88, 0x0896A4D4, 0x0887D900) stay as main has them.
- Snapshot of 3,455 routines against the original: three that failed only in the new build put back (0x08945C8C, 0x08964F78, 0x089EA288); warnings tidied, the rest put back. Parity 38/38.

## 0.294.1
### For players
- No visible change expected. Two routines now behave exactly as the PSP code does in every case: the wait at the start of LOAD (0x08818B5C) and a three-row menu cursor in the fight's menus (0x0883CABC). Before, each only worked because the code that called it happened to leave the right value behind, the same kind of fault as EDIT MODE's SAVE crash fixed in 0.293.0.

### Technical
- Audit after 0.293.0's fix (0x0883E120 read the caller's s0): every routine whose C reads an s-register before setting it was compared with the original's live-in registers (live2.pkl). 1,724 reads checked: 1,254 are saves or put-backs, 311 values are never used, the rest are pieces entered with the caller's registers by design, except two real ones.
- src/core/save/dialog.c load_start_wait: s0 = -1 after 0x08816AC8, as the original sets it (it compared the answer with the caller's s0), and s0 is put back on the way out. src/core/task/fight_round.c three_row_cursor: s0 = a0 (it read the caller's s0), and s0 is put back.
- Snapshot of 2,416 routines (those reads, plus every routine 0.279.0 changed, since 0.293.1's Yes / No fault came from 0.279.0): every failure also fails in a build of 0.278.0, so 0.279.0 added none the snapshot can see. Both fixed routines pass; parity 38/38.

## 0.294.0
### For players
- **EDIT MODE can change a World Tour character's ISM-PLUS:** pick a World Tour character from its ENTRY slot in EDIT MODE and its ISM-PLUS can be switched on and off, then saved, without going back into World Tour. Only the ISM-PLUS it has earned in World Tour are offered, and they cost no points. Its stats stay as World Tour made them, and it keeps its globe icon. EDIT MODE characters work as before.

### Technical
- src/extensions/saves.c: an ENTRY slot without EDIT MODE's mark (+58) is a World Tour character. The stat editor (0x088D4430) starts with the floors at its stats and no points; saves_edit_ism_grid (new, around the ISM-PLUS grid 0x088D5310, now SFA_FUNC_WRAPPED in src/core/object/steps.c) lets its earned cells (record +24 or +28) switch on and off without points or the limit of 12. The save-back keeps its stats and puts every earned bit in +28, while +24 holds the chosen setup.
- Not yet checked in a run (built only): to test, edit a World Tour ENTRY character's ISM-PLUS, save, reload, then play it in World Tour and in another mode.

## 0.293.3
### For players
- **World Tour LOAD and SAVE (and EDIT MODE's SAVE):** the slot numbers sit at the left of their bar, where DATA used to be.
- **ENTRY MODE:** the VIEW (VEDI) tab moved a little left, so the five tabs are evenly spaced. MANAGE's REMOVE ENTRY asks "Would you like to remove this entry?" (Italian "Vuoi rimuovere questa iscrizione?"). Backing out of DELETE with O no longer shows MANAGE's help box for a frame.
- **EDIT MODE keeps a World Tour character a World Tour character:** editing and saving one no longer marks it as an EDIT MODE character (globe icon kept).

### Technical
- src/extensions/translations.c: the save screens' slot number (0x0884715C, 0x08845020) moved 26 left with Enhanced saves.
- src/extensions/translations_tabs.c: VIEW nudged 8 left. translations_menu.c: entry_mode.ask_delete shown as ask_remove_entry with Enhanced saves (tools/data/pictures.txt, italiano.txt).
- src/extensions/saves.c: the lit tab put back in the frame the page ends; EDIT MODE's save-back keeps the ENTRY slot's +58 (EDIT MODE mark).
- Checked: frame dumps (World Tour LOAD, EDIT MODE SAVE, ENTRY tabs, DELETE then O frame by frame); parity save_load, mode_tour, arcade_ending, quit_to_menu, boot_to_menu.

## 0.293.2
### For players
- Nothing changes in the game or the launcher yet. Once the prebuilt FILTER library (librashader) is published on GitHub, **Get librashader...** in the launcher and the build download it from there instead of compiling it with Rust.

### Technical
- tools/data/pins.json: librashader's `prebuilt` URLs point at the GitHub release `librashader-0.12.1-full` (`https://github.com/theweathervane/a3mx/releases/download/librashader-0.12.1-full/librashader-<system>.dll` / `.so` / `.dylib`) instead of GitLab's package registry. Nothing had ever been published there (the URLs answered 404 and the SHA-256s were empty), so every build compiled the library with Rust; the SHA-256s stay empty until the new workflow has run, and tools/librashader.py and the launcher keep building it until then.
- .github/workflows/librashader.yml (new, run by hand: Actions > librashader > Run workflow): builds the library from the pinned source for Windows x64, Linux x64 (in Debian 12, as GitLab's job did) and macOS arm64, and once all three have built puts them on the pre-release `librashader-<name>` (never latest; its tag matches no pipeline rule; a file already there is never replaced). The run's summary prints the URL and SHA-256 lines for pins.json.
- .gitlab-ci.yml: the `librashader:publish-*` jobs are gone (GitHub publishes it now); the comments say where the prebuilt library comes from. docs/BUILDING.md: the same, and how to publish it.

## 0.293.1
### For players
- **Fixed: Yes / No questions in Original PSP mode** (SAVE / LOAD, the boot's auto-load question). The cursor could not settle on Yes or No, so SAVE and LOAD never ran. Broken since 0.279.0. SAVE, LOAD and the boot's "Auto-load completed." work again. (Original PSP mode reads its own save files, not a3mx.dat, so a save made with Enhanced saves is not seen there.)
- **SAVE DATA screens:** the "Please select a slot", question and "Data Saved" boxes and the Yes / No box are see-through like ENTRY MODE's notes box, and the Yes / No highlight is as long as its box, for longer words in other languages.
- **SAVE DATA shows what is being saved:** a globe (World Tour) or a notepad (EDIT MODE) on the character in the top row, and the help line says CHARACTER DATA (World Tour's LOAD keeps its own wording).
- **ENTRY MODE tabs renamed:** DATA is now VIEW and ENTRY is now MANAGE (Italian VEDI and GESTISCI), all five drawn in the game's own two-colour tab letter.
- **Character slots show just their number** (7, not DATA7), in every language.
- **DELETE also clears an ENTRY slot made from the deleted character**, and saves at once.
- ENTRY MODE's ADD ENTRY / REMOVE ENTRY and DELETE boxes: no border, see-through, longer highlights.

### Technical
- src/core/save/dialog.c `yes_no_question` (0x08818BA4): rewritten in plain C. 0.279.0's pass dropped the original's `s2 = 1` / `s2 = -1`, so the cursor was set to whatever the caller had in s2.
- src/extensions/chartags.c `save_boxes`: the SAVE DATA screen's kind-0x17 boxes are drawn twice by the game, so at half alpha they came out solid; alpha 0x4E gives one half-alpha pass's look. The Yes / No bar as wide as its box less 4 each side. The top-row icon (0x08846CFC row 0).
- src/extensions/translations.c: the slots' "DATA" (0x089FEA60, 0x089FEA98, 0x08A000C8) not drawn with Enhanced saves; ENTRY MODE's list numbers moved into its place.
- src/extensions/translations_tabs.c: VIEW / MANAGE in English with Enhanced saves, two colours, the middle tabs 5 apart more, names at most 68 wide.
- src/extensions/saves.c `world_tour_delete`: linked ENTRY slots cleared (entry_delete_check unlinks and saves).
- Checked: frame dumps in English and Italian; Original PSP mode SAVE, LOAD and boot auto-load (trace shows the save written and read); parity save_load, mode_tour, arcade_ending, quit_to_menu, boot_to_menu.

## 0.293.0
### For players
- **Fixed: SAVE in EDIT MODE (and World Tour's SAVE) stuck on a blue screen in 0.292.0.** It shows the save slots again and saves.
- **EDIT MODE can edit your ENTRY characters properly.** Saving from EDIT MODE onto an ENTRY character shows the ENTRY slots (DATA1 to DATA6) with the one you edited highlighted, never the World Tour characters for a moment. Your stat changes and ISM-PLUS choices are kept between saves.
- **An ENTRY character remembers where it came from.** When you add a character to ENTRY, the game notes which of the seven characters it was. Editing it later in EDIT MODE writes the changes back to that character too, and saving in World Tour updates the ENTRY copy.
- **ENTRY MODE reworked:**
  - LOAD now says CHARACTER DATA (the help line, the list title and the CHARACTER DATA LOADED message), because the list holds both World Tour and EDIT MODE characters. The seven characters are also loaded by themselves as ENTRY MODE starts.
  - ENTRY opens a box with ADD ENTRY (as ENTRY was) and REMOVE ENTRY (as DELETE was). O closes the box.
  - DELETE now deletes one of the seven characters for good. Pick it from the list, and a box warns "DELETE THIS CHARACTER? IT WILL BE LOST FOR GOOD." with NO chosen first.
  - REMOVE ENTRY now clears the ENTRY slot completely and saves straight away.
- **New icons in place of the small star:** a globe marks a World Tour character and a notepad with a pen marks an EDIT MODE character (ENTRY slots, the CHARACTER DATA list and World Tour's LOAD DATA).
- **Text centred** in ENTRY MODE's boxes in English and Italian (the LOAD and DELETE lines, the delete question and the list title).
- **World Tour LOAD GAME** no longer flashes the list being drawn: the screen stays black with the save icon until the list is ready.

### Technical
- src/core/task/fight_round.c `file_state_next` (0x0883E120): the object is a0, as the original's `move s0, a0` makes it. The decompiled routine read the caller's s0, which was the same object until 0.292.0 dropped the copied frame of its caller 0x0883E074 (`message_then_e0ec`), so the file object's step went to the wrong address and the SAVE never reached the slot list.
- src/extensions/saves.c: the EDIT MODE ENTRY save list (`slots_list_kind`: the ENTRY slots stand in for the World Tour records while listing, the slot sets patched), `saves_edit_stats` (wraps 0x088D4430: stats and ISM-PLUS owned bits from record +24 restored with their costs), ENTRY links (`entry_link_of` / `entry_link_set`, `saves_entry_added` wraps 0x088CDCF4, `entries_follow_world_tour`), the ENTRY MODE boxes (`saves_entry_menu` wraps 0x088CC798: REMOVE ENTRY runs as the DELETE tab's page and DELETE as the ENTRY tab's, with the chosen tab kept lit), `world_tour_delete`.
- src/extensions/savestore.c: `[a3mx entry_links]` block in a3mx.dat (older builds skip it), `store_wt_record`, `store_backup` (a3mx.bak before a DELETE).
- src/extensions/chartags.c (new): the star's objects (0x08847E80, 0x08847F2C, 0x08847F90, 0x08848050) wrapped; icons from assets/extensions/saves/tag_world_tour.png and tag_edit_mode.png, drawn through the game's 2D library. Without the pictures the stars stay.
- translations: ENTRY MODE ids load_character_data_1, delete_character_data_1, saves.add_entry and the rest; the help-line offsets for the replaced lines; the CHARACTER DATA title centred by its length in English (translations_text).
- Checked: frame dumps of each flow in English and Italian, the text centring measured on the dumps; parity save_load, mode_tour, arcade_ending, quit_to_menu, boot_to_menu; EDIT MODE SAVE from a new save run through to Data Saved and the MODE MENU.

## 0.292.0
### For players
- Nothing changes in the game: this version is a clean-up of the game's code, checked frame for frame against the original.

### Technical
- The readable pass's bar is now strict: a function counts as plain C only when it has no code that copies the PSP's registers or stack frames at all (no `c->r[...]`, none of src/core/frames.h's register steps, no static helper that uses them; tools/progress.py `REGISTER_STEPS`). Main measured 62.49% by this bar (the old bar, at most two `c->r` uses, said 95.22%); this version brings it to 80.36% (11,958 of 14,881). The third-pass block is gone from the progress box (complete under the old measure).
- Frames dropped where nothing needs them: routines whose only register-level code was the copied PSP frame (frame_x_in / frame_s0_out, enter / leave, frame_ra_in / frame_out, framed_call and the rest) lose it, and their calls become `run_at()` (new in frames.h: the call with the return address the original sets, the routine's own put back after), when the original program shows that no callee reads the saved registers, leaves them changed or touches the caller's frame.
- Register steps that only a routine itself reads (`set_s` / `get_s` / `set_reg` / `get_reg`) became C variables, and the argument registers past a3 are named `ARG(4..7)`, the answer `RETURN()` / `RESULT`. About 980 static helpers that copied frames were rewritten the same way.
- The liveness facts behind these checks take indirect calls (jalr) to keep s0 - s8, fp and ra as the PSP's calling convention says: the game's compiled code relies on it.
- Comments no longer describe frames the code does not keep ("(s0 kept, 0x20 frame)" and the like).
- src/core/snaptest.c: a bad guest address goes back to the test as if the faulting instruction had called the handler, so Windows' unwinding no longer depends on what the stack held (it stopped the whole run with 0xC00000FF for some routines).
- The five routines 0.291.0 wraps for the saves are kept as main has them.
- Checked: every changed routine with the snapshot test against the original (strict mode). The 42 routines that differ only in this build, and the 4 helpers behind them, were put back. Parity 38/38.

## 0.291.1
### For players
- **Direct3D 12: the intro no longer drops frames and its sound no longer breaks up**, in a window or full screen. The intro shows about 20 new small pictures a frame, and on Direct3D 12 each one cost a separate graphics-memory allocation (or two), so those frames took 15 to 60 ms instead of under 17, and the sound, fed from the same thread, ran dry. Vulkan and OpenGL were not affected. On Dan's RTX 4070 laptop over the first 1,700 frames (windowed, 120 Hz): the longest frame went from 117 ms to 11 ms and the 99th percentile from 19.6 ms to 5.0 ms, and no frame now stays on screen longer than it should (10 before).

### Technical
- src/platform/ge_sdlgpu.c `tex_upload`: uploads go through one 16 MB staging transfer buffer, filled from the front with rows 256 bytes apart at 512-byte offsets (Direct3D 12's copy pitch and placement, so SDL doesn't copy into a temporary buffer of its own), and cycled only when full. Before, each upload created and released its own transfer buffer: SDL's D3D12 backend makes every buffer a committed resource, while Vulkan suballocates.
- `flush`: vertices are appended to the vertex buffer and its transfer buffer, cycled only when full (before: cycled at every flush, one per texture upload, so a screen that flushed more often than any before made SDL create new 4 MB buffers).
- Textures given up (a slot taking another size, or swept) are kept, up to 64, for the next texture of the same size.
- src/platform/ge_texcache.c: a small texture new to the cache refills a slot of the same size unused for 8 frames before the cache grows to its 1,024 slots. The intro's ~20 new 64 x 64 textures a frame were each a new D3D12 texture (about 0.4 ms each, 9 ms a frame). Shared with OpenGL; the slot's old picture is decoded again if it comes back.
- Checked: `--perf-log` over the first 1,700 frames on Direct3D 12, Vulkan and OpenGL, windowed (Vulkan's longest frame 6 ms, OpenGL unchanged); parity (38 scenarios).

## 0.291.0
### For players
- **ENTRY MODE's LOAD loads the World Tour data at once:** the WORLD TOUR DATA / ENTRY CHARACTER DATA choice is gone. LOAD loads your World Tour data straight away and shows WORLD TOUR DATA LOADED (Italian too). The help line under LOAD says "This loads the WORLD TOUR DATA." (Italian: "Carica i dati del WORLD TOUR.").
- **EDIT MODE edits your ENTRY characters:** EDIT MODE's character select now shows the six ENTRY boxes. Pick a filled one and the edit screen opens with that character's own stats and ISM-PLUS (points already spent are taken off, and lowering a stat gives them back). SAVE writes it back into the same ENTRY slot: no slot list, the save icon pulses, **Data Saved** shows, and X goes back to the MODE MENU. Picking an ordinary character works as before (saved to the World Tour data).
- **Leaving ENTRY MODE saves:** characters you register in ENTRY MODE are saved as you leave (the save icon over the MODE MENU). Before, they were lost if you closed the game before another mode saved. F2 still leaves without saving.
- **Back to the MODE MENU after a mode's ending:** after ARCADE's ending and GAME OVER (and when you leave a mode with F2), the black wait before the MODE MENU is skipped with a fade, as QUIT does, and the save icon shows over it. No PSP or memory stick text anywhere on the way.
- The original PSP mode (Enhanced saves off) is unchanged.

### Technical
- src/extensions/saves.c `saves_entry_load_choice` (around 0x088CC8F4, option_mode.c): in ENTRY MODE, step 0 sets the LOAD choice word (0x08A05898) to 0 and makes the choice's end calls itself, then goes to step 1 so the game loads the World Tour data; `saves_entry_frame` holds the picture from the frame before the choice box until the menu is rebuilt. translations_menu.c gives ENTRY MODE's LOAD the caption `load_world_tour` (tools/data/pictures.txt, assets/translations/italiano.txt).
- src/extensions/saves.c, EDIT MODE and the ENTRY slots: `saves_edit_entries_shown` (0x088A06D8) shows the entry boxes in EDIT MODE; `saves_edit_side_pick` (0x088A2134) keeps an entry picked (GAME +144) as it is and puts its ISM-PLUS in the edit state (0x09517A78 +858, +868); `saves_edit_stats` (0x088D4430, steps.c) puts the entry's five stats back in the stat editor (0x09525DA0 +20) after its first frame and charges them as 0x088D465C does (2 / 3 / 4 points a step); `saves_edit_check` skips the World Tour load, `saves_edit_slot_list` (0x0883EE34) goes straight to the save step (file step 4, 0x0883E2AC), and `saves_edit_save` writes the block into ENTRY slot +k*0x354 (0x09519588) and saves the system data.
- src/extensions/sysdata.c: `entry_leave_save` saves the system data on ENTRY MODE's way out (GAME screen 0, step 2) unless F2; `back_start` holds and fades the black frames on a mode's way back (GAME screen 0 step 1, not from the MODE MENU itself, not in EDIT MODE). `save_kind` logs each save that worked.
- tests/scenarios/arcade_ending.txt reaches the ending again: Cross through both rounds, round 2's health poke at 5150 (it revived the KO'd fighter at 5100), 9600 frames.
- Checked: frame dumps of ENTRY LOAD (English and Italian), ARCADE's ending to the MODE MENU, ENTRY MODE register and leave, and EDIT MODE picking ENTRY 1, raising ATTACK, SAVE, and opening it again (ATTACK and points kept). Parity save_load, arcade_ending, mode_tour, quit_to_menu and boot_to_menu identical.

## 0.290.1
### For players
- **EX. DISPLAY:** LANGUAGE and ORIGINAL TILES are now the first two rows, above MODE MENU ICONS; the other rows keep their order, then DEFAULT and EXIT. Your saved choices are kept: a3mx.cfg stores each setting by its name, not its row.
- **SAVE / LOAD's IMPORT and EXPORT show the save icon:** IMPORT pulses the corner icon as a load does (even when there is nothing in the import folder to load), and EXPORT as a save does, so you can see it worked. The message under the list is as before.

### Technical
- src/extensions/exsetting.c: `page_display` starts with the LANGUAGE and ORIGINAL TILES rows (help text, greying without a translation, DEFAULT and the cursor's row handling unchanged: they go by the row, not its place). Checked: exsetting.c compiles; a3mx.cfg's keys (settings.c) are untouched.
- src/extensions/exsetting.c `exsetting_save_load`: `saves_show_loading()` on IMPORT and `saves_show_saving_soon()` on EXPORT (saves.c's corner overlay, half a second), whatever the result. Checked: exsetting.c compiles.

## 0.290.0
### For players
- **The player build:** `build.cmd --preset player` (or `cmake --preset player`) builds the game from the project's own code alone. Now that every function is hand-written, nothing has to be translated from your disc first, so building needs no disc and is quicker; the game still plays only from your own disc, which it reads when it starts. It plays exactly as the normal build does. The normal build stays as it is, with the parity tools.
- **The launcher's Run builds the player build** (`build-player/`). The build with the parity tools is still there, as **Release (parity tests)** under Show advanced settings.

### Technical
- src/platform/psp_image.c: the program image made from `work/boot.elf` at start-up, as the PSP's loader makes it (sections at their addresses, the PRX relocations for a load at 0x08804000), and the OS imports from `.lib.stub`. The C form of `psp_elf.relocate` and `psp_imports.py`. src/platform/nid_table.c (written by tools/recomp/nid_table.py from tools/data/nids.json) matches the imports to the `hle_` functions by NID.
- `A3MX_PLAYER` (preset `player`, `build-player/`): tools/recomp/player_tables.py writes `dispatch.c`, `decomp_table.c` and `funcs.h` from `src/core`'s SFA_FUNC lines; no psp_recomp.py, no `build/generated/code_*.c`. SFA_FUNC calls the hand-written function alone (`DECOMP_ORIGINAL` in decomp.h); `--reference`, `--reference-only`, `--difftest` and `--snaptest` stop with a message, and difftest.c / snaptest.c aren't built.
- src/launcher: preset 0 is Player (`--preset player`, `build-player/`); Release (parity tests) is added at the end, so a saved Debug / Record Output / Play Output keeps its number. librashader is looked for beside `build-player/`'s game too. Italian strings updated.
- The `ci` preset is the player build now, so CI compiles and links the whole game on Windows, Linux and macOS (the game is never uploaded). `A3MX_DISC_FREE` stays as an option.
- New tests in the release build, label `player`: `player_image` (the image and imports are `analysis.image.bin` and `imports.json` byte for byte), `player_functions` (src/core has every function the translation finds, and only those), `nid_table`. `tests/parity.py --player EXE` plays a scenario with both builds and compares every frame.
- Checked: boot_to_select, arcade_fight, save_load, wide_fight and no_extensions identical frame for frame between the player and release builds (and the two without the extensions); parity boot_to_select, arcade_fight and difftest pass.

## 0.289.0
### For players
- **World Tour's SAVE without the PSP's memory stick text:** SAVE on the World Tour map now goes as EDIT MODE's SAVE does: the slot list comes up at once (no "Checking Memory Stick Duo..."), and after Yes the save icon pulses while it saves (no "Saving data... Please do not turn off the PSP"), then the purple box says **Data Saved** (Italian: Dati salvati) until X, which takes you back to the World Tour map.
- **EDIT MODE's SAVE:** the single frame of "Saving data..." right after Yes is gone too.
- **No memory stick text anywhere:** every message only the PSP's memory stick shows ("Checking Memory Stick Duo...", "Saving data... Please do not turn off the PSP...", "Loading data..." and the rest) is kept out of the save screens in every mode; the purple box stays empty while our icon shows. "No SYSTEM DATA found." and "There is no WORLD TOUR DATA." no longer name the Memory Stick Duo.

### Technical
- src/extensions/saves.c: `saves_edit_check` and `saves_edit_save` run in World Tour (the game's mode 3) as well as EDIT MODE (14), since World Tour's SAVE runs the same file object (the sub-page handler from 0x08A123F0: dialog loop 0x08818094, slot list 0x0883EE34, save 0x0883E2AC). Only EDIT MODE fades back to the MODE MENU after X (`sysdata_edit_back`); World Tour goes on as the game does.
- src/extensions/translations_menu.c: with Enhanced saves, every sprite-set-28 message picture that is not in the captions table (the memory stick's own: picture 13 "Saving data..." and the others) is moved out of sight as it is drawn, in every mode (`memory_stick_pic`; `translations_memory_stick_hide` from selectscreen.c when translations are off). This also covers the frame between the slot list's Yes (0x0883EE34 step 2, 0x0883E530) and the save step. tools/data/pictures.txt and italiano.txt: msg_045 / msg_047 one line each, without the memory stick.

## 0.288.0
### For players
- **EDIT MODE's SAVE keeps your earlier saves:** the SAVE DATA list now shows the characters already saved (a Ryu saved in DATA 1 is there the next time), and saving a second character no longer wipes the first. Saving over a slot asks "Would you like to overwrite previously saved WORLD TOUR DATA?" as on the PSP.

### Technical
- src/extensions/saves.c: `saves_edit_check` answers 1 ("loaded") for the World Tour data it loads, so the file object goes straight to the slot list (0x0883E120). It answered 0, the PSP's "no data", whose next step (0x0883E258) clears the seven World Tour records, so every slot showed NO DATA and the save that followed wrote the new character over the others.

## 0.287.0
### For players
- **The fourth readability pass, continued:** the 25 routines held back in 0.284.0 now use ordinary C variables too (83 of the 134 routines in all). Nothing plays or looks different.

### Technical
- 49 saved registers (s0 - s7) in 25 routines: `set_s` / `get_s` became locals, as in 0.284.0. They pass the liveness check and the ordinary snapshot test (200 cases, none worse); in the strict test only the dead stack below sp differs, since their callees now keep the caller's sN in their frames where they kept the routine's. Accepted as it is: nothing reads that stack.
- Parity identical in 38 scenarios.

## 0.286.0
### For players
- **ENTRY MODE's LOAD says what it loaded:** WORLD TOUR DATA LOADED or ENTRY CHARACTER DATA LOADED shows for a second under the purple box (Italian: DATI DEL WORLD TOUR CARICATI / PERSONAGGI ISCRITTI CARICATI).
- **ENTRY MODE's help lines are text in English too:** the purple box's lines ("This loads the WORLD TOUR or the ENTRY CHARACTER DATA." and the others) and the WORLD TOUR DATA / ENTRY CHARACTER DATA choice are drawn in our font, not the PSP-styled pictures.

### Technical
- src/extensions/saves.c: `entry_loaded` (a load through the save task in ENTRY MODE) and the two lines in the corner's texture (rows 2 and 3), drawn by `saves_indicator_draw` centred at 192, 176 on the 384 x 224 grid for 60 frames; their ids `saves.world_tour_data_loaded` / `saves.entry_character_data_loaded` come from the source (tools/strings.py), Italian in assets/translations/italiano.txt.
- src/extensions/translations_menu.c: the ENTRY MODE captions (sprite set 18, kind 0x85) have `en` set.

## 0.285.0
### For players
- **EDIT MODE's SAVE:** after you answer Yes, the purple box no longer shows the PSP's memory stick text: the save icon pulses while it saves, then the box says **Data Saved** (Italian: Dati salvati) until you press X, which takes you back to the MODE MENU. The SAVE DATA screen fades to black on the way, with no flash of the blue background.
- **QUIT GAME from the pause menu:** the fight fades to black and the MODE MENU follows, with the save icon over the black while it saves, in place of a sudden cut to a long black screen.
- **The save icon** is redrawn from the original picture: the stray red pixel between the fingers is gone.
- **The save warning at start** sits higher and centred, with the icon in the middle of the screen below it (English and Italian).
- **Back to the MODE MENU with SCREEN SIZE NORMAL and a wallpaper:** the wallpaper no longer shows alone around black for a frame before the MODE MENU (it looked as if the borders loaded twice).
- **World Tour's LOAD DATA:** its help line ("Please choose the WORLD TOUR DATA to load.") is text in our font in English too, not the PSP-styled picture.

### Technical
- src/extensions/saves.c: `saves_edit_save` (around 0x0883E2AC) saves at step 0 and holds step 1 for the icon's half second (`SHOW_FRAMES`) with the box empty (`saves_edit_saving`), then copies the slot's records and leaves step 2 to the game, which waits for X; `saves_edit_saved` makes translations_menu.c draw the new `data_saved` caption in place of msg_014. The X that closes the file (+1 6) starts `sysdata_edit_back`.
- src/extensions/sysdata.c: `sysdata_edit_back` (the held picture fades to black until the MODE MENU is up, kept through the edit screen's steps before 6) and `sysdata_pause_quit` (preview.c calls it on the pause's YES outside the preview: the same fade, let go by `sysdata_back_from_mode` once the MODE MENU is set up).
- src/extensions/sysdata.c: `back_release` (every frame) lets the hold on the way back to the MODE MENU go once the menu is drawn and its fade in is over (screen 2, step 1 or more, no fade), in place of the first frame the MODE MENU's screen started, which showed one frame of the wallpaper alone; state 0 / 4 hold only while the screen is still the way back.
- src/extensions/translations_menu.c: the World Tour LOAD DATA caption has `en` set.
- src/extensions/bootmsg.c: the warning's first line at 0x40 on the 384 x 224 grid, the icon centred at 240, 136.
- assets/extensions/saves/save_icon.png: 64 x 80, the 16 x 16 art at 4 x 5 per pixel. tools/data/pictures.txt and assets/translations/italiano.txt: `save_messages.data_saved_1`.

## 0.284.0
### For players
- **A fourth readability pass:** in 58 of the 134 routines the third pass left in named register steps, the values that nothing else reads are now ordinary C variables. Nothing plays or looks different.

### Technical
- A liveness check over the original program (kept with the pass's notes, outside the repository) says, for every register a routine writes, whether anything outside it reads the value it leaves there: a routine it calls or falls into (direct calls, jump tables read from the code, imports by what their C versions read), a piece of split code it hands over to, or its caller after the return. Where nothing does, and the routine puts a saved register back from its frame before returning, the register becomes a local.
- 126 scratch registers (at, v1, t0 - t9) in 34 routines: `set_reg` / `get_reg` became plain locals; writes nothing reads were removed (the compiler's set-but-not-used warnings).
- 84 saved registers (s0 - s7) in 34 routines: `set_s` / `get_s` became locals. The frame steps stay, so the frame holds the same values; a `frame_take_s` from a slot other than the one the caller's value is kept in (a stack value loaded into the register) became a load into the local.
- Left as they are: registers a callee, piece or caller reads; helpers given register numbers (byte_loop, bcd_two_digits and others); s8 (put back with set_reg). 25 routines whose saved registers also pass the check are held back: they give the same memory and registers, but their callees now keep the caller's sN in the dead stack below sp where they kept the routine's, which the strict snapshot test counts.
- Each change passed the strict snapshot test (50 cases, none worse) and the ordinary one (200 cases); parity identical in 38 scenarios. Register helper calls in the 134 routines: 6,035 to 4,841.

## 0.283.0
### For players
- **GitHub is the project's home:** [github.com/theweathervane/a3mx](https://github.com/theweathervane/a3mx) has the code, the releases (and the nightly) and the pull requests. GitLab ([gitlab.com/theweathervane-group/a3mx](https://gitlab.com/theweathervane-group/a3mx)) and Gitea ([gitea.com/theweathervane/a3mx](https://gitea.com/theweathervane/a3mx)) are mirrors of it. Issues opened on any of the three are still read and handled.
- **The launcher's About tab and Report window:** GitHub comes first and is the default site for a new report (a site you already chose is kept); the project's page opens GitHub, with GitLab and Gitea listed as mirrors, in English and Italian. The **command-line options** link opens BUILDING.md on GitHub.

### Technical
- src/launcher/report.cpp / .h: the hosts are GitHub, GitLab, Gitea in that order (`HOST_GITHUB` first), GitHub is "the project's home" and the fallback for an unknown `report_host`; launcher.cpp: `REPO_URL` and the default `report_host` are GitHub's, the docs link uses GitHub's `/blob/main/`. assets/translations/launcher/italiano.txt follows the new English.
- README, CONTRIBUTING (pull requests on GitHub), docs/REPORTING_ISSUES.md (GitHub's row first), docs/BUILDING.md (clone from GitHub; "CI and releases" describes the GitHub workflow as the pipeline, with sections for the GitLab and Gitea mirrors; the Keep divergent refs note for the nightly tag is gone, since the tag is now made at the source), docs/TESTS.md, .recomp.json (maintainer link, sources, releases and the report link point at GitHub first).
- Issue templates (.github, .gitlab, .gitea) and the CI files' comments name GitHub as the home and GitLab / Gitea as mirrors; no job changed. GitLab's package registry still serves the prebuilt librashader that tools/data/pins.json points every build at.
- tools/release_notes.py: links are written GitHub's way except in a GitLab pipeline (`GITLAB_CI`, `CI_PROJECT_URL`), and the address outside CI is GitHub's.
- docker/tests: `A3MX_GIT_URL` defaults to `https://github.com/theweathervane/a3mx.git`.
- tools/package_launcher.py: the macOS app's CFBundleIdentifier is `com.github.theweathervane.a3mx-launcher` (was `com.gitlab.theweathervane-group.a3mx-launcher`), so macOS sees the launcher as a new app once: a permission it asked for before (such as opening it from a downloaded folder) may be asked again.
- Git remotes are not part of the repository and are unchanged.

## 0.282.0
### For players
- **The third readability pass is complete:** all 4,040 routines it set out to rewrite now read without register code; readable code overall 95.22%. Nothing plays or looks different.

### Technical
- Arguments 5 - 8 set on the line before a call written ARG(4) - ARG(7); scratch registers a routine only writes (values for the code it calls or returns to) written `set_reg(c, R_T0, x)`, also inside an expression; loops saving and restoring s0 - s(n-1) written get_s / set_s. The same code.
- round_results_start rewritten by hand (frame_open / frame_close, set_s, set_reg): the first of the hand rewrites.
- Each change passed the strict snapshot test (50 cases); parity identical in 38 scenarios.
- 19 routines rewritten by hand (sound engine, fighter frame, menu screen, room, voices, SAS and others).
- The last 153 routines hand values to other pieces of split code in registers, so their registers cannot become C variables without breaking the piece that reads them next. They are written with the named register steps of frames.h, one step for one: frame_alloc / frame_free / frame_reset / frame_at / frame_keep_* / frame_take_* for the stack, return_address / set_return_address, get_s / set_s for s0 - s7, get_reg / set_reg with R_AT, R_V1, R_T0 - R_T9 and R_S8 for the others, RESULT for v0. The same code.
- frames.h: frame_reset (the stack pointer set back to a kept value) and R_S8.

## 0.281.1
### For players
- **launcher.cmd and build.cmd work again in a folder built before the tools moved:** a `build-launcher/` (or `build/`) set up while the tools were in the checkout's own `.tools/` kept looking for `.tools/ninja/ninja.exe` there after they moved to `A3MX_TOOLS_DIR` (0.255.0) or `.tools/` was deleted, and the build stopped. Such a folder now starts its CMake cache fresh and finds the tools where they are.

### Technical
- tools/build.py: `forget_moved_tools` runs before each configure (the launcher, and the game with or without extensions). If CMakeCache.txt names a tool by a full path that is no longer there (CMAKE_MAKE_PROGRAM, the C / C++ / RC compilers, CMAKE_LINKER, CMAKE_AR), it deletes CMakeCache.txt and CMakeFiles/ so CMake finds them on PATH again. What was built stays.

## 0.281.0
### For players
- **The third readability pass at 95.72%:** 3,867 of the 4,040 routines left to rewrite now read without register code; readable code overall 94.05%. Nothing plays or looks different.

### Technical
- The scratch registers (at, v1, t0 - t9) written as C locals that mirror them (`t0 = set_reg(c, R_T0, x)`, read as `t0`; `get_reg` / `set_reg` and the R_ names in frames.h). The registers end every routine exactly as before, so the split piece after it still finds them: 70 routines that call nothing, and 159 that do, where the local is read again from the register after each call the routine reads it after.
- Each change passed the strict snapshot test (50 cases, against the baseline); parity identical in 38 scenarios.
- Left: 173 routines (calls inside conditions, registers kept in loops over the frame, s-registers handed to split pieces); hand rewrites.

## 0.280.0
### For players
- **SURVIVAL MODE's squares stand level from the first frame:** with ORIGINAL TILES OFF (our lettered tiles, any language) the game's staggered layout no longer shows for a moment as the screen opens. A square in the bottom row also no longer moves up when the cursor reaches it and stays there, which left VARIABILE (the one not yet highlighted) looking out of line. ORIGINAL TILES ON keeps the game's own layout.
- **EDIT MODE's SAVE is seamless:** SAVE goes straight from the edit screen to the slot list, with no "Checking Memory Stick Duo" or "Loading data..." screens. After Yes the data is saved at once, with no "Saving data..." or "Save completed." screens and no wait for a button, and the MODE MENU follows straight away with the save icon in the corner.
- **Leaving EDIT MODE is seamless:** QUIT MODE? YES keeps the screen as it was (EXIT still lit) and fades it out, then the MODE MENU, with no frame of the edit screen with STATUS EDIT lit again and no black wait.
- **A new save icon:** a gold V-sign hand in the bottom right corner, pulsing gently while the game saves or loads. It is drawn over the picture, so it stays up through fades and black screens: leaving OPTION MODE, or a mode such as ARCADE, shows it from the black screen onto the MODE MENU.
- **The save warning on every start:** in place of NOW LOADING..., "THE GAME IS LOADING OR SAVING WHEN YOU SEE THIS ICON" with the icon pulsing beside it, fading with the screen.
- **SAVE LOAD has no DELETE any more:** to start from the defaults, close the game and delete (or move away) `a3mx.dat` and `a3mx.cfg` in your a3mx folder's `saves/` and `configs/` ([SAVES.md](docs/SAVES.md)).
- **The save questions in our font:** EDIT MODE's slot list and its Yes / No, and ENTRY MODE's questions and their Yes / No (DELETE, overwrite), are text in ENTRY MODE's font, in English and Italian, in place of the PSP-styled pictures.
- **Italian:** EDIT MODE's ISM PLUS descriptions sit higher in their box, as the English ones do; ENTRY MODE's load list (DATI WORLD TOUR, PERSONAGGI ISCRITTI) is centred.

### Technical
- tiles.c: SURVIVAL's squares are levelled by their y alone (96 to 104, 240 to 232). A chosen square only grows taller (+26: 112 to 120) and keeps its y, so the old "chosen is 8 higher" rule lifted a middle bottom square to 224 for good. They are levelled around each square's step too (`translations_survival_square`, wrapping 0x088BE7DC, the third list's kind-14 step: the step that sets a square up gives it its y), not only after the text pass, so the first frame is level. Only kind-14 pieces of types 1 - 8 that are 112 - 120 high (kind 14 is also the VS screen's).
- saves.c: EDIT MODE (mode 14) with Enhanced saves. `saves_edit_check` wraps the dialog loop 0x08818094: the World Tour data is loaded directly and the loop answers 0. `saves_edit_save` wraps the save step 0x0883E2AC: the slot's first record is marked, the World Tour data saved, the slot's three records copied to 0x09524AF0, and the file object moves on (+1 6) as after "Save completed." and a press. A failure goes to the log only. Short display holds cover the frame the game draws before the next screen.
- sysdata.c: `edit_back_seamless`. When EDIT MODE restarts the MODE MENU task (GAME +0 from 1 to 0), the display is held (paced) until the menu is set up (+0 2, +2 1 or more, no fade running).
- sysdata.c: the hold starts a frame earlier, at the step that leaves (GAME +2 6), because the next frame already draws the edit screen as it starts again; `rt_hold_display_fade` (main.c) fades the kept frame to black over 30 frames.
- src/platform/overlay.c / .h: a picture drawn over the frame as it is presented (read back from the GPU, or the software renderer's 480 x 272), and again over the kept frame while the display is held (once every 15 ms). Frame dumps include it. saves.c hands it the icon and where it shows; the old icon cut from the HUD texture is gone.
- bootmsg.c: boot screens 1, 2 and 4 (0x088057F0, 0x08805828, 0x08805920) are wrapped (`bootmsg_warning`) so NOW LOADING... never shows; LOADING_TEXT (0x089FD0F0) is blanked while the warning is up and put back after. `A3MX_SAVE_NOTICE=1` shows it in test runs.
- exsetting.c, savestore.c: the DELETE row and `store_delete_sys` removed; save_load scenario updated.
- translations_menu.c: 34 captions over sprite set 28's pictures (kind 0x88): `[save_messages]` in tools/data/pictures.txt (English) and the translations; a caption can be text in English too (`en`), and a wide one is scaled to fit. Captions are matched in the second object list (0x09514B70) too: ENTRY MODE's Yes / No is set 28's picture there (kind 0x7D). The DELETE row's Italian strings removed. ISM PLUS captions dy -16 (was -12); ENTRY's "kinds" dx -7.
- PSP original (`--no-extensions` or `--features -saves,-translations`) keeps every screen.
- Checked by scripted runs, with frames dumped: SURVIVAL in ENGLISH and ITALIANO (first frame, the cursor over every bottom square), ORIGINAL TILES ON unchanged, EDIT MODE SAVE (Yes on DATA 1, saved, MODE MENU with SAVING... in the corner) and QUIT MODE YES.

## 0.279.0
### For players
- **The third readability pass at 90.05%:** 3,638 of the 4,040 routines left to rewrite now read without register code; readable code overall 92.51%. Nothing plays or looks different.

### Technical
- Results written RETURN(...) (c->r[2] = x, 1,649 places) and frames for a routine's own stack data frame_alloc / frame_free (frames.h, 161 routines): the same code.
- Arguments 5 - 8 (t0 - t3 on the PSP) written ARG(4) - ARG(7) where they are set for a call (150 lines).
- Frame steps spread between a routine's other statements written with named frames.h steps (frame_keep_ra / frame_take_ra, frame_keep_s / frame_take_s, frame_at, return_address / set_return_address), and the s-registers a routine sets for the code it calls written set_s / get_s.
- Those s-registers are read as named C locals (s0 - s7): set once at the top of the routine (`gaddr s0 = set_s(c, 0, x)`, 437 routines), or a local that mirrors the register through every write (237 routines). Safe because the routines they call put s0 - s7 back; never used where the routine calls a split piece that changes them. Each change passed the strict snapshot test (four routines that did not were put back).
- tools/data/third_pass.txt: 207 more routines marked `keep piece`: middle pieces of a routine, with no frame of their own, entered with registers the code before them set. With the 529 already marked, 736 stay register-level by nature; the bar counts the other 4,040.
- What is left (402) mostly work on the scratch registers (t0 - t7, v1) that split routines hand to each other; they need hand rewrites.
- Checked on top of 0.278.0: parity identical in 38 scenarios.

## 0.278.0
### For players
- **The third readability pass at 60%:** 2,553 of the 4,247 routines left to rewrite now read without register code (from 51.61% of 4,776). Readable code overall: 85.06%. Nothing plays or looks different.

### Technical
- From 0.277.0's undone batch, the two parts that are safe are back: a call whose return address is worked out at run time goes through call() (`call(c, fn, cond ? a : b)`), and a frame of any size keeping only ra is frame_ra_in_at / frame_out_at (170 routines). The third part, the temporaries t0 - t7 as C locals, stays out: it breaks parity even when no call follows, because the split pieces of a routine hand state to each other in those registers.
- frames.h: frame_open / frame_close (a frame of any size keeping s0 .. s(n-1) in consecutive slots and ra) and set_s (s0 - s7 set and kept for the code the routine calls, the value returned): 52 more routines, each kept register a local that every write goes through set_s for.
- tools/data/third_pass.txt and tools/progress.py: a routine marked `keep` stays register-level by nature and leaves the count of what is left: 62 soft-float, math and library frame-end routines, and 467 split pieces of routines (`keep tail`: the end of another routine, closing a frame it did not open; `keep head`: the start of one, opening a frame another piece closes). The README / ROADMAP bar now reads "rewritten" out of the 4,247 left, and says how many stay.
- Every changed routine passed the strict snapshot test against the baseline (none matches the original less); parity identical in 38 scenarios.
- The pass's tools are in C:\_Notes\readability-tools (decomp-tools is gone); the third pass's in its third-pass folder.

## 0.277.0
### For players
- **The third readability pass is under way:** the README and ROADMAP have a new bar for it, "register-level routines rewritten". It started this morning at 0 of 4,776 and is at 2,465 (51.61%). Readable code overall went from 67.86% to 84.47%. Nothing plays or looks different.
- **Return addresses put back:** the readability moves of 0.244.0 - 0.252.0 had dropped the return address the original sets before a call from 3,557 routines that no scenario reaches; a routine called from them that saves it then left a different value on the stack. They have it back.

### Technical
- tools/data/third_pass.txt: the 4,776 routines still register-level after the second pass; tools/progress.py counts how many of them now read without register code ("Third pass (functions)" in README / ROADMAP). The batch plan is in C:\_Notes\readability-third-pass-batches.md.
- snaptest.c: a strict mode (A3MX_SNAP_STRICT=1) in which the stack a routine leaves below sp must match too. Baseline over all 14,881 routines (50 cases each): 8,075 matched in strict mode (C:\_Notes\third-pass-baseline.txt). Every change below was tested against it: a routine that matched still matches. The default test is unchanged.
- src/core/frames.h: the shared frame and call steps, one definition each (call, call1, call2, ra20_pick, framed_call, wrap, frame_ra_in, frame_in, frame_x_in, frame_s0_s1_in, enter, frame_out, frame_out_ra, frame_s0_out, tail_s0_s1, leave, inc8). 2,084 copies in 75 files that were word for word one of the known variants were replaced by them. Local helpers of other shapes renamed where a name met frames.h: enter_s0_s1 / leave_s0_s1 (screen_steps.c), call_f2 (background.c, camera_frame.c), call_a0 (animators.c, camera_frame.c), call2_back_first (stage_load111.c).
- The return addresses: each call in a tails-batch routine gets the c->r[31] = 0x...u its pre-tidy text had, matched in order by callee (3,557 routines). Strict test: 2,380 more routines now match the original exactly, none matches less. Two (0x08824DA8, 0x08826F88) crash with it in the snapshot test and keep the call as it was.
- Rewrites, each shape matched exactly (no early exit that skips closing the frame, the saved registers written nowhere else), each routine strict-tested against the baseline: the s0 frame (frame_x_in / frame_s0_out with a local `o`, 462 routines), the ra frame (frame_ra_in / frame_out, 617), both with early returns that close the frame first (265), the s0 / s1 frame (frame_s0_s1_in / tail_s0_s1 with locals `o` / `p`, 10); then the s0 frame completed after s0 is set or closed over three lines (554), the s0 / s1 frame with s1 set later (frame_s0_s1_keep, set_s1), early returns on their own line and more ra frames (297), and 0x20 frames with s0 / s1 as C locals (frame_s0_save, frame_s0_s1_save; 112 kept: of 241 tried, the 129 that matched less, whose callees save those registers on the stack, and 13 whose s0 / s1 is set only for the code they call kept their text). None matches the original less.
- The same code written more plainly everywhere: a call with the return address the original sets is call(c, fn, back) (10,941 calls); the argument registers are ARG(n) (c->r[4] - c->r[7]); a read of v0 is RESULT (decomp.h).
- Readable pass: 12,570 functions without register code (84.47%), 14,881 in named files. Third pass: 2,465 of 4,776 (51.61%).
- Checked on top of 0.276.0 (feature/ex-mode-menu): parity identical in 38 scenarios.

## 0.276.0
### For players
- **EX. MODE MENU (new, off by default):** OPTION MODE > EX. SETTING > EX. GAME > **EXTRA MODES** turns it on. L or R on the MODE MENU (purple arrows at both sides) turns to a second page for the project's own modes, and back; Circle there also goes back. Its first tile, **2X DRAMATIC BATTLE** (2X DRAMMATICA in Italian), is greyed and can't be chosen yet, as NETWORK is with VIRTUAL PSPS off; its description sits in the bottom box like the MODE MENU's, in the language chosen. In a translation the title reads EX. and the language's MODE MENU.

### Technical
- `exmodemenu.c` (new, feature `extra_modes`, a3mx.cfg / `--features`, needs `menus`): the page from the 2X DRAMATIC BATTLE branch alone, none of its fight-side work (that branch is deleted; its notes and patches in C:\_Notes\feature-2x-dramatic.md). The tile is made by `tiles_make` (ours in every language, not under ORIGINAL TILES), greyed; Cross on it is the game's no (sound 0x2F). `translations_menu.c` draws its description (`mode_menu.two_x_dramatic_1` / `_2`) in the taller box via `exmodemenu_description`, and leaves the title to it. `menulist.c`: `menu_arrow_texel`. `tiles.c`: `tiles_font`.
- Checked on screen in English and Italian (both pages, L / R, Cross on the greyed tile); parity identical: mode_menu.

## 0.275.0
### For players
- **More of the readability pass's damage repaired:** another 825 small helpers that the 0.244.0 - 0.252.0 clean-up had changed are back as they were. Some of them left values in registers for the code that called them (for example `try_start_7_at`, a fighter's special start), so moves, menus and screens that no scenario plays through could have gone wrong. Nothing in the scenarios changes.
- **Section G of the readability pass, the last of the second pass, is done:** plan batches 105 and 106 sorted twenty of the last numbered files the scenarios reach into the files of the things they belong to, and batches 107 - 112 tidied the named files that still had register code (fighter and network state, director, intro, motion, ranking, runners, screens, small steps, stage animators, camera, objects, ending, fight and others). 103 more routines read without register code.
- **Every routine is now in a named file:** the last 62 numbered `object/batch_*.c` files went into the files of the characters, objects and screens their routines belong to (all 14,881 routines, up from 88.66%).

### Technical
- 0.261.0's helper restore only matched helpers still exactly as tidied, so most copies the moves had touched (renamed `_tailsNNN`, calls pointed at other copies) were missed, as were helpers whose signature runs over two lines. Now a helper gets its batch's pre-tidy text when it is `h_tailsNNN`, or a plain `h` whose text is batch NNN's tidied copy; a destination file's own helpers are left alone, helpers the tidy never changed are left alone, calls inside point at the same batch's copies, and prototypes go in where a helper is called above its definition (806 + 19 helpers). `step_4_show_by_player_at` keeps 0.270.0's version.
- No helper from the tails batches now writes fewer of s0 - s7 / fp than its pre-tidy text. A scan for routines that save a register and read it before setting it found only routines identical to their pre-readable-pass text (entered part-way by design).
- Snapshot test, 200 cases each: the 66 routines that differed after 0.261.0 and every caller of a restored helper, 1,174 in all: 1,171 identical, 3 gave no result (0x088CBF44, 0x08970F2C, 0x089D7180), none differ.
- Plan batch 105 (section G): `object/batch_holds274.c`, `batch_grabs271.c`, `batch_pads269.c`, `batch_text353.c`, `batch_anim138.c`, `batch_save344.c`, `batch_jumps275.c` and `batch_frame397.c` are gone (114 routines, each into the file of the nearest named routine below it). Tidied with the guarded tidy.py; a routine that failed to build or differed in the snapshot test kept its old text, and every helper the tidy changed went back to its old text (helpers are not tested on their own). save344's `save_screen_loop` (the saves rework's SFA_FUNC_WRAPPED hook, unchanged) is `save_screen_loop_7834` in save/dialog.c, where 0x0881749C already has the name.
- Plan batch 106: `object/batch_save381.c`, `batch_anim139.c`, `batch_inputs319.c`, `batch_anim136.c`, `batch_target270.c`, `batch_save382.c`, `batch_anim135.c`, `batch_inputs326.c`, `batch_rect108.c`, `batch_text91.c`, `batch_save380.c` and `batch_parts106.c` are gone (48 routines), the same way. inputs326's step table type is `Check_inputs326` where inputs319's `Check` (a different layout) is already defined.
- The other 62 numbered files (batch_moves*, anim*, crouch*, steps*, tiny*, train*, sound*, shapes* and the rest, whose routines already read) moved as they were, helpers and all: the call helpers keep setting the return address the original sets. A first try converted those calls to plain calls without it and parity differed in four scenarios from about frame 4,400 (callees save that return address on the stack), so it was undone and redone. The 327 routines whose text changed (calls pointed at the renamed helper copies) were snapshot-tested: 324 identical, 1 no result, and 2 (0x0885D164, 0x0885D21C) differ at 0x08B01F24 with text and helpers the same as before the move. Names that clash in a destination get the source's suffix (helpers, typedefs, macros); step dispatchers that need object/step.h went to object/steps.c where the destination has its own run_step.
- Plan batches 107 - 112: the guarded tidy (and deadargs.py; not uncall.py, which drops return addresses) on 32 named files, through tidyfile.sh: every helper the tidy changed, every routine on the third-pass list, and every routine that failed to build or differed in the snapshot test kept its text; 614 routines changed, 530 of them identical in the snapshot test and kept. Unused helper copies the sort left (the same text as the helper the routines use) and two unused helpers removed (build warnings).
- Readable pass: 10,105 functions without register code (67.91%), 14,881 in named files (100%, up from 13,080). No `object/batch_*.c` file is left.
- Build warnings: two unused return-address variables and an unused helper copy removed.
- libc/malloc.c: `#undef INEXACT` before floor_d's own copy of the macro (a macro-redefined warning).
- Checked on top of 0.274.0 (feature/edit-mode-highlights): parity identical in 38 scenarios.

## 0.274.0
### For players
- **EDIT MODE's highlights (new, every language):** the card the cursor is on (STATUS EDIT, ISM PLUS EDIT, YOUR ISM PLUS, SAVE, EXIT) has a pulsing yellow border, and a card you have chosen a steady bright green one. In STATUS EDIT the attribute being changed pulses yellow, its row and its point on the stats chart, which moves with its value; in ISM PLUS EDIT so does the cell under the cursor. With PSP original the game's white highlights stay.
- **EX. DISPLAY > ORIGINAL TILES (new, ON by default):** ON shows the game's own MODE MENU, NETWORK and SURVIVAL tiles, in every language; OFF shows ours, a gradient of each tile's tones with its name in the language chosen, English too. A name too long for its tile is squeezed across to fit.
- **EDIT MODE in a translation:** the ISM PLUS options' 25 descriptions in Italian, in their box, and SAVE / EXIT as SALVA / ESCI. The panels' painted headings and the options' names stay English (see TRANSLATIONS.md's "Left in English on purpose").

### Technical
- `editmode.c` (new, feature MENUS): after the edit screen's piece steps (kind 0x1B, by type at 0x08A3F408; `network/state.c`): cards `row_highlight_pulse` 0x088EA9B8, row box `place_by_player_43` 0x088EA718, cells `cell_glow_set` 0x088EAAD4, chart `stat_chart_points_b` 0x088EA498 (wrapped); their corner colours (+36 red, +42 green, +48 blue) set; the chart's dot drawn at the end of the text pass (`editmode_draw`). GAME + 6 is a card chosen, GAME + 8 the card the cursor is on.
- `settings.c` / `exsetting.c`: `original_tiles=` (a3mx.cfg) and its row on EX. DISPLAY (with LANGUAGE's availability), DEFAULT sets it ON; `tiles.c` letters the tiles only with it OFF, by `translations_id` (the language's names, else the English), and a row name that won't fit closed up is squeezed across as a square's is.
- `translations_menu.c`: captions take up to three lines, a scale and a y shift each; the ISM PLUS descriptions (kind 0x9B, pictures 66 - 90 of set 29, `ism_plus.desc_NN_*`). `translations_tabs.c`: EDIT MODE's SAVE / EXIT (pictures 111 / 112, `edit_buttons.*`). `docs/TRANSLATIONS.md`: "What is translated" (the audit, area by area) and "Left in English on purpose".
- Checked on screen with a copy of a real save (the cards in turn, each of the five stats, a value changed, SAVE and EXIT under the cursor); ORIGINAL TILES ON in Italian (the game's tiles) and OFF in English (ours, R.DRAMATIC BATTLE squeezed in).

## 0.273.0
### For players
- **The ENTRY screen's tabs in a translation:** LOAD, DATA, ENTRY, DELETE and EXIT read CARICA, DATI, ISCRIVI, ELIMINA and ESCI in Italian, in the tabs' own kind of letter, and the chosen tab's purple highlight is as wide as its word.
- **The MODE MENU's title in a translation:** MENU MODI in Italian, drawn as NETWORK's own menu draws its title. In English both stay the game's pictures.

### Technical
- `translations_tabs.c` (new): the tabs (sprite set 18, pictures 0 - 4) moved out of sight and their names (`entry_tabs.*`) drawn in a blocky letter of ours (A - Z, 5 rows in a 1-pixel outline, the game's white-to-blue fill); the highlight (third list, kind 0x12 type 1) widened about its middle to the name and 4 each side, never under 64. `limits.txt`: `[entry_tabs]`, 7 letters.
- `translations_menu.c`: in a language that translates MODE MENU, the title's pictures (kind 6, types 15 and 26) moved out of sight and the game's MODE MENU text (0x08A01054) shown in font 2 at 0x78, 4, as NETWORK's menu does.
- Checked on screen in Italian (every tab chosen in turn, the MODE MENU); parity identical: mode_menu.

## 0.272.0
### For players
- **SURVIVAL in a translation:** the two-against-one square shows the game's own icons (two fighters and a cross) under R.DRAMMATICA, the name and icons centred together; the eight squares stand level (the game draws the outer ones 4 pixels off).

### Technical
- `tiles.c`: `tiles_make(out, w, h, from, to, text, fill, style, icons, icons_h)`, the one helper for a menu tile: a gradient from / to inside the tile's frame and the text in the tiles' own letters, `TILE_ROW` (one line, closed up: MODE MENU) or `TILE_SQUARE` (up to three lines, squeezed: SURVIVAL), optional icons centred with the text; a line that still won't fit is cut short with a full stop. `icons_of` lifts a tile's icons (what its purple outline rings); `tiles_survival_level` levels SURVIVAL's squares while they are lettered.
- `tools/strings.py` / `tools/data/limits.txt`: a place can be given by id (`ids PREFIX`), widths are per line; `[tile_row]` (14 letters) and `[tile_square]` (7 a line) for `mode_menu_tiles.*`.

## 0.270.0
### For players
- **Faces back on WORLD TOUR's LOAD DATA:** each saved game's row shows its character's face again (it had been an empty blue bar since 0.261.0).

### Technical
- `object/object_steps.c` 0x08844CA0 and its copy `hud/menu_screen.c` 0x08846740 (`step_4_show_by_player_at`): the 0.261.0 tidy had dropped two lines, so s0 (the object) and s1 (its player's record, 0x09524AF0 + +78 x 0x354) were never set; written out plainly. Found by running LOAD DATA with each decompiled function original in turn (`--reference-only`).
- Checked: LOAD DATA with a real save (copied), the faces drawn as with the original code.

## 0.269.0
### For players
- **WORLD TOUR's LOAD DATA in a translation:** its help line ("Please choose the WORLD TOUR DATA to load.", a picture) is drawn as text in the language, centred in its purple box.

### Technical
- `translations_menu.c`: a caption for kind 0x8C's picture 87 of sprite set 33 (`world_tour_load.choose_1` / `_2`), with an x shift per caption (the picture's lines are left-aligned); a picture's anchor (+6, +8) read as 16-bit, and +8 taken into the height (240 - y - +8: the ENTRY pictures' +8 is 16, this one's 0).
- Also the CHANGELOG put right after 0.267.0 / 0.268.0 were merged together (0.267.0's entry under its own heading, 0.268.0's added).

## 0.268.0
### For players
- **SURVIVAL's tiles in a translation:** each square's gradient now fills right up to its white line (none of the old picture shows at the edges), ESCI fits its button, and the last square (R.DRAMATIC, two against one) reads R.DRAMMATICA O/X.

### Technical
- `tiles.c`: SURVIVAL's squares keep only their one-pixel frame and its rounded corners (the column inside the right edge had been kept, showing the art); `letter_square` takes three lines and squeezes them down when they are taller than the tile allows (EXIT's 17-high tile: 11); the fourth square of the second row is `mode_menu_tiles.survival_r_dramatic_ox`, the whole square.

## 0.267.0
### For players
- **The save corner is an icon now:** Alpha 3's own V win mark (the red V box from the fight's HUD) in the bottom right corner while the game saves or loads, growing a little and back once a second. The words SAVING... / LOADING... are gone (they show only if the picture can't be read). A failed save is no longer shown; it goes to the log.

### Technical
- `saves.c`: the icon is read from your disc's extracted graphics, `screens/pit/textures/04_texture_10000100.png` (pit_u.pac's texture 4), the 16 x 16 cell at 224, 176: the HUD draws the win mark from that shared texture page (texture 0 of the list at 0x08A04D40; picture 0xCE of list 9, cell 0xBE), found by logging the HUD's pictures in a won round and matching a row of its texels in the .pvr files. Drawn 24 pixels, growing by up to 15 %. SAVE FAILED and its ITALIANO line removed. docs/SAVES.md.
- Checked: the first start's notice with the V pulsing in the corner.

## 0.266.0
### For players
- **Leaving a mode or OPTION MODE goes straight back to the MODE MENU,** with SAVING... in its bottom right corner for half a second while it saves. The black screen in between is gone.
- **LOADING... at every start:** on the boot screen as the save loads, or, with Boot to the MODE MENU, over the MODE MENU as it comes up.
- **First start:** the boot's NOW LOADING... screen waits two seconds with "THE GAME IS LOADING OR SAVING WHEN YOU SEE THIS ICON" under it and LOADING... in the corner, in the language chosen. Once only (a3mx.cfg `save_notice_seen`), and not with Boot to the MODE MENU.

### Technical
- `bootmsg.c`: the notice drawn with the game's text routine under NOW LOADING... (`bootmsg_now_loading`, wrapping the boot's screen 3, 0x08805850, which waits 120 frames on a first start). Not in test runs (`--frames`) unless `A3MX_SAVE_NOTICE` is set. Strings in `[saves]` (`tools/data/strings.txt` also reads `bootmsg.c`); ITALIANO's two lines.
- `saves.c`: the corner placed on the 2D library's grid, as `padicons.c` places its badges.
- `sysdata.c`: on the way back to the MODE MENU, state 0 (faded out) saves at once (`saves_save_system`) and goes to state 4; the frames until the MODE MENU is set up are held (paced only while the back sound plays), and the corner is given again for the MODE MENU (`saves_show_saving`). `--save-questions` keeps the game's own states. The log says "sysdata: back on the MODE MENU (saved)".
- `tests/scenarios/save_load.txt`: DELETE, IMPORT and EXPORT (SAVE and LOAD have no rows since 0.263.0); docs/TESTS.md.
- Checked: a first start in ENGLISH and ITALIANO (the notice under NOW LOADING... / CARICAMENTO..., LOADING... in the corner, `save_notice_seen=ON` after); Boot to the MODE MENU (no notice, LOADING... over the MODE MENU); leaving OPTION MODE (SAVING... over the MODE MENU).
- Still to come: Alpha 3's V win mark as the corner's icon, pulsing (Dan's choice); it is drawn from the fight HUD's sprite set, so it has to be decoded from the disc for the menus.

## 0.264.0
### For players
- **Translated tiles on a gradient:** the MODE MENU's and NETWORK's menu tiles, in a translation, are a gradient of each tile's own light and mid tones with the name on top, instead of the tile's art wiped and smeared. SURVIVAL's square tiles and its EXIT are translated the same way (a long name on two lines).
- **FRAME TIMING badge** (the MODE MENU's top right): in the language chosen (ORIGINALE / FLUIDO), its box as wide as the word needs.
- **NETWORK's menu:** its description bar has the MODE MENU's extra row, and the lines sit as they do there.
- **SCORE RANKING (WIDE NATIVE):** the X-ISM column's second row no longer runs out to the screen's left side.

### Technical
- `tiles.c`: the re-lettered tiles take any size (`retitles`: page, x, y, width, height); `gradient()` fills inside the tile's frame; SURVIVAL's 56 x 56 squares (page 0x32) are lettered by `letter_square`, each line squeezed across to fit, lines split at a new line in the translation; ids `mode_menu_tiles.survival_*`.
- `padicons.c`: the badges made again when the language changes (`translations_text_of`), more letters (E F U D C P B V K Z Y W, space), the box up to 62 wide.
- `translations_menu.c`: on NETWORK's menu a MODE MENU box piece (kind 6, type 0x1B) is made in place of its bar picture (kind 0x20, type 5, moved out of sight), so `box_taller` applies.
- `widescreen.c`: the endings' side-panel rule (screen 1, plain rectangle type 1 at a 4:3 side) skips kind 21, the SCORE RANKING's row boxes (also screen 1), whose type-1 box had been widened 48 to the left. Found by running the ranking with each decompiled function original in turn (`--reference-only`): the original pillarbox draws black side bands over it, the WIDE NATIVE one doesn't.
- Checked on screen in Italian and English: the MODE MENU, NETWORK's menu (and back), SURVIVAL's menu, the SCORE RANKING. Parity identical: mode_menu.

## 0.263.0
### For players
- **No more PSP save screens:** the game saves and loads by itself, with nothing to answer: no "Auto-saving SYSTEM DATA... Please do not turn off the PSP", no "Save completed.", no "overwrite?" or "Create new SYSTEM DATA?". Coming back to the MODE MENU from a mode, the screen stays black for half a second with SAVING... in the bottom right corner; a load says LOADING... (SAVE FAILED if the disk can't be written). The words are in the language chosen.
- **OPTION MODE > SAVE LOAD** is down to DELETE, IMPORT, EXPORT and EXIT: SAVE, LOAD and AUTO SAVE are gone, as the game now always saves when it would on a PSP.

### Technical
- New `src/extensions/saves.c` (feature `saves`): the boot's auto-load (0x08816BBC), the auto-save (0x0881725C) and the save task (0x08817834) are `SFA_FUNC_WRAPPED` and made directly: the image built from the game's memory as 0x088168E0 builds it and kept by `savestore.c`; a load read into the game's buffer and put in effect by the game's own job step (0x08816FC4). A load with nothing saved yet takes the game's defaults, as Enhanced saves always has (World Tour's LOAD GAME and ENTRY MODE's WORLD TOUR DATA: no "no data" screen). Left to the game (kept off screen as before): the EDIT MODE file screens' own loops. The corner is drawn after the text pass (`selectscreen.c`) in font 1, translated through `[saves]` (`tools/data/strings.txt`, ITALIANO's lines).
- `batch_save382.c`: 0x0881725C and 0x08816BBC were named the wrong way round (`settings_autoload` / `settings_autosave`): now `auto_save` / `boot_load`.
- `sysdata.c`: the way back to the MODE MENU no longer holds the display; its "Auto-saving" pictures are switched off and "Auto-save completed." lasts the corner's half second. `exsetting.c`: SAVE LOAD's list is all ours; the SAVE / LOAD / AUTO SAVE descriptions and ITALIANO lines removed.
- The Victory hand beside the words is still to come (its picture in the disc's graphics is to be found).
- Audit: `docs/SAVES.md` (every save screen, what replaces it).
- Checked (built at -j 2, one run at a time): boot with a save (no screens), OPTION MODE > SAVE LOAD (four rows, their descriptions), leaving OPTION MODE (black, SAVING... bottom right, the save written), ENTRY MODE > LOAD > WORLD TOUR DATA with no World Tour save (no question; back on ENTRY MODE), World Tour > LOAD GAME (its own LOAD DATA slots, no PSP screen), EDIT MODE with no World Tour save (9999 points, no crash). Not reached by scripted input: World Tour's SAVE on its map, EDIT MODE's SAVE.

## 0.262.0
### For players
- **VIEW ENTRY DATA:** the STATUS graph is drawn again. Its pentagon frame, spokes and outline are lines, which A3MX had never drawn on any renderer. Opening an entry's data no longer stops the game either. The coloured shape inside grows with the character's stats (a level 2 entry with stats of 9 - 10 has a small one; EDIT MODE's 50s fill it).
- **NETWORK > DRAMATIC BATTLE:** the HOST / GUEST question is shown again, GUEST greyed out in the grey letters EX. SETTING uses, and the cursor stays on HOST (the other players are on this PC). Cross hosts, Circle goes back. With EX. SETTING's VIRTUAL PSPS off it is the game's own question.

### Technical
- `src/platform/ge_state.c` / `ge_soft.c`: GE primitives 1 (lines) and 2 (line strips) drawn, each segment a quad one guest pixel wide (`ge_line_quad`), on OpenGL, Vulkan / Direct3D 12 and the software renderer. Before, only lists, strips, fans and sprites were drawn ("primitive type 2 not handled").
- `src/core/syslib/draw2d.c`: `polygon_queue` (0x089E0F0C) back to its pre-tidy text. The 0.249.0 tidy had dropped its s0 - s2 set-up, so the ENTRY DATA screen called address 0. (0.261.0 left this one routine to this release.)
- `src/extensions/netplay.c`: the list menu hook (0x088DD5D0) keyed on a return address the readable `link_menu_frame` no longer sets, so its "HOST by itself" never ran and GUEST was selectable on main. Now the role question (NET +0 step 4, two rows) hides up / down from the menu while VIRTUAL PSPS is on; `netplay_choice_colour` greys GUEST for `network/menu.c`'s choice drawers (`extensions_off.c`: the game's colour).
- `src/extensions/exsetting.c`: the grey colours 14 / 15 now also have font 2 (16 x 16 letters, rows 80 - 143 of a colour), filling the rest of the grey page.
- Checked on top of 0.261.0: RANKING > ARCADE, VIEW ENTRY DATA (Dan's save: no crash, the graph drawn), ENTRY MODE's DATA slot cursor (one box a press), World Tour LOAD GAME with and without a save (LOAD DATA shown, Circle back to the START MENU), EDIT MODE with no World Tour save (no crash, 9999 points), DRAMATIC BATTLE's HOST / GUEST (GUEST grey, down / up ignored, Cross hosts).

## 0.261.0
### For players
- **Repairs to the readability pass:** RANKING > ARCADE no longer hangs. The routines behind the World Tour LOAD GAME screen, EDIT MODE and the save dialogs that the clean-up had changed are back as they were. A clean-up tool used in 0.244.0 - 0.252.0 had removed register writes that some routines exist for. Every routine and helper it changed that way is now back to its earlier text.
- **Section F of the readability pass is finished:** the last 511 short routine ends left 92 numbered files for the files of the characters, objects and screens they belong to.

### Technical
- The readable-pass tidy (C:\_Notes\decomp-tools\readable\tidy.py) dropped every write to s0 - s7 / fp. A routine's whole point can be such a write (a tail restoring its caller's registers, a helper leaving values in s0 - s7 for the code it returns into). Static helpers are not tested on their own, and routines that failed the snapshot test went back to their old text while still calling tidied helpers. Repairs:
  - every static helper the tidy changed in batches 38 - 104 is back to its pre-tidy text (843 helpers, 1,157 copies after the moves; `text_map` behind 0x088C033C was the RANKING hang, `kicks_start_select` broke a fight from frame 3,512);
  - the 319 routines in the fix thread's scan against 0.237.0 (C:\_Notes\fix\tidy-suspects-main-0.259.0.txt; `polygon_queue` 0x089E0F0C is left to fix/menu-bugs-0259), and 47 more section F routines whose bodies write fewer of s0 - s7 / fp than before the tidy, are back to their pre-tidy text, among them save/dialog.c's seven, option_mode.c's 0x088CC8A4 and fight_round.c's `grid_menu_step`;
  - restored routines call their own batch's helpers (the `_tailsNNN` copies the moves made), not a same-named helper from another batch.
- tidy.py now drops a saved-register save / restore pair only when the routine writes that register nowhere else, and drops no other saved-register write.
- Plan batches 98 - 104 (section F's end): `object/batch_tails542.c` to `batch_tails639.c` (92 files) are gone, so every `object/batch_tails*.c` file is gone. In `object/draw_kinds.c` the moved flipped scale pair is `FLIP_SCALE_X` / `FLIP_SCALE_Y` (`SCALE_X` + 8 / `SCALE_Y` + 8).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Readable pass: 9,997 functions without register code (67.18%; the repairs only restored code that was already register-level), 13,080 in named files (87.90%, up from 12,569).
- Checked on top of 0.260.0: parity identical in 38 scenarios.

## 0.260.0
### For players
- **ITALIANO's pictures:** the MODE MENU's tiles (and NETWORK's menu's) are lettered in Italian, in the tiles' own letters and colours; NETWORK's menu descriptions, the ENTRY MODE's help lines and questions, and the ENTRY DATA view's "You do not have ISM-PLUS." are in Italian too. In English they are the game's pictures, as before.
- **Button prompts:** "PREMI X PER USCIRE" and the other prompts with a button in them keep the button in its gap in every language (it sat over the P of PER).
- **START MENU:** World Tour's LOAD GAME / NEW GAME / EXIT highlight is as wide as the longest row, so NUOVA PARTITA fits.

### Technical
- `translations.c`: a gap of three spaces or more in a translated text is put where the English one is (the game draws a button's picture there) instead of re-centring the text; the START MENU's highlight piece (kind 0x11, type 3) widened to its rows; `translations_id_own` (an id's line in the language only).
- `translations_menu.c`: captions, pictures drawn as text only in a language that has their lines: the ENTRY MODE's (sprite set 18, kind-0x85 objects, the picture by their animation) and the ENTRY DATA view's ISM-PLUS message (set 29, kind 0x7E); NETWORK's menu descriptions (pictures 15 - 18 of the MODE MENU's run); `A3MX_DUMP_DESC` also writes every picture of each sprite set in use.
- `tiles.c`: `tiles_retitle_frame` letters the MODE MENU's tile pages (and their video-memory copy) by `mode_menu_tiles.<name>`, keeping the game's tiles to put back and to lift the font from; long names closed up to fit.
- `tools/data/pictures.txt`: `[entry_mode]`, `[entry_data]`, `[mode_menu_tiles]` and NETWORK's descriptions transcribed; `tools/data/limits.txt`: the ENTRY box (29 letters).
- Checked on screen in Italian: the START MENU, the ENTRY screen's tabs, the ENTRY DATA view (with a copy of a real save), the MODE MENU and NETWORK's menu; English unchanged. Parity identical: mode_menu, option_tour.

## 0.259.0
### For players
- **ITALIANO, the whole story:** every character's pre-fight dialogue (the rival and boss talks before and after each fight) and every ending are in Italian, typed out as the English is, each line centred where the English sat. The network screens' messages are in Italian too. With the win quotes, intros and profiles from 0.257.0, all of the story text is now translated.

### Technical
- `assets/translations/italiano.txt`: the `story.characters.*.bio.*` sections (933 lines), the `story.characters.*.ending.*` sections (the endings shared by two characters, such as Shin Akuma's and Akuma's, are translated once, by their English) and `story.screens.network_s.00`. Each line has at most two lines of 32 letters (`tools/strings.py --check ITALIANO`: 0 problems). The only English left in ITALIANO is names, abbreviations and numbers (TURBO1, S.COMBO1 LV1, the profiles' measurements).
- `docs/TRANSLATIONS.md`: what ITALIANO covers and what is still to do.
- Checked: Ryu's Arcade run in Italian (the talk with Ken before and after the fight) and Ryu's ending, every line typed out in full before the scene moves on.

## 0.258.0
### For players
- **The launcher in Italian:** Build / Run has a **Language** row under GPU: English (US flag, the default) or Italiano (beta) (Italian flag). Choosing one switches the whole launcher's text at once (tabs, buttons, tooltips, the download and report windows) and starts the game in the same language: it is the game's own EX. SETTING > EX. DISPLAY > LANGUAGE, so a language chosen in the game shows on the launcher after it closes.
- **Enhanced saves and Extra menus are always on:** the Extensions tab no longer has them; it keeps PSP original and Local multiplayer.

### Technical
- `src/launcher/lang.h` / `lang.cpp`: the launcher's text through `tr()`, looked up by its English in `assets/translations/launcher/<language>.txt` (`name =`, `flag =`, then `"English" = "translation"` lines; an ImGui label's `##id` is kept); `tr_list()` for the combos. Every visible string in `launcher.cpp` goes through it; the console stays in English. The language is kept in `launcher.ini` (`language=`), read back from `a3mx.cfg` at start and after each run.
- `assets/translations/launcher/italiano.txt`: 334 of the launcher's 358 strings (the rest are names, numbers and paths).
- `icons.cpp`: `draw_country_flag` (us, it, jp, eu), the Italian flag new.
- The game: `--language NAME` (`main.c`), as EX. DISPLAY's LANGUAGE sets it, applied once `a3mx.cfg` is read (`settings.c`, `rt_language_arg` in `translations.c`) and so kept there. The launcher passes it on every Run (not with PSP original).
- `ext_features.h`: `saves` and `menus` are `WHERE_BUILT_IN` (on with the extensions); `--features -saves` / `-menus` still turn them off for tests. A `feature.saves=0` / `feature.menus=0` left in `launcher.ini` is ignored.
- `tests/launcher_strings_test.py` (ctest `launcher_strings`): each translation's English is still the launcher's, its formats kept; `--missing` lists what a file leaves out.
- `tools/screenshots.py`: the launcher started with `--root .`, so the console shows no full path; the dark, light and Extensions screenshots taken again.
- Checked: the launcher built and drawn in both languages (Build / Run and Extensions).

## 0.257.0
### For players
- **ITALIANO, the story begins:** every character's win quotes, the Arcade intros and the profiles (PERSONAL DATA: the labels and countries) are in Italian, typed out as the English is, each line centred where the English sat. The pre-fight dialogue and the endings come next.
- **ITALIANO, more of our menus:** EX. FIGHTERS' rows and descriptions, BUTTON CONFIG's actions (MOSSA1 D and so on), and OPTION MODE's tiles (OPZIONI GIOCO, GIOCATORI, SCHERMO, IMPOST. EX., SALVA/CARICA, ESCI), lettered in the MODE MENU font.

### Technical
- `tools/strings.py`: the archives' text into `strings.txt`: each text entry's 128-byte records (`story.<folder>.<entry>.<n>`, the record's two lines joined by `\n`) and the profiles' 18-byte lines (`profile.<folder>.<n>`), 2,338 distinct; `--check` holds each story line to 32 letters and two lines, a profile line to 17.
- `translations.c`: `translations_story`, around 0x08886EE4 (`object/screen_steps.c`, counter_start: the typewriter's start): when the language has the record's text, the object's +44 is pointed at a record of ours (count, then each line's x and letters), each line centred on the English first line's middle; one record per cache slot, so they stay put while typed. `A3MX_TEXT_LOG` lists the records too ("story").
- `exsetting.c`: EX. FIGHTERS' rows written out whole (no macro), so each text is one string; OPTION MODE's tiles lettered again when the language changes. `tiles.c`: a tile's text in the language chosen.
- `assets/translations/italiano.txt`: about 1,040 lines (the profiles by rule: labels and countries; numbers and units as they are).
- Checked: an Arcade intro and profile, OPTION MODE's tiles and EX. FIGHTERS in Italian on screen.

## 0.255.0
### For players
- Nothing changes in the game. A player's download still keeps its ISO in `imports/psp/` and its tools beside the launcher.

### Technical
- **Discs and tools shared by several checkouts:** two environment variables name folders every checkout can use, so the ISOs and `.tools/` no longer have to be copied into each one. With neither set, everything is as before. docs/BUILDING.md, "Several checkouts: shared discs and tools".
- `A3MX_IMPORTS_DIR`: a folder holding `psp/` and `ps2/`, looked in before the checkout's own `imports/`. Read by `tools/extract_assets.py` (`imports_dirs`, so `build.cmd` / `build.sh` too), `tools/anthology.py` (`iso_dirs`) and so `anthology_hawk.py` / `_hud.py` / `_numbers.py` / `_d06.py`, and the launcher (the empty ISO field's pick, the hint under it and **Browse...**'s starting folder for both discs).
- `A3MX_TOOLS_DIR` (the tools scripts and CMake's SDL3 already read it) is now read by the game too: librashader is looked for in its `librashader/` (and in it directly) after `--librashader`, `A3MX_LIBRASHADER` and beside the game, before `.tools/` beside the work folder; FILTER's shaders come from its `slang-shaders/` when that folder exists and neither `--shaders` nor `A3MX_SHADERS_DIR` is given (`shader_gl.c`, `shader_list.c`).
- The launcher no longer clears `A3MX_TOOLS_DIR` for the build when Paths' **Build tools** is empty: the variable it started with is the default (shown as that row's hint), and the game, the Dependencies tab and Get librashader use the same folder.

## 0.253.0
### For players
- **GAME OPTION on two pages, with help under every row:** page 1 has DIFFICULTY, TIME, ROUNDS, DAMAGE, SPEED and S.C. GAUGE, page 2 MODE SELECT, PLAYER SIDE, BGM VOLUME and S.E.VOLUME, both ending with DEFAULT and EXIT. L / R turn the page anywhere, and so do left / right on DEFAULT and EXIT, as on EX. SETTING; the page number and side arrows show there is another page. DEFAULT still resets every row on both pages.
- **SCREEN SETTING and SAVE LOAD explain their rows too:** a two-line description of the row under the cursor, as EX. SETTING and PLAYER CONFIG have. On SAVE LOAD the SAVE / LOAD / DELETE / IMPORT / EXPORT messages show in the description's place for five seconds.
- **ITALIANO:** all the new descriptions.

### Technical
- `src/extensions/gameoption.c` (new, feature menus): wraps GAME OPTION's frame (0x088B82E4, now `SFA_FUNC_WRAPPED`) and text (0x088B8894, moved from `exsetting.c`). The option context's + 7 stays the game's row, so the game's own handlers change the values; up / down and the page turn are handled here, with the game's sound and repeat. Page 1's rows keep the game's places, so the stars and TIME's no-limit (pictures) stay on their rows; on page 2 `exsetting_attack_picture` hides them and `exsetting_green_bar` moves the game's bar to the row's place.
- `screensetting.c` and `exsetting.c` (SAVE LOAD): one `menu_description` a row. The texts are in the C source, so `tools/strings.py` picks them up: new section `[game_option]` in `tools/data/strings.txt`; SCREEN SETTING's are `screen_setting.*`, SAVE LOAD's `ex_setting.*`. `tools/strings.py --check ITALIANO`: 0 problems.
- docs/TRANSLATIONS.md and docs/SAVES.md: the descriptions.

## 0.252.0
### For players
- **More of the game's code sits with the thing it belongs to:** another 1,633 short routine ends moved out of 62 numbered files into the files for the characters, objects and screens they belong to. Nothing plays or looks different.

### Technical
- Plan batches 75 - 97 (section F): `object/batch_tails478.c` to `batch_tails541.c` (62 files) are gone. As in 0.244.0 and 0.249.0, each routine went to the file of the nearest named routine below it in the program, the routine it is the end of.
- Before moving, each file went through the readable-pass tools. A routine whose tidied text failed to build, or differed from the original in the snapshot test, kept its old text. Most of these tails read the caller's saved registers or frame and stay register-level.
- tools/progress.py: a one-line function's body ends on its own line. Before, it ran on to the next `}` at the start of a line, so helpers placed after a one-line routine counted against it. With the fix the readable count was 9,953 before these batches and is 9,984 after.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Readable pass: 9,984 functions without register code (67.09%), 12,569 in named files (84.46%, up from 10,936).
- Checked on top of 0.250.0: parity identical in 38 scenarios. Snapshot test, 200 cases each, on every routine that changed text: all identical.

## 0.250.0
### For players
- **The pause menu is wider, in every language:** its panel and highlight bar are as wide as the longest row needs in the language chosen, with a letter's room to spare each side, and never narrower than before. In English the box is a little wider than the PSP's (the room is the same for every language), so CONFIG TASTI and the like sit well inside it.
- **The MODE MENU's description box is a row taller** while its lines are text (every language, English too), so the second line no longer touches its bottom edge. With the pictures (PSP original) it is the PSP's.
- **Our menus follow a translation's length:** the values' column and the Cross symbol move along for longer names (SCREEN SETTING's FILTRO and ANTEPRIMA no longer run into their Cross).
- **FILTER's descriptions and messages translated** (the filters' names and categories stay as they are, being names); in Italian, NO DATA is VUOTO (empty), short enough for its slot.
- **The version number only on EX. SETTING's pages:** PLAYER CONFIG no longer shows it.
- **ITALIANO, FREE BATTLE's select screen:** SPEED: and STAGE: are VELOC: and LIV:, as long as the English, so they no longer run into their values; that font has no full stop either (VELOC.: showed an arrow).

### Technical
- `menulist.c`: `menu_popup_width()` measures each row in English and in the language chosen (`translations_text_of`), the longer of the two; `MENU_POPUP_PAD` 16 -> 40.
- `menulist.c`: a row's label measured as drawn (`translations_text_of`) for the values' column and the Cross; `screensetting.c`: FILTER's and PREVIEW's Cross after the longer translated name.
- `translations_menu.c`: the bar's box (the MODE MENU's piece type 0x1B, kind 6 in the list at 0x092E2B88) gets height 66 at +26 (half pixels; the game's 64) while our lines are shown, and 64 again with the pictures.
- `tools/strings.py`: `source_lower FILE` reads sentences written in lower case and drawn in capitals (FILTER's descriptions in `shader.h`, section `filter`); `snprintf` lines are read too (FILTER's messages); a place in `limits.txt` has its own width instead of the 32 (`letters "*"`: any). `filterscreen.c`: the description and message looked up as drawn (`translations_text_of`) before they are cut or scrolled.
- `tools/data/limits.txt`: FREE BATTLE's SPEED: and STAGE: (6 letters, no full stop).
- `pausefilter.c`: the panel and bar are sized by `popup_w()` for every pause menu, not only when FILTER or PREVIEW changes its rows.

## 0.249.0
### For players
- **More of the game's code sits with the thing it belongs to:** another 1,440 short routine ends (the last steps of the characters', objects' and screens' longer routines) moved out of numbered files into the files for those characters, objects and screens. Nothing plays or looks different.

### Technical
- Plan batches 55 - 74 (section F): `object/batch_tails458.c` to `batch_tails477.c` (20 files of 72 routines) are gone. As in 0.244.0, each routine went to the file of the nearest named routine below it in the program, the routine it is the end of.
- Before moving, each file went through the readable-pass tools. 47 more routines read without register code. A routine whose tidied text failed to build, or differed from the original in the snapshot test, kept its old text. These later tails mostly read the caller's saved registers or frame, so most stay register-level.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Readable pass: 9,846 functions without register code (66.16%), 10,936 in named files (73.49%), up from 9,799 and 9,496.
- Checked on top of 0.248.0: parity identical in 38 scenarios. Snapshot test, 200 cases each, on every routine that changed text: all identical.

## 0.248.0
### For players
- **Centred in any language:** the pause menu's rows (CONFIG TASTI and the like), and any other text the game centres on the screen, are centred by the translation's length, as the headings already were.

### Technical
- `translations.c`: the re-centring covers every font with a known letter width (fonts 0 - 5: 8, 8, 16, 12, 16, 16; the pause menu is font 3) for text the game centres on x 0xC0 by its English, not only font 2.

## 0.247.0
### For players
- **ITALIANO, the pause menu fits:** its rows are short enough for the pause box and its highlight, and have no full stop (the pause menu's big font has none, so "CONFIG. TASTI" showed an arrow): CONTINUA, CONFIG TASTI, FILTRO, MENU MODI, and SCHERMO / GIOCATORI for PREVIEW's way back; SI for YES.

### Technical
- `tools/strings.py --check LANGUAGE` (new): reports a translation's lines that won't fit: over 32 letters, or, for the English strings `tools/data/limits.txt` lists, longer than their place allows or using a character their font hasn't. First limit: the pause menu (14 letters; capitals, digits and spaces). ITALIANO passes.

## 0.245.0
### For players
- **ITALIANO:** the game's menus in Italian, the first translation (for testing; the maintainer reads it). Choose it on OPTION MODE > EX. SETTING > EX. DISPLAY > LANGUAGE, which now lists ENGLISH and every file in `assets/translations/`. It covers the text the game itself holds (the menus and their values, OPTION MODE, training, results, rankings, the network screens and the title) and the MODE MENU's descriptions. Not yet: the win quotes, bios, intros and endings, the project's own menus (only their EXIT, ON and OFF change), and the other pictures with words (the MODE MENU's tiles).
- **The MODE MENU's descriptions are text now, in English too:** on the PSP they are pictures. They are drawn as text in their place, in the language chosen, in the game's own 8 x 16 letters, white with a dark edge (as the 2X DRAMATIC BATTLE bar was first drawn), a pixel lower than the pictures were. The pictures stay with the extensions off (PSP original).
- **The game's English text** is now written from your disc into `assets/us/strings.txt` (by the build, or `python tools/strings.py`), one id per string, for translations to use. How to add a language: docs/TRANSLATIONS.md.
- **Our own menus in the language too:** EX. SETTING's pages, their descriptions, SCREEN SETTING's extra rows and PREVIEW's PRESS (SELECT) TO JOIN (centred by its translated length). Not yet: the rows put together from pieces (EX. FIGHTERS' 1P HEALTH and the like).
- **Headings stay centred** in a translation (OPZIONI and the other titles).

### Technical
- `tools/strings.py` (new): reads the US program (`work/boot.elf`) and writes `assets/us/strings.txt`, every string in the ranges of `tools/data/strings.txt` (22 sections, 461 strings), the project's own text from our menus' source files (`source` lines: `exsetting.c`, `cheats_unlocks.c`, `screensetting.c`, `filterscreen.c`, `pausefilter.c`, `preview.c`), ids made from the section and the English. `tools/extract_assets.py` runs it; `tools/build.py` runs it again when `tools/data/strings.txt` changes. `--survey` lists logged strings no range covers.
- `translations.c`: `A3MX_TEXT_LOG=FILE` writes each string a hook sees (address, caller, text), which is how the ranges were found (15 scenarios plus the decompiled code's calls to 0x0880A6CC); the LANGUAGE row's list (`assets/translations/*.txt`) and its choice (`translations_choose`, kept as `language=`).
- `translations.c`: a font-2 heading centred on x 0xC0 by its English is re-centred by its translation's length; `translations_text_of()` gives our code a string's translation to lay out by (`preview.c`).
- `exsetting.c`: LANGUAGE is a live row (greyed without a translation or with the feature off).
- `translations_menu.c` (new): the MODE MENU bar's words object (kind 0x82, picture 0x18 + n at +84) moved out of sight (+22) while `strings.txt` (or the language) has `mode_menu.<mode>_1` / `_2`, the lines drawn from font 1 on page 0x3C after the text pass (`selectscreen.c`); `A3MX_DUMP_DESC=FOLDER` writes the pictures (how the 15 were matched to their modes). `translations_id()` gives an id's translation for such text, or its English from `strings.txt`.
- `tools/data/pictures.txt` (new): the descriptions' English, transcribed (the only English typed into the repo: the disc has it as pixels), copied into `strings.txt` by `tools/strings.py`; `build.py` rewrites `strings.txt` when either list or the tool changes.
- `assets/translations/italiano.txt`: 415 lines, one per distinct English string (the game's menus and ours) and the 15 descriptions' 30 lines, written by the project from the English ids (no other translation used). No accented letters in the fonts: accents as apostrophes (DIFFICOLTA').
- Checked: the title, OPTION MODE's heading, GAME OPTION, PLAYER CONFIG, EX. SETTING's pages, the MODE MENU and the pause in Italian (headless, software renderer); LANGUAGE switching both ways on EX. DISPLAY.

## 0.244.0
### For players
- **More of the game's code sits with the thing it belongs to:** 2,545 short routine ends (the last steps of the characters', objects' and screens' longer routines) moved out of numbered files into the files for those characters, objects and screens. Nothing plays or looks different.
- **A build warning is gone:** `PALETTES_DIRTY` was defined twice in `gfx/palettes.c` with different spellings of the same address.

### Technical
- Plan batches 38 - 54 (section F): `object/batch_tails439.c` to `batch_tails457.c` (17 files) are gone. Each routine went to the file of the nearest named routine below it in the program, the routine it is the end of: mostly `object/effect_steps.c`, `fighter/move_ticks.c`, `fighter/move_starts.c`, `fighter/counters.c`, `object/object_steps.c` and `fighter/landings.c`, among about 80 files.
- Before moving, each file went through the readable-pass tools (calling helpers made plain calls, saved-register and frame bookkeeping taken out, argument stores nothing reads dropped). 242 more routines read without register code. A routine whose tidied text failed to build, or differed from the original in the snapshot test, kept its old text.
- The routines that read the caller's saved registers or frame (most of these tails) stay register-level by nature.
- 60 repeated `#define`s left by earlier moves were dropped (59 identical repeats, plus `PALETTES_DIRTY`).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- The snapshot test's RAM snapshot (arcade_fight, frame 4600) was made again.
- Readable pass: 9,799 functions without register code (65.85%), 9,496 in named files (63.81%), up from 9,557 and 6,951.
- Checked on top of 0.242.0: parity identical in 38 scenarios. Snapshot test, 200 cases each, on every routine that changed text: all identical.

## 0.242.0
### For players
- **EX. DISPLAY:** SCALED ENDINGS is now called WIDESCREEN ENDINGS (the same option: the endings fill the 16:9 screen in WIDE NATIVE). Your setting is kept.

### Technical
- The row's label (`exsetting.c`) and the feature's title (`ext_features.h`: "Widescreen endings (WIDE NATIVE)") renamed, and the docs with them. The feature's name (`scaled_endings`, `--features`) and its a3mx.cfg key (`scaled_endings=`) stay as they were, so saved settings and test scripts still work.

## 0.241.0
### For players
- **Translations, the groundwork:** the game can now draw its text in another language from a plain text file, `assets/translations/<language>.txt`, chosen with `language=` in `a3mx.cfg`. There are no translations yet and nothing changes while the language is English (the default). How the files look and how to add one: docs/TRANSLATIONS.md.

### Technical
- `src/extensions/translations.c` (new feature `translations`, built in): reads the English table `assets/<region>/strings.txt` (to come from `tools/extract_assets.py`) and the chosen translation, pairs them by id (`section.name = "text"`, no addresses), copies the translations into our own memory (`rt_alloc_ext`) and looks each string the game asks for up by its English text (a hash table). `A3MX_LANGUAGE` picks a language for one run.
- The hook pattern: `SFA_FUNC_WRAPPED(addr, name, translations_...)` on a function that takes a string, the wrapper swapping the string argument before the game's code runs. First site: 0x0880A6CC `game_text` (`text/queue.c`), every text a screen asks for. The sites still to hook are listed in docs/TRANSLATIONS.md.
- `settings.c`: `[ex setting] language=`, written only once one is set. `.gitignore`: `assets/translations/` is committed.

## 0.240.0
### For players
- **Classical versions (ALPHA2 / ALPHA2G in blue):** no supers any more, as Hyper's Classical characters have no super gauge (the meter stays empty, as for S-ISM D). Their ALPHA2 / ALPHA2G writing at the bottom now stays from round 2 on.
- **VS screen:** the 2 in ALPHA2 and ALPHA2G is drawn like Hyper's (a round top, then a diagonal down to the base).
- **Super finish colours** (the background behind a super or custom combo KO):
  - **ALPHA PRESENTATION** (new, EX. ANTHOLOGY, ON by default): ON, an ALPHA / ALPHA2 / ALPHA2G super finishes in Hyper's yellow, white and orange, an ALPHA2 / ALPHA2G custom combo in Hyper's blue; OFF, A-ISM's green and V-ISM's purple.
  - **S-ISM PRESENTATION** ON: S-ISM A in X-ISM's red, B in Hyper's blue, C in A-ISM's green (D has no supers; a cherry blossom pink is ready for it). OFF: A-ISM's green.
  - **I-ISM** (an entry) with ISM PRESENTATION ON: a new sandstorm in the I-ISM wipe's yellows; OFF: A-ISM's green.
- **S-ISM A, B, C, one bar as in Hyper** (the maintainer's description): a super only once the bar is full, and any super empties it (A-ISM's levels let one go from 48 and kept the rest).
- **S-ISM C:** the Alpha counter is A-ISM's input only (forward, a punch and its kick, while blocking), needs the full bar and empties it; push block is two punch or kick presses in quick succession (or together) while blocking, no forward needed.
- **S-ISM B:** super cancels from normal moves too, not only specials.
- **MODE SELECT's carousel and the Survival-style TYPE boxes:** the S-ISMs now come in the order D, C, B, A, so CLASSIC sits next to S-ISM D.

### Technical
- `anthology_rules.c`: `no_meter()` (S-ISM D, ALPHA2C, ALPHA2GC) for meter_gain 0x0886CA2C (meter held at 0) and the super gauge test 0x0886C6EC.
- `anthology_rules.c`: the super finish's colours (0x0887EDD8 / 0x0887EF10 / 0x0880B74C wrapped): the game's own cycles started at their rows (A-ISM green 0x54, X-ISM red 0x38, V-ISM purple 0xA8), ours (`super_finish.bin`: Hyper's yellow and blue from zero9's colour records 0x11B - 0x152, our sandstorm and blossom) put in palette line 0x3F each frame; `A3MX_FINISH_TEST=yellow|blue|sand|blossom` forces one (to look at it). `rt_alpha_presentation` (a3mx.cfg `alpha_presentation`).
- `anthology_select.c`: a side whose bottom HUD element the game hides (a Classical fighter from round 2 on: picture hidden, y 0) takes the other side's slide-in, or none; the VS labels' "2" glyph redrawn.

## 0.239.0
### For players
- **Fixed:** the PREVIEW's pause (SCREEN SETTING > PREVIEW, PLAYER CONFIG > PREVIEW) went to the MODE MENU on its last row's YES, though the row reads SCREEN SETTING or PLAYER CONFIG. It goes back to that screen again, with its cursor on PREVIEW.

### Technical
- The readable rewrite of the pause menu's frame (`hud/menu_screen.c`, 0x08834D00, 0.223.0) calls 0x088325DC without the original's return address, which `preview.c` used to tell the pause's YES from other ways out. The pause now sets `pause_menu_yes` around that call, and `preview_back_to_mode_menu` reads it instead.

## 0.237.0
### For players
- **The last of the game's library is in named files:** the graphics side (the display list, the screen, its fade and background, the frame's draws), the sound side (the sound core and its voices, the output channels, the sound thread and the music stream), and the game's own C library (the soft-float arithmetic, powf, sqrt, printf, malloc and atexit). The game's 880 one-line routines and the library's frame ends are in named files too. Nothing plays or sounds different.

### Technical
- Plan batches 31 - 35, section D: the last 40 `object/batch_lib*.c` and `batch_float*.c` files are gone (332 functions). They went into three new files, `syslib/display_list.c`, `syslib/sas.c` and `syslib/system.c`, and into `syslib/draw2d.c`, `syslib/draw2d_draws.c`, `syslib/callbacks.c`, `syslib/tables.c` and `syslib/sound_calls.c`. The engine's parts went to `sound/voices.c`, `sound/sequencer.c` and `sound/engine.c`, and the save parts to `save/dialog.c`. The C library is now `libc/softfloat.c` plus two new files, `libc/math.c` and `libc/printf.c`.
- The library's small pieces read as C: the display list's commands, the sound core's guarded calls, the draws, the save dialog's answers, and the sound thread's flag and tempo. The routines that the PSP code enters part-way (loop ends, tails, the soft-float steps) keep their register-level steps and were moved as they were.
- Plan batch 36 (section E): `object/batch_shapes438.c` is now `object/one_liners.c`. Its thirteen meter checks go through one helper, `meter_at_least`.
- Plan batch 37, the start of section F: `object/batch_tails359.c` is now `syslib/frame_ends.c`. These are the ends of the library's longer routines and stay register-level by nature.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked on top of 0.236.0 (Hyper Alpha): parity identical in 38 scenarios.
- Snapshot test, 200 cases each: all identical, except where a case hands a made-up address, or where a routine entered part-way starts from random registers (the same happens with the code moved unchanged).

## 0.236.0
### For players
- **Hyper's own gauges for the ALPHA versions** (EX. ANTHOLOGY > ALPHA SELECT, needs the Anthology disc import): in place of Alpha 3's gauge, each older version shows the gauge Hyper Street Fighter Alpha gives it, taken from your disc:
  - **ALPHA:** Alpha 1's gauge, its big level digit, LEVEL and MAX; on AUTO one level only, with "AUTO 10" counting the blocks left under the health bar, crossed out once they are used up.
  - **ALPHA2, ALPHA2G:** Alpha 2's gauge, Gold in its own colours; on AUTO one level, in AUTO's colours, with AUTO under the health bar.
  - **Classical (ALPHA2C, ALPHA2GC):** no gauge, the version written in its place, as Hyper does.
  - The gauges pulse, dim during a super and in the pause, and Alpha 2's bar flashes during a custom combo, all timed from Hyper's own footage. Player 2's side is drawn as Hyper draws it, not just mirrored.
- **The older versions have no guard gauge**, as GUARD OFF (no guard crush), and on AUTO their super meter stops at one level, as in Hyper.
- **Shin Akuma** (SELECT held on Akuma): ALPHA SELECT now offers ALPHA2, ALPHA2G and ALPHA3 (Alpha 1 had no Shin Akuma), with each version's own numbers.
- **Each version's stun** now comes from Hyper too (with its damage, since 0.198.0), and Sagat's Angry Charge (Alpha 3's) is gone from the older versions.
- **Fixed:** PREVIEW and Free Battle fighters no longer take the version last chosen in Arcade (on the VS screen too).

### Technical
- `src/extensions/anthology_select.c`: the ALPHA gauges drawn from atlases (`AlphaAtlas`: `alpha_gauge.png`, `alpha2_gauge.png`, `alpha2g_gauge.png`, held past 32 MB with `rt_alloc_ext`), tile by tile as Hyper's object list places them (read from save states of the running game: x, tile, attributes; player 2's own tiles); pen 6 (outline) as a white mask drawn in the pulse's colour; dimming and flash by the gauge's change; the Classical writing; `anthology_fighter_choice` is ALPHA3 in Free Battle (mode 16).
- `tools/anthology_hud.py`: the atlases from X_DATA 546's tiles with colours from zero9's own tables (levels 0x6921A0 - 0x6922E0, the pulse 0xB66504); `tools/anthology_numbers.py`: the stun (+12) and Shin Akuma's versions (0x54 / 0x74); `tools/build.py` redoes the Anthology import when it makes something new (a revision in its stamp).
- `anthology_rules.c`: the guard as GUARD OFF (`anthology_guard_off` in object/hud.c's `part_guard`, guard damage kept at 0), AUTO's meter stops at 48, the version labels' fallback.
- docs/HYPER_ALPHA.md: each version's gauge, the AUTO and guard rules, the pulse, flash and dimming, and what they were read from.
- Checked headless (software renderer) against the maintainer's save states and videos; the black-screen route (Arcade, PREVIEW, Arcade) reaches the select.

## 0.235.0
### For players
- **More of the code made readable:** the sound. That covers the routines that play the fighters' voices, the menus' cues and the announcer, the game's queue of sound requests, the sound's thread, and the sound engine's voices and sequences. Nothing sounds different.

### Technical
- Plan batch 30, section C: `object/batch_sound131.c` - `sound134`, `sound413`, `sound423` and `batch_seq416.c` - `seq422` are gone (95 functions) into a new `sound/` folder: `sound/cues.c`, `sound/engine.c`, `sound/voices.c` and `sound/sequencer.c`. The meter's fill and change go to `fighter/meter.c`.
- The sound engine's routines that the PSP code enters part-way (loop ends and tails) stay close to the PSP code, register for register.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios, run one at a time.
- Snapshot test, 200 cases each: all identical, except where a case hands a made-up address, or where a routine the PSP code enters part-way starts from random registers.

## 0.234.0
### For players
- **Fewer out-of-memory stalls:** the extensions' big pictures and buffers (EX. SETTING, the grey font, the pad icons, the join wait, the stage strips, the ending stages and the Anthology select pictures) now live past the PSP's 32 MB, where a PSP-2000 has its second 32 MB, so they no longer take the room the game needs for its own tasks (the black screen after a PREVIEW fight).
- **The link's join-room menu reports its failures properly:** when joining a room failed, the wrong error code went to the routine that shows it.
- **More of the code made readable:** the rest of the select and VS screens, the link play (its sockets, worker, queue, handshake, input exchange, connection, disconnect, and the lobby's rules, room, pick and match screens), the fight's status display and the run's line, the super gauges, the menus' pieces, and a few fighter pieces. Nothing plays differently.

### Technical
- Plan batches 28 and 29, the end of section B: 46 more `object/batch_*.c` files are gone (135 functions), into four new files (`network/link.c`, `network/lobby.c`, `hud/menu_pieces.c`, `hud/status_display.c`) and `select/battle_display.c`, `select/screen.c`, `network/room.c`, `hud/health_bars.c`, `hud/menu_screen.c`, `task/fight_round.c`, `task/link_steps.c` and others.
- `rt_alloc_ext` (`platform/mem.c`) hands out 0x0A000000 - 0x0C000000; the extensions above use it (from the Hyper Alpha work).
- The lobby's player list stays close to the PSP code, since the PSP code enters it part-way.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios after each batch and with the memory move, run one at a time.
- Snapshot test, 200 cases each: all identical, except where a case hands a made-up address or a thread waits on the system.

## 0.233.0
### For players
- **More of the code made readable:** the program's start (the module's entry, the main thread, the C library's exit, the heap's first block, the wait for the disc and the first load), the select screen's slots, portraits, backgrounds and stage loading, the VS screen's objects, banner and fighter pictures, the arcade route and its rivals and bosses, the music's pace, the fight HUD's frame, and the link room's menus, kept names and packets. Nothing plays differently.

### Technical
- Plan batch 27: `object/batch_select3.c`, `select6`, `select8`, `select11`, `select12`, `select13`, `select14`, `select18`, `select21`, `select22`, `select27`, `select28`, `batch_boot393.c`, `boot427` and `batch_link356.c` are gone (69 functions) into `select/screen.c`, `select/battle_display.c`, `hud/menu_screen.c`, `task/fight_round.c`, `fighter/cpu_scripts.c`, `fighter/palettes.c` and others, and two new files: `task/program_start.c` (the start and end of the program) and `network/room.c` (the link's room).
- The select-screen and first-load code reads its per-list and per-slot tables through `select/slot_tables.h`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.232.0), run one at a time.
- Snapshot test, 200 cases each: all identical, except where a case hands a made-up address (the room's waiting menu then differs inside the session code it calls, the same with the original), a list with no end, or a thread that waits on the system. The main thread's parts and the program's exit are not snapshot-tested (they do not return); every parity scenario runs them.

## 0.232.0
### For players
- **More of the code made readable:** the VS screen (its start, names, portraits, name plates and banners), the select screen's portrait timer and buffers, textures and slot loading, leaving the select screen, a pad's buttons and their repeat, the mode screens' set-ups, panels and flashing palettes, the ticker, the pause menu's cursor, the side bands, the fighters' drawing order, and the link play: joining, leaving, receiving, the link thread, the thread that brings the wireless link up, and the settings exchange before a link match. Nothing plays differently.

### Technical
- Plan batch 26, the start of section B: `object/batch_net117.c`, `net124`, `net125`, `net281`, `net307`, `batch_select7.c`, `select10`, `select15`, `select16`, `select19`, `select20`, `select24` and `select25` are gone (58 functions) into `network/state.c`, `select/battle_display.c`, `select/screen.c`, `select/vs_slots.c`, `task/mode_menu.c`, `hud/menu_screen.c`, `hud/strips.c`, `input/pad.c`, `fighter/fighter_frame.c` and others.
- Every per-character table these read now goes through `select/slot_tables.h`, which gained `list_palettes_kept_at`, `list_tile_sets_at` and `slot_list_note_at`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.231.0), run one at a time; they run 56 of the 58 functions.
- Snapshot test, 200 cases each: all identical, except where a case hands a made-up address, a list with no end (the CPU's character picks loop on it, as on the PSP), or a thread that waits on the system.

## 0.231.0
### For players
- **More of the code made readable:** the last of the small character move leaves (super starts of one shape, grabs and counters by choice, dives, leaps, slides, rolls and repeats, held moves, entrances), the two-on-one fight's partners going down and coming back, a random opponent, the time as text, the trails, fades, the ending's camera pieces and more network leaves. Nothing plays differently.

### Technical
- Plan batches 24 and 25, the end of section A: `object/batch_steps9.c`, `batch_supers310.c` and `batch_tiny288.c`, `289`, `309`, `311`, `312`, `313` and `324` are gone (215 functions). New file: `fighter/move_leaves.c` (the small leaves under the move steps); the moves' starts went into `fighter/move_starts.c` (one shared "super allowed" check now serves every super of the usual shape), the rest into `task/fight_round.c`, `network/state.c`, `object/object_steps.c`, `fighter/trail.c`, `task/ending.c` and `hud/menu_screen.c`. The register-style frames, saved registers and return addresses these files carried are gone; the step handlers called through a table still get their object in s0.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.230.0), run one at a time; they run 12 of the 215 functions (most are character moves no scenario plays, so the snapshot test is their check).
- Snapshot test, 200 cases each: all identical, except where a case hands a made-up address (a two-on-one record outside memory, a column count in the millions, a checksum over 140 MB).

## 0.230.0
### For players
- **More of the code made readable:** the ad hoc link closed and its threads ended, the network menu's option texts and animations, text records, the pause menu's values, more CPU script checks, the trails of fighters 3 and 4, a fighter's slot marks, the line-up's fade, and more of the ending's and the intro's object steps. Nothing plays differently.

### Technical
- Plan batch 23: `object/batch_steps6.c`, `batch_steps7.c` and `batch_steps8.c` are gone (74 functions) into `network/state.c`, `network/menu.c`, `hud/menu_screen.c`, `fighter/cpu_scripts.c`, `fighter/state.c`, `fighter/trail.c`, `task/fight_round.c`, `task/ending.c` and `object/object_steps.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.229.0), run one at a time; they run 59 of the 74 functions.
- Snapshot test, 200 cases each: all identical, except a script count given a made-up fighter address and the two thread enders (they wait on the system, so parity is their check).

## 0.229.0
### For players
- **More of the code made readable:** the many small steps of the intro's, menus' and stage pieces (moving, sliding, swinging, counting down, starting with an animation), the ending's object steps, the ad hoc link's flags and connection, the network session's members, the CPU's script checks by ISM and health, and a fighter's layout record. Nothing plays differently.

### Technical
- Plan batch 22: `object/batch_steps4.c` and `batch_steps5.c` are gone (89 functions). New file: `object/object_steps.c` (the small object steps); the rest went into `network/state.c`, `fighter/cpu_scripts.c`, `fighter/state.c`, `task/fight_round.c` and `task/ending.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.228.0), run one at a time; they run 68 of the 89 functions.
- Snapshot test, 200 cases each (script commands fewer): all 89 identical.

## 0.228.0
### For players
- **More of the code made readable:** the fight HUD's health bars, the rankings (a name written into them and the ranking screen's rows), the fight's name plates, the pause menu's texts, the fighters pushed apart, the hit checks between objects, the network menu's rows, items and status line, ad hoc matching, the select grid's boxes, a round's results scored, a credits-style text scroller, banners fading, and many small object and record steps. Nothing plays differently.

### Technical
- Plan batch 21: `object/batch_steps2.c`, `batch_steps3.c`, `batch_steps15.c` - `batch_steps27.c` and `batch_steps31.c` are gone (98 functions) into the files they belong with: `network/state.c`, `network/menu.c`, `task/fight_round.c`, `object/ranking.c`, `object/small_routines.c`, `hud/fighter_labels.c`, `hud/round_banner.c`, `fighter/hit_check.c`, `fighter/cpu_scripts.c`, `stage/objects.c`, `select/cursor.c` and others. New file: `hud/health_bars.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.227.0), run one at a time; they run 76 of the 98 functions.
- Snapshot test, 200 cases each (the script reader's caller 20): all identical, except `flock_by_row` given a made-up row past the table's nine (it reads on into the PSP code's saved registers).

## 0.227.0
### For players
- **More of the code made readable:** the network thread (its starts, loop and end, the room's name from the console's address), the network heap, the gauge's digits, a fighter's reset when free, the CPU levels for a versus fight, a round's end and its markers, the screen banners, pictures by slot, the fight frame's objects and a thrown piece with its shadow. Nothing plays differently.

### Technical
- Plan batch 20: `object/batch_steps10.c`, `batch_steps11.c`, `batch_steps12.c`, `batch_steps13.c` and `batch_steps14.c` are gone (82 functions) into the files they belong with: `network/state.c`, `task/fight_round.c`, `object/effect_steps.c`, `fighter/counters.c`, `fighter/cpu_scripts.c`, `fighter/handicaps.c`, `hud/bar_numbers.c`, `hud/round_banner.c`, `hud/icon_row.c`, `stage/objects.c` and others.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.226.0), run one at a time; they run 69 of the 82 functions.
- Snapshot test, 200 cases each: every function it can run identical (the network thread's starts and loop wait on the system, so parity is their check).

## 0.226.0
### For players
- **More of the code made readable:** more character moves that start behind a command check (with a frozen screen, by the gauge, from a full gauge), the stage pick in both directions, a throw check, a move's strength kept, and the pieces some moves bring out. Nothing plays differently.

### Technical
- Plan batch 19: `object/batch_moves294.c` and `batch_moves295.c` are gone (24 functions) into `fighter/move_starts.c` and `fighter/character_setups.c`; `object/batch_small441.c` (the smallest routines, many of them entered part-way through a PSP function, so they keep working on the registers) is now `object/small_routines.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.225.0), run one at a time; none of the scenarios runs the 24 rewritten functions (they need choices or moves the scenarios do not play), so the snapshot test is their check.
- Snapshot test, 200 cases each: all 24 identical.

## 0.225.0
### For players
- **More of the code made readable:** the counter out of a block (what it costs, every character's counter and its start), the move out of a guard, the paid escape, the strength and gauge such moves start with, the many character moves that start behind a command check, leaps, dives and runs in, the play clocks, and who is ahead on life. Nothing plays differently.

### Technical
- The rest of plan batch 18: `object/batch_moves257.c`, `batch_moves287.c`, `batch_moves290.c`, `batch_moves291.c`, `batch_moves292.c` and `batch_moves293.c` are gone (98 functions). New file: `fighter/counters.c` (the counters and the moves out of a guard); the rest went into `fighter/move_starts.c`, `fighter/character_setups.c`, `task/fight_round.c` and `task/ending.c`. The 28 counters and the 14 moves behind a check share one routine each.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.224.0), run one at a time; they run 3 of the 98 functions (the counters need a choice other than the default or a blocked attack, which no scenario plays: the snapshot test is their check).
- Snapshot test, 200 cases each: all 98 identical.

## 0.224.0
### For players
- **Back to 100% decompiled:** two small functions (a fighter's value by its health, 0x088FC444 and 0x08933350) were dropped by mistake in 0.220.0's rewrite, so the game quietly ran the static recompilation's copies of them and the progress bars showed 99.99%. They are hand-written C again, so the bars are back at 100%. Nothing plays differently.
- **More of the code made readable:** the two-on-one fight's partners at a round's start and their waits, a round's winner and who leads on life (with the handicap), the lists of opponents (at random, from the kind's table, in pairs), the rankings' level table and a kind's ten best, a block landing, the combo count's text, the camera lines' starts, a hit's damage by the move and state, a leap, a grab, a super's start, a link peer removed, and more screen pieces. Nothing plays differently.

### Technical
- `object/effect_steps.c`: `value_by_health_a` / `_b` (0x088FC444, 0x08933350) back; 14,881 of 14,881 functions decompiled again.
- The first part of plan batch 18: `object/batch_mid9.c`, `batch_mixed314.c`, `batch_mixed315.c`, `batch_mixed327.c` and `batch_mixed328.c` are gone (39 functions), split by what each function does into `fighter/partners.c`, `fighter/round_setup.c`, `fighter/guard.c`, `fighter/hit.c`, `fighter/move_starts.c`, `fighter/step_choosers.c`, `fighter/character_setups.c`, `task/fight_round.c`, `task/ending.c`, `hud/fighter_labels.c`, `hud/round_banner.c`, `hud/bar_numbers.c`, `object/ranking.c`, `object/screen_pieces.c`, `object/effect_steps.c` and `network/state.c`. The four fighters are read through `fighter_at()` (`select/slot_tables.h`).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.223.0), run one at a time; they run 10 of the 41 functions (the rest belong to modes and moves the scenarios do not reach, so the snapshot test is their check).
- Snapshot test, 200 cases each: all 41 identical.

## 0.223.0
### For players
- **More of the code made readable:** the game's random numbers, a hit's push spread and score, the fighters' routine tables and first state, the computer's first script and more script commands, a team's input and pad byte, the press counters, the object lists run each frame, objects cleared for reuse, the next round's flags, the ending's timed lines and camera, name swaps for the rankings, mask pictures, an object's next frame, and many screen pieces, panels and particles. Nothing plays differently.

### Technical
- Plan batch 17: `object/batch_mid4.c`, `batch_mid5.c`, `batch_mid6.c`, `batch_mid7.c` and `batch_mid8.c` are gone (89 functions), split by what each function does into `object/screen_pieces.c`, `object/effect_steps.c`, `object/lists.c`, `object/pool.c`, `object/animation.c`, `object/mask_layer.c`, `object/ranking.c`, `misc.c`, `fighter/buttons.c`, `fighter/cpu_scripts.c`, `fighter/fight_reset.c`, `fighter/round_setup.c`, `fighter/hit.c`, `fighter/step_choosers.c`, `hud/bar_numbers.c`, `hud/round_banner.c`, `select/battle_select.c`, `task/boot.c`, `task/ending.c` and `task/fight_round.c`.
- The fighters read by side (the team input and pad byte, the routine tables, the next round's flags, the random fighters) go through `fighter_at()`, and the mask pictures' list through `list_pictures_at()` (`select/slot_tables.h`).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.222.0), run one at a time; they run all 89 functions.
- Snapshot test, 200 cases each: all identical; the script commands are checked up to where the script reader 0x0887A10C runs out of stack on its own.

## 0.222.0
### For players
- **More of the code made readable:** the computer's scripts (the first script and command, commands that test the opponent, the state word, the attacks it asks for), the fight resets, the fighters' panels counting down, the intro's pieces coming in, the ending's camera lines and texts, the ENTRY and option screens' pieces, the particle field, shots counted down and effects made beside or under an object. Nothing plays differently.

### Technical
- Plan batch 16: `object/batch_mid12.c`, `batch_mid2.c` and `batch_mid3.c` are gone (84 functions), split by what each function does. New file: `fighter/cpu_scripts.c` (the computer's scripts); the rest went into `object/screen_pieces.c`, `object/effect_steps.c`, `fighter/fight_reset.c`, `fighter/buttons.c`, `hud/fighter_labels.c`, `hud/round_banner.c`, `hud/bar_numbers.c`, `select/battle_display.c`, `select/battle_select.c`, `task/ending.c`, `task/fight_round.c` and `task/fight_screens.c`.
- The fight reset and the fight's objects reset read fighters 2 and 3 and the drawing order through `fighter_at()` (`select/slot_tables.h`).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.221.0), run one at a time; they run all 84 functions.
- Snapshot test, 200 cases each: identical after three fixes it found (the return address kept in three functions whose last call returns elsewhere: the screen step with the object lists, the ending's backdrop texts and its count before the fade-out); two differ only for a made-up object outside memory (0x08869A88, 0x088CEA34), and the script commands are checked up to where the script reader 0x0887A10C runs out of stack on its own.

## 0.221.0
### For players
- **More of the code made readable:** a hit's damage and the push it counts, the spark a hit leaves, whether a fighter may throw or gets up early, the guard count at a round's start, a fighter's life by mode, the score a hit gives and the score panel, the fighters' name panels with their win counts, the rankings' score entry, the select cursor's reset and the entries in the character grid, the ENTRY screen, some characters' own set-ups, the computer's aggression, the continue checks, the fight resets and the ending task. Nothing plays differently.

### Technical
- Plan batch 15: `object/batch_large3.c`, `batch_large4.c`, `batch_large5.c`, `batch_large6.c`, `batch_mid10.c` and `batch_mid11.c` are gone (59 functions), split by what each function does. New files: `object/entry_screen.c` (the ENTRY screen) and `fighter/character_setups.c` (characters' own set-ups); the rest went into `fighter/guard.c`, `fighter/hit.c`, `fighter/hit_sparks.c`, `fighter/hit_check.c`, `fighter/throws.c`, `fighter/knockdown.c`, `fighter/buttons.c`, `fighter/state.c`, `fighter/fighter_frame.c`, `fighter/fight_reset.c`, `fighter/round_setup.c`, `fighter/cpu_counter.c`, `hud/bar_numbers.c`, `hud/fighter_labels.c`, `object/screen_pieces.c`, `object/ranking.c`, `select/cursor.c`, `select/battle_display.c`, `task/ending.c`, `task/fight_round.c`, `task/mode_menu.c` and `task/title.c`.
- The four fighters' records are read through `fighter_at()` (`select/slot_tables.h`) in the new code (the stun gauge at a round part's start, character 0x1E's partner, the rankings' other player, the fight's two fighters paired, the special match).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.220.0), run one at a time; they run all 59 functions.
- Snapshot test, 200 cases each: all 59 identical except two that inherit what their callees already do with made-up data: 0x0885EB2C differs where 0x08862FF0 (the fighters pushed apart, unchanged) differs on its own, and 0x08879EB4 stops at case 11 where the script reader 0x0887A10C runs out of stack on its own (the 11 cases before are identical).

## 0.220.0
### For players
- **More of the code made readable:** the fighters' name plates at the start of a fight, entering a name for the rankings, how much damage a guard takes off and when a fighter chooses to guard, a fighter's state cleared for a new round, effects made beside a fighter, the pieces of the screens around a fight, special-move starts with their launch speeds, and more move and effect steps. Nothing plays differently.

### Technical
- The last seven files of plan batch 14: `object/batch_moves223.c`, `batch_moves234.c`, `batch_tiny8.c`, `batch_tiny9.c`, `batch_moves227.c`, `batch_moves228.c` and `batch_large2.c` are gone (102 functions). `batch_large2.c` is split by what each function does: two new files, `object/screen_pieces.c` (the screen pieces and the ISM name box) and `hud/fighter_labels.c` (the name plates and the four fighters drawn), plus `fighter/guard.c`, `fighter/round_setup.c`, `fighter/fighter_frame.c`, `object/ranking.c` (name entry, reading its side's pad through `pad_at()`) and `object/effect_steps.c`. The rest went into `fighter/move_starts.c`, `object/effect_steps.c`, `fighter/palettes.c`, `gfx/palettes.c`, `fighter/cpu_counter.c`, `network/state.c` and `fighter/commands.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.219.0), run one at a time; they run 97 of the 102 functions.
- Snapshot test, 200 cases each: all 102 identical after three fixes it found (the object steps keep s0 and their frame for the step they call, the meter gain by strength is not cut to 16 bits, the name box reads its owner's y where the PSP code does); two end the process in the original.

## 0.219.0
### For players
- **More of the code made readable:** the round-end pose (win, lose or draw by life), the guard stance, being launched into a knock-down and the heavy landing, a part character's homing effect and dash, win poses that depend on the opponent, specials that start only when allowed, special starts that charge the meter, a screen's timed way out, and more move steps. Nothing plays differently.

### Technical
- Seven more files of plan batch 14: `object/batch_moves206.c`, `batch_tiny28.c`, `batch_moves174.c`, `batch_moves218.c`, `batch_moves224.c`, `batch_moves149.c` and `batch_moves191.c` are gone (69 functions), into `fighter/move_ticks.c`, `fighter/move_starts.c`, `fighter/specials.c`, `fighter/knockdown.c`, `fighter/landings.c` and `task/fight_screens.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.218.0), run one at a time; they run 68 of the 69 functions.
- Snapshot test, 200 cases each: 68 of 69 identical; 0x0885D1F8 differs only for a made-up fighter pointer.

## 0.218.0
### For players
- **More of the code made readable:** what happens after a fight is over (where the game goes next, the fight's record, the next round), a knock-down by weight, getting up after a knock-down, being knocked out, the bounce after a hit lifting the opponent, a select screen's background, shot pairs with a voice, rolls and leaps, and more move steps. Nothing plays differently.

### Technical
- Seven more files of plan batch 14: `object/batch_moves164.c`, `batch_moves179.c`, `batch_tiny92.c`, `batch_moves185.c`, `batch_engine431.c`, `batch_moves162.c` and `batch_moves204.c` are gone (46 functions), into `fighter/move_ticks.c`, `fighter/landings.c`, `fighter/knockdown.c` and `hud/menu_screen.c`; `batch_engine431.c` (what comes after a fight, which the PSP code also enters part-way) moved as it is into a new `task/after_fight.c`, with the four fighters read through `fighter_at()` (`select/slot_tables.h`).
- The two creeps into the guard dash now share one routine.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.217.0), run one at a time; they run 45 of the 46 functions.
- Snapshot test, 200 cases each: all 46 identical. One step leaves a different v0 in one case, which its callers do not read.

## 0.217.0
### For players
- **More of the code made readable:** the palette copy every colour change goes through, throws (holds, launches, a part character's grab and landing), the block's second step, a held move, the menu cursor and a menu screen's countdown, the push between two fighters' boxes, a game mode's start and first screen, the lobby's pick under the cursor, special starts that charge the meter, and more move steps. Nothing plays differently.

### Technical
- Nine more files of plan batch 14: `object/batch_tiny5.c`, `batch_moves202.c`, `batch_moves170.c`, `batch_tiny82.c`, `batch_moves196.c`, `batch_steps322.c`, `batch_moves216.c`, `batch_moves175.c` and `batch_mixed425.c` are gone (82 functions), into a new `fighter/throws.c` (the thrower's steps) and into `gfx/palettes.c`, `fighter/move_ticks.c`, `fighter/move_starts.c`, `fighter/landings.c`, `fighter/move_ends.c`, `fighter/special_steps.c`, `fighter/meter.c`, `fighter/hit_check.c`, `hud/menu_screen.c`, `object/effect_steps.c`, `task/fight_screens.c` and `network/state.c`.
- A mode's first screen reads the first fighters through `fighter_at()` (`select/slot_tables.h`).
- Steps that may wait for frames (a mode's start and first screen) keep their own stack frame and the caller's return address, as the PSP code does.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.216.0), run one at a time; they run 80 of the 82 functions.
- Snapshot test, 200 cases each: 80 of 82 identical; 0x088F81E0 differs only for a made-up fighter pointer, and 0x0893BCBC ends the test process (it runs identically in the scenarios). A few steps leave a different v0, which their callers do not read.

## 0.216.0
### For players
- **More of the code made readable:** the fighter's step each frame, a round's set-up (the deciding round and its music), a mashed hold, a hop kept up by mashing, a held charge, a part character's teleport, a forward dash, a slide that grabs, helpers that come in, a projectile's frame, the shared attack step under each character's address, and many smaller move steps. Nothing plays differently.

### Technical
- The first 11 files of plan batch 14: `object/batch_moves182.c`, `batch_engine424.c`, `batch_moves260.c`, `batch_moves151.c`, `batch_moves140.c`, `batch_moves184.c`, `batch_steps303.c`, `batch_tiny105.c`, `batch_moves255.c`, `batch_moves209.c` and `batch_moves236.c` are gone (83 functions), into `fighter/state.c` (the fighter's step each frame), `fighter/round_setup.c` (a round's set-up and the win marks), `fighter/special_steps.c`, `fighter/move_ticks.c`, `fighter/move_starts.c`, `fighter/landings.c` and `object/effect_steps.c`. The two dash starts and the two guard dashes now share one routine each.
- A round's set-up reads the four fighters through `fighter_at()` (`select/slot_tables.h`).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.215.0), run one at a time; they run 79 of the 83 functions.
- Snapshot test, 200 cases each: all 83 identical once a round's set-up kept its caller's return address (fixed); three run on their own after hanging or ending the process in the full list. Four steps leave a different v0 in a few cases, which their callers do not read.

## 0.215.0
### For players
- **More of the code made readable:** the super meter's gain (and what a special costs), the win pose, many more landings and the steps that end in standing again, a jump's start by the guard, a leap at the opponent, the guard dash, rolls, timed recoveries, hits in a row, characters' move inputs tried in order, the run's lines, an options value stepped with a repeat, a menu item's frame and a few palettes. Nothing plays differently.

### Technical
- Plan batch 13 is finished: `object/batch_moves215.c`, `batch_tiny103.c`, `batch_moves152.c`, `batch_moves163.c`, `batch_moves153.c`, `batch_round160.c`, `batch_round159.c`, `batch_moves188.c`, `batch_moves165.c`, `batch_moves211.c`, `batch_steps330.c`, `batch_moves250.c`, `batch_moves247.c`, `batch_moves231.c` and `batch_tiny6.c` are gone (161 functions), into two new files, `fighter/meter.c` (the super meter) and `fighter/move_ends.c` (steps that end in standing again), and into `fighter/landings.c`, `fighter/move_ticks.c`, `fighter/move_starts.c`, `fighter/commands.c`, `hud/menu_screen.c`, `gfx/palettes.c`, `object/effect_steps.c`, `task/fight_screens.c` and `task/option_mode.c`.
- The meter's team pairs and the run's lines read the fighters through `fighter_at()`, and the palettes loaded by number through `list_palettes_at()` (`select/slot_tables.h`).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.214.0), run one at a time; they run 159 of the 161 functions.
- Snapshot test, 200 cases each: 152 of 161 identical; the other 9 differ only for a made-up fighter pointer outside memory. Some steps leave a different v0 in a few cases, which their callers do not read.

## 0.214.0
### For players
- **More of the code made readable:** special moves with steps of their own (a leap at the opponent, a slide to a stop, a mashed special, a held special let go), more landings, dashes and special starts, the meter's gain by a rate, the partners' frame, a fight between two parties, a run's ranking, the link play's lobby and parties sent over the link, the VS screen's start, menu resets and a fighter's palette by its colour mode. Nothing plays differently.

### Technical
- The first 22 files of plan batch 13: `object/batch_moves237.c`, `batch_moves183.c`, `batch_moves187.c`, `batch_moves253.c`, `batch_mixed331.c`, `batch_moves210.c`, `batch_tiny11.c`, `batch_tiny85.c`, `batch_moves222.c`, `batch_tiny87.c`, `batch_moves220.c`, `batch_steps409.c`, `batch_tiny81.c`, `batch_tiny89.c`, `batch_tiny78.c`, `batch_steps408.c`, `batch_tiny80.c`, `batch_tiny84.c`, `batch_steps351.c`, `batch_steps387.c`, `batch_mixed395.c` and `batch_steps415.c` are gone (105 functions), into three new files, `fighter/special_steps.c` (specials that run their own steps), `fighter/landings.c` (steps that end in a landing) and `syslib/heap.c` (the game's heap, kept as the PSP code runs it), and into `fighter/move_ticks.c`, `fighter/move_starts.c`, `fighter/step_choosers.c`, `fighter/rushes_and_charges.c`, `fighter/palettes.c`, `fighter/partners.c`, `fighter/round_setup.c`, `hud/menu_screen.c`, `hud/bar_numbers.c`, `object/effect_steps.c`, `object/ranking.c`, `select/battle_display.c`, `network/state.c`, `network/menu.c`, `task/fight.c`, `task/fight_round.c` and `task/fight_screens.c`.
- The partners' frame, the parties' fight, the pair's game start, a fight won and the parties sent over the link read the fighters through `fighter_at()` (`select/slot_tables.h`), and the VS screen hands lists 22 and 23 their buffers through `list_*_at()`.
- Steps that wait for frames (the VS screen, the lobby, the course objects) keep their own stack frame and the caller's return address, as the PSP code does.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.213.0), run one at a time; they run 98 of the 105 functions.
- Snapshot test, 200 cases each: 101 of 105 identical; 0x088D6E74 differs only for a made-up record pointer, 0x0898F68C hangs on made-up data, and 0x0882BED4 and 0x0898FB48 end the test process (all four run identically in the scenarios). Two steps leave a different v0, which their callers do not read.

## 0.213.0
### For players
- **More of the code made readable:** the round intros that drop or walk in, a summoned helper riding in, the sparks a hit leaves, the bounce after a hit and the roll that gets a fighter up, the jump's landing, the block's start, an air move's way down, lunges to a mark, a reaching grab, a rolling attack, held shots and shot pairs, the gauge helpers, a select portrait and an options page, and many more move steps. Nothing plays differently.

### Technical
- The second half of plan batch 12: `object/batch_tiny88.c`, `batch_moves212.c`, `batch_moves248.c`, `batch_round156.c`, `batch_steps302.c`, `batch_tiny79.c`, `batch_tiny90.c`, `batch_tiny86.c`, `batch_moves189.c`, `batch_moves190.c`, `batch_moves192.c`, `batch_moves213.c`, `batch_moves214.c`, `batch_moves243.c`, `batch_steps304.c` and `batch_steps305.c` are gone (73 functions), into `fighter/move_ticks.c` (21 copies of "stand once the animation ends, else tick" now one line each; two lunges, two shot pairs and the near-floor checks share one each), `fighter/knockdown.c`, `fighter/hit_check.c`, `object/effect_steps.c`, `hud/menu_screen.c`, `hud/bar_numbers.c`, `task/option_mode.c` and two new files: `fighter/arrivals.c` (intros, entrances, a part's arrival, a helper riding in) and `fighter/hit_sparks.c` (the sparks after a hit's cue).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.212.0), run one at a time; they run 71 of the 73 functions.
- Snapshot test, 200 cases each: 71 of the 73 identical; 0x0885D3F8 and 0x0891B39C differ only for a made-up fighter pointer. Two steps leave a different v0, which their callers do not read. The snapshot also caught the menu reset dropping its caller's return address and the block's start zeroing arguments its callees read; both fixed.

## 0.212.0
### For players
- **More of the code made readable:** the pause menu's frame, a round's winner marked, the partners of a fight of two against one, the link's fighters set up again, a sound request by its kind, the menu's countdown voice, the win pose, a back-flip, a throw's hold, the push between fighters of the two sides, an attacker's hit against every fighter, a command step against the buttons held, and more specials and effects. Nothing plays differently.

### Technical
- The first half of plan batch 12: `object/batch_mixed346.c`, `batch_steps341.c`, `batch_tiny107.c`, `batch_tiny20.c`, `batch_tiny83.c`, `batch_tiny31.c`, `batch_starts1.c`, `batch_tiny102.c`, `batch_tiny101.c`, `batch_tiny109.c`, `batch_moves194.c` and `batch_moves265.c` are gone (64 functions), into `fighter/specials.c` (17 specials of one shape now one line each), `fighter/move_starts.c`, `fighter/move_ticks.c`, `fighter/commands.c`, `fighter/hit_check.c`, `fighter/palettes.c`, `fighter/partners.c`, `hud/menu_screen.c`, `hud/round_banner.c`, `hud/strips.c`, `syslib/sound_calls.c`, `task/fight_round.c`, `task/fight_network.c` and `object/effect_steps.c`; `batch_engine404.c` (two more fight frames) moved as it is to `fighter/fighter_frame.c`.
- The partners made, the round's winner marked, the link's fighters, the push between the sides and the hit against every fighter read the fighters through `fighter_at()`, and the pause menu reads its pad through `pad_at()` (`select/slot_tables.h`).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.211.0), run one at a time; they run 60 of the 66 functions.
- Snapshot test, 200 cases each: 65 of the 66 identical; 0x08809D78 differs only for a made-up pointer (-1). Six steps leave a different v0, which their callers do not read.

## 0.211.0
### For players
- **More of the code made readable:** the walk and its choices, an attack started from the buttons and the attack's frames, a round's end for the winner (one on one and with partners), the link play's frame and its wait for every peer's answer, the link's incoming messages, the computer's choice for a stage, the flash a fighter asks for, the fighters' extra pictures each frame, throws, a hop, a lunge, puppets and glows, shots and copies thrown on a cue, the select screen's buffers, and many more small move steps and effects. Nothing plays differently.

### Technical
- Plan batch 11 is done: `object/batch_moves203.c`, `batch_tiny72.c`, `batch_moves199.c`, `batch_tiny32.c`, `batch_tiny75.c`, `batch_moves208.c`, `batch_moves207.c`, `batch_moves193.c`, `batch_tiny62.c`, `batch_moves142.c`, `batch_moves244.c`, `batch_tiny76.c`, `batch_tiny13.c`, `batch_steps339.c`, `batch_steps352.c`, `batch_moves259.c`, `batch_steps320.c`, `batch_steps323.c` and `batch_tiny308.c` are gone (152 functions), into `fighter/move_ticks.c`, `fighter/move_starts.c`, `fighter/specials.c`, `fighter/step_choosers.c` (the walk), `fighter/palettes.c`, `fighter/hit_check.c`, `fighter/cpu_counter.c`, `gfx/textures.c`, `hud/menu_screen.c`, `hud/bar_numbers.c`, `network/state.c`, `stage/objects.c`, `task/fight_round.c` (a round's end), `task/fight_screens.c`, `task/fight_network.c`, `task/title.c` and `object/effect_steps.c`; `batch_engine403.c` (the fighters' frame and the fight's frame that runs it) moved as it is to `fighter/fighter_frame.c`, as close to the PSP code as the rest of that file.
- The four fighters are read through `fighter_at()` (`select/slot_tables.h`) in the new readers: the extra pictures, the flash, a round's end and the per-fighter hit check; the link's pad reset uses `pad_at` / `pad_input_at`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.210.0), run one at a time; they run 128 of the 154 functions.
- Snapshot test, 200 cases each: 146 identical; 0x0885A728, 0x0885A7B8, 0x0893E178 and 0x089C8074 left out (they end the test's process; all four run identical in the scenarios), 0x0893C174 and 0x089C338C hang on made-up data, 0x088EDF00 differs only for a made-up pointer, and 0x089072BC ticks whatever object its callee leaves in a0, as the PSP code does, which differs between the PSP callee and the decompiled one on made-up data. 0x088A93B0 (the attract mode's frame) now keeps the caller's return address, as a task's frame does.

## 0.210.0
### For players
- **More of the code made readable:** partners called in and standing by, which team is fighting, a round's start once everyone is ready, a fighter beaten with a partner left, the attract mode's script and frame, a knockdown's fall and the recovery hop, throws and stance hops, a bouncing special and one that repeats on the button, the pieces that follow a fighter's frame, the pause menu's options row, a grid of palettes, the pads fed on the link's beat, the frame's fade, the hit spark, and many more small move steps and effects. Nothing plays differently.

### Technical
- Plan batch 10 is done: `object/batch_steps388.c`, `batch_mixed348.c`, `batch_steps350.c`, `batch_tiny17.c`, `batch_tiny73.c`, `batch_steps298.c`, `batch_tiny39.c`, `batch_moves201.c`, `batch_tiny14.c`, `batch_steps336.c`, `batch_tiny77.c`, `batch_tiny55.c`, `batch_moves200.c`, `batch_moves205.c`, `batch_moves141.c`, `batch_moves143.c`, `batch_moves241.c`, `batch_moves254.c` and `batch_tiny74.c` are gone (134 functions). New files: `fighter/partners.c` (the partner called in, whether it may come, the flagged fighter) and `fighter/knockdown.c` (the fall and the recovery); more in `fighter/move_ticks.c`, `fighter/move_starts.c` (guard_move takes a hook run before the move starts), `fighter/specials.c`, `fighter/step_choosers.c`, `fighter/palettes.c`, `fighter/hit_check.c`, `hud/menu_screen.c` (the options row the pause menu's FILTER row is built on), `network/state.c`, `syslib/callbacks.c`, `stage/objects.c`, `task/fade.c`, `task/fight_round.c`, `task/fight_screens.c`, `task/title.c` and `object/effect_steps.c` (the pieces that follow a fighter's frame share one routine).
- `select/slot_tables.h` has the pads (`pad_at`, `pad_input_at`, PAD_SLOTS = 3, for 4P PRIORITY); the team lookup, the round's start and the link's pad feed read the fighters and pads through it. The callback flags at 0x092D9EEC sit in the fourth word of the loader's palette row by heap: noted in `syslib/callbacks.c` for the slot change.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.209.0), run one at a time; they run 130 of the 134 functions.
- Snapshot test, 200 cases each: 128 identical; 0x0896E3B8 and 0x089BCE48 left out (they end the test's process; both run identical in the scenarios), 0x0896D594 and 0x089B86E8 hang on made-up step data, 0x0891DBD8 and 0x0898825C differ only for made-up pointers. 0x0882565C (a round's start) now keeps the caller's return address, as a task step does. Six steps leave a different v0, which their callers do not read.

## 0.209.0
### For players
- **More of the code made readable:** a grid menu and a menu item's press, the combo texts and the play time, attacks that pick their move by button or distance, shots thrown on a cue, throws (a slam, a hold that turns, the stage-edge start), guard dashes, a hop to a spot, a taunt that throws something, a super started from the ground or the air, a dive kick, palette animations and a select portrait's colours, a fighter's gauge pieces and marks, a falling banner, the battle's settings from the link, and more specials and effects. Nothing plays differently.

### Technical
- Plan batch 9 is done: `object/batch_steps318.c`, `batch_steps300.c`, `batch_tiny71.c`, `batch_moves242.c`, `batch_tiny23.c`, `batch_moves262.c`, `batch_moves197.c`, `batch_tiny22.c`, `batch_tiny98.c`, `batch_tiny66.c`, `batch_tiny69.c`, `batch_tiny68.c`, `batch_tiny30.c`, `batch_tiny42.c` and `batch_tiny29.c` are gone (97 functions), into `fighter/specials.c` (more ways a special starts), `fighter/move_starts.c`, `fighter/move_ticks.c` (shots on a cue share one set-up), `fighter/step_choosers.c`, `fighter/palettes.c`, `fighter/hit_check.c`, `gfx/palettes.c`, `hud/menu_screen.c`, `hud/strips.c`, `hud/bar_numbers.c`, `hud/round_banner.c`, `network/state.c`, `stage/objects.c` and `object/effect_steps.c`.
- Per-character slot tables (for 2X DRAMATIC's eight slots): the loader (`loader/loader.h`, `async.c`, `pac.c`), `misc.c` and the anthology select, I-ISM display and widescreen extensions now read the picture, tile and palette words and the select slots' notes through `select/slot_tables.h`, as do the new readers in this batch (character 0x1E's partner lookup by line-up, the combo texts, the stage's palette cycle). With three slots every name gives the address the PSP code uses.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.208.0), run one at a time; they run 92 of the 97 functions and the loader's fighter loads (the extensions with the features the scenarios turn on).
- Snapshot test, 200 cases each: 93 identical; 0x0899F0F8 left out (it ends the test's process; it runs identical in the scenarios), 0x0899E38C hangs on made-up step data, 0x089C58A4 differs only for a made-up pointer, and 0x08993844 differs only in s0 after a made-up pointer wrote over the PSP code's saved copy. Fourteen attack and move steps leave a different v0, which their callers do not read.

## 0.208.0
### For players
- **More of the code made readable:** command steps for a held direction, a fighter's buttons as a byte, a move's strength from the buttons, the computer's script step, palettes by shade and by mode, texture palettes, objects knocked about by a hit, a falling effect that lands with a helper, a helper fighter's start, the link's table of peers and its list, the screen object that carries out the frame's requests (fades, scrolls, the teams), a menu screen's frame, a dive and its landing, a fighter's value by the local pad, and more specials, effects and pieces that follow their fighter. Nothing plays differently.

### Technical
- Plan batch 8 is done: `object/batch_steps321.c`, `batch_moves146.c`, `batch_tiny47.c`, `batch_moves145.c`, `batch_tiny64.c`, `batch_tiny104.c`, `batch_tiny65.c`, `batch_tiny10.c`, `batch_tiny67.c`, `batch_tiny70.c`, `batch_steps301.c`, `batch_tiny45.c` and `batch_steps299.c` are gone (113 functions), into `fighter/commands.c`, `fighter/specials.c`, `fighter/move_starts.c` (guard_move now has the variant that will not start from part 5), `fighter/move_ticks.c`, `fighter/palettes.c`, `fighter/cpu_counter.c`, `fighter/step_choosers.c`, `gfx/palettes.c`, `gfx/textures.c`, `hud/menu_screen.c`, `hud/bar_numbers.c` (the mark beside a fighter), `network/state.c`, `task/fight_round.c`, `task/scripts.c` (the screen object's requests) and `object/effect_steps.c`.
- `select/slot_tables.h` has `fighter_at(side)`, the four fighters' records (two players, two partners); the line-up lookup by the local pad (0x088E9EB0) reads them through it.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.207.0), run one at a time; they run 111 of the 113 functions.
- Snapshot test, 200 cases each: 109 identical; 0x089B14B0 left out (it ends the test's process; it runs identical in the scenarios), 0x089B01BC hangs on made-up step data, 0x089245D0 differs only for a made-up pointer, and 0x089DF624 (the screen object's requests) differs only in a return address the PSP code leaves in a saved register context. 0x088F69D0 leaves a different v0, which its callers do not read.

## 0.207.0
### For players
- **More of the code made readable:** how commands are read (held buttons, directions, releases, exact buttons and the random wait), a fight's frame while it can be left, a round's last frames, the link's time-outs, the library's callback tables, grabs and guard moves, a dive, follow-ups by button, a screen's way out, and many more specials and effects. Nothing plays differently.

### Technical
- Plan batch 7 is done: `object/batch_input276.c`, `batch_tiny26.c`, `batch_steps335.c`, `batch_steps297.c`, `batch_tiny54.c`, `batch_tiny33.c`, `batch_tiny63.c`, `batch_tiny36.c`, `batch_tiny52.c`, `batch_tiny19.c` and `batch_tiny27.c` are gone (84 functions): `syslib/callbacks.c` (new: the library's callback tables), and more in `fighter/commands.c` (a command's elements, with the argument registers the PSP code leaves kept), `fighter/hit.c`, `fighter/move_starts.c`, `fighter/specials.c`, `fighter/palettes.c`, `hud/menu_screen.c`, `network/state.c`, `task/fight_round.c` (its line-up read named), `task/mode_menu.c` and `object/effect_steps.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (as for 0.206.0), run one at a time; they run 79 of the 84 functions. Snapshot test, 200 cases each: 83 identical; 0x088691A0 differs only for a made-up pointer.

## 0.206.0
### For players
- **More of the code made readable:** the round's judge (the clock, time up, who won), the continue screen and a challenger coming in, a pause's start and end, the winner's gauge for the next fight, the attract mode's start, the link's start, the VS screen's fighters in their slots, the save screen's question, a character's punch and kick moves that turn into each other, and more specials, supers and effects. Nothing plays differently.

### Technical
- Plan batch 6 is done: `object/batch_steps340.c`, `batch_tiny37.c`, `batch_tiny56.c`, `batch_moves147.c`, `batch_tiny95.c`, `batch_tiny94.c`, `batch_steps332.c` and `batch_mixed347.c` are gone (79 functions), and `batch_supers258.c` with its `super_start.h` moved as they are to `fighter/supers.c` and `fighter/super_start.h` (75 super starts that already read as rows of a table).
- New files: `task/fight_round.c` (the round's judge, a round's end by its screen, the winner's gauge, the pause, the continue screen and a challenger) and `select/vs_slots.c` (the VS fighters' slots, through `select/slot_tables.h`); more in `fighter/specials.c` (with fighter_may_start and the air special's condition, 0x0886C2B4), `fighter/move_starts.c`, `fighter/move_ticks.c`, `fighter/commands.c`, `fighter/palettes.c`, `gfx/textures.c` (the select portrait's colours), `hud/strips.c` (the text lines), `hud/menu_screen.c`, `network/state.c`, `save/dialog.c`, `task/title.c` (the attract mode's start), `task/fight_network.c` (the link's start) and `object/effect_steps.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 38 scenarios (the 36 of 0.205.0, select_start_menu and arcade_join_select), run one at a time; they run 68 of the 79 functions. Snapshot test, 200 cases each: 74 identical in memory; 0x0899BF98 left out (it ends the test's process; it runs identical in the scenarios), one hangs on made-up step data, one differs only for a made-up pointer. 0x088944AC and 0x089DECE0 (fight-task steps) now keep the caller's return address, as the PSP code does.

## 0.205.0
### For players
- **More of the code made readable:** more characters' attacks (first frames and later steps), specials on the ground or in the air, the block's first step, the taunt's wait, two menu screen objects, a move's object and the side mark, after-images, shots and helpers made for a fighter, and many more effects that rise, bounce, blink or follow their owner. Nothing plays differently.

### Technical
- Plan batch 5 is done: `object/batch_tiny59.c`, `batch_moves261.c`, `batch_tiny96.c`, `batch_tiny38.c`, `batch_tiny60.c`, `batch_tiny61.c`, `batch_starts2.c`, `batch_tiny46.c` and `batch_steps306.c` are gone (68 functions), into `fighter/specials.c` (with helpers for specials on the ground or in the air), `fighter/move_starts.c` (more attacks), `fighter/hit.c` (the block's first step, the taunt's wait), `fighter/step_choosers.c`, `hud/menu_screen.c` (two screen objects; they read palette list 28 through `select/slot_tables.h`), `network/state.c` (the link's entry for an address) and `object/effect_steps.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 36 scenarios (as for 0.204.0), run one at a time; they run 65 of the 68 functions. Snapshot test, 200 cases each: 65 identical in memory (seven attack steps leave a different v0, which their callers do not read); 0x08818D28 left out (it ends the test's process; it runs identical in the scenarios); 0x0885CE44 and 0x0885D36C differ only for made-up pointers outside memory.

## 0.204.0
### For players
- **More of the code made readable:** a fight's start and its frame, the main menu's frame and the way back to the menus, the save screen's small pieces, the round-start banner, the combo voice, getting up from dizzy, a leap aimed at the opponent, shots thrown on a frame's cue, a menu's left / right pad, a palette list's colours, a small script reader, the strips drawn every frame, and many more specials and effects. Nothing plays differently.

### Technical
- Plan batch 4 is done: `object/batch_tiny57.c`, `batch_moves144.c`, `batch_mixed343.c`, `batch_steps333.c`, `batch_tiny16.c`, `batch_tiny97.c`, `batch_moves198.c` and `batch_tiny58.c` are gone (67 functions), and `batch_engine285.c` (the fighter's own frame: round start, handicaps, side numbers, timers, the dizzy wait) moved as it is to `src/core/fighter/fighter_frame.c`, its line-up reads named `B_LAYOUT`. It stays close to the PSP code on purpose: the handicaps (0x08865540) take a pair member's record from the caller's s4.
- New files: `fighter/move_ticks.c` (short move steps round the animation's tick), `gfx/palettes.c` (palette lists), `hud/strips.c`, `hud/round_banner.c`, `save/dialog.c` (the save screen's pieces) and `task/scripts.c` (a small script reader); more in `fighter/specials.c`, `fighter/palettes.c`, `fighter/hit.c` (the combo voice), `fighter/rushes_and_charges.c`, `fighter/round_setup.c` (the round-start object), `hud/menu_screen.c` (a menu overlay, an owned object, the left / right pad), `task/fight_screens.c` (a fight's start and frame, the next opponent, the menu's frame by mode), `task/fight_network.c` (the link's two ways back into a fight), `task/mode_menu.c` (the main menu's frame, back to the menus) and `object/effect_steps.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 36 scenarios (the 33 of 0.203.0, free_battle_dramatic, save_load and pause_config), run one at a time; they run 63 of the 67 functions. Snapshot test, 200 cases each: 57 identical; 0x08917BE0 and 0x089CCD1C left out (they end the test's process; both run identical in the scenarios), two hang on made-up step data, and four differ only for made-up pointers outside memory. 0x088961DC (a fight's frame) and its wrapper now keep the caller's return address, as the PSP code does.

## 0.203.0
### For players
- **More of the code made readable:** the fight task's screen starts (their music and set-up), the wait before the next fight's music is read ahead, a stage's turn in a run of fights, the modules loaded at start-up, a menu screen's frame and overlay, the match's start records for the link, a fighter's guard and hit marks, more specials and supers, and a good number of effects that land, slide, blink, follow or are thrown. Nothing plays differently.

### Technical
- `object/batch_tiny51.c`, `batch_tiny100.c`, `batch_tiny21.c`, `batch_tiny48.c`, `batch_tiny53.c`, `batch_tiny25.c`, `batch_steps407.c` and `batch_tiny35.c` are gone (60 functions): `src/core/task/fight_screens.c` (new: the fight task's screen starts, the wait for the fighters, a stage's turn), `hud/menu_cursor.c` renamed `hud/menu_screen.c` (now also the screen's start and frame, an overlay and a child object), and more in `fighter/specials.c`, `fighter/commands.c`, `fighter/hit.c`, `fighter/palettes.c`, `fighter/round_setup.c`, `fighter/rushes_and_charges.c`, `gfx/textures.c` (it reads list 39's tiles through `select/slot_tables.h`), `network/state.c`, `stage/objects.c`, `task/boot.c` and `object/effect_steps.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 33 scenarios (arcade_fight, arcade_match, arcade_ending, attract_mode, boot_to_menu, free_battle, free_battle_team, mode_menu, mode_tour, network_match, option_tour, select_choices, super_finish, stage_objects_01 and fighters 01-19), run one at a time; they run 59 of the 60 functions. Snapshot test, 200 cases each: 53 identical; 0x08804A08 (it loads the OS's modules) and 0x0885835C left out, as they end the test's process (the second runs identical in four scenarios); 0x088D4094 and 0x089BE4C8 differ only for made-up pointers outside memory; the two picture table copies (0x0892484C, 0x0898920C) differ in a saved register only, as 0x08961AA8 did; 0x088B2F2C's return address is now kept as the PSP code keeps it.

## 0.202.0
### For players
- **Groundwork for more characters at once:** the tables where the game keeps what it has loaded for each character (three at most today) now have names in one place, so a later change to more slots (2X DRAMATIC) can be made there. Nothing plays differently.

### Technical
- `src/core/select/slot_tables.h` (new): the per-character slot tables (from the 2X DRAMATIC thread's list): the fighter heaps, the loader's rows by heap, the picture, tile and palette lists by sprite list and their kept copies, the loader row by side, the select slots' characters, notes and tile areas, behind accessors such as `list_pictures_at(list)` and `slot_character_live_at(slot)`. `SELECT_SLOTS` is 3, and every accessor gives the PSP's own address.
- The named files that read these tables now go through the header: object/hud.c, mask_layer.c, single_draw.c, sprite_cache.c, sprite_drawers.c, sprite_drawers_more.c, super_backdrop.c, stage/setup.c, stage_load111.c, stage_start110.c, task/fight_pictures.c, mode_menu.c, title.c, fighter/palettes.c and gfx/textures.c. The numbered batch files (mostly `batch_select*`) and the loader move over as they are rewritten.
- Checked: parity identical in 20 scenarios (arcade_fight, arcade_ending, attract_mode, boot_to_menu, free_battle, free_battle_team, free_battle_dramatic, mode_menu, network_match, option_tour, save_load, select_choices, super_finish, stage_objects 01, 10 and 29, fighters 01, 05, 12 and 18), run one at a time.

## 0.201.0
### For players
- **More of the code made readable:** a hit landing on a fighter (the next step, the gauge's cost, the opponent's side of it), four characters' throw inputs, three entrances by who the opponent is, a direction input's step, two moves' steps, the link's work every frame and the fighters' set-ups sent over it, and a few more specials and effects. Nothing plays differently.

### Technical
- `object/batch_steps325.c` and `batch_tiny50.c` are gone (21 functions): more in `fighter/hit.c` (hit_lands, with the gauge's cost by the line-up), `fighter/step_choosers.c` (three entrances, two move steps), `fighter/specials.c` (the four throw inputs, specials 4 and 0xA), `fighter/commands.c` (a direction input's step), `fighter/palettes.c`, `network/state.c` (the link's every-frame work, the fighters' set-ups sent) and `object/effect_steps.c`. The line-up reads (BATTLE + 56) in hit_lands and attach_first_match are named `B_LAYOUT`, as in the 2X DRAMATIC notes.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 29 scenarios (the 28 of 0.200.0 and free_battle_team), run one at a time; they run all 21 functions. Snapshot test, 200 cases each: 20 identical; 0x08914344 differs in one case, as 0x08961AA8 did in 0.200.0: most likely a made-up picture table pointer that makes the original's copy overwrite its own saved register (the register only; memory is identical).

## 0.200.0
### For players
- **More of the code made readable:** about twenty more characters' specials and supers that start without a command, effects set up from their owner, launched, flying or blinking, the select screen's tiles freed, a menu cursor's move and the teams switched on for a fight. Nothing plays differently.

### Technical
- `object/batch_tiny15.c`, `batch_tiny41.c`, `batch_tiny40.c`, `batch_tiny43.c` and `batch_tiny24.c` are gone (40 functions): `src/core/hud/menu_cursor.c` (new; renamed `hud/menu_screen.c` in 0.203.0), and more in `fighter/specials.c` (with helpers for a super at level 2), `fighter/palettes.c` (a fighter's picture table), `fighter/round_setup.c` (the teams), `gfx/textures.c` (the select screen's tiles), `network/state.c`, `task/mode_menu.c` (the portraits freed on the way back to the menu) and `object/effect_steps.c`.
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 28 scenarios (arcade_fight, arcade_ending, attract_mode, boot_to_menu, free_battle, mode_menu, network_match, select_choices, stage_objects_01 and fighters 01-19), run one at a time; they run all 40 functions. Snapshot test, 200 cases each: 37 identical; 0x089338D0 hangs in a case (a step table walked with made-up data, as for the reach checks), and 0x08961AA8 and 0x0896F940 differ in one case each, most likely made-up pointers writing over the stack (0x08961AA8: a register only) or outside the memory the test restores (0x0896F940: a0 = 0xFFFFFFF9); parity shows both identical.

## 0.199.0
### For players
- **More of the code made readable:** a few characters' specials and supers that start without a command, effects that bounce, blink, flicker or play once, sparks thrown at random, a fighter's palettes by its shade and its move flags, and a sum over the link's list. Nothing plays differently.

### Technical
- `object/batch_tiny34.c`, `batch_tiny49.c` and `batch_tiny44.c` are gone (24 functions): `src/core/fighter/palettes.c` (new: the palettes by shade), and more in `fighter/specials.c` (specials 0, 4, 8, 0xC and super 0xA, and a start by the shots out), `fighter/move_starts.c` (the move flags), `network/state.c` (the sum over the link's list) and `object/effect_steps.c` (effects placed by their timer or owner, bouncing, made at a fighter, played once, a flickering light, a marker, a random spark).
- docs/PSP_PROGRAM_MAP.md: the rows point at the new files.
- Checked: parity identical in 28 scenarios (arcade_fight, arcade_ending, attract_mode, boot_to_menu, free_battle, mode_menu, network_match, select_choices, stage_objects_01 and fighters 01-19), run one at a time; they run all 24 functions. Snapshot test, 200 cases each: 24 of 24 identical.

## 0.198.2
### For players
- **Two settings to come, shown now:** OPTION MODE > EX. SETTING's EX. GAME page has **EXTRA MODES** (OFF) and its EX. DISPLAY page **LANGUAGE** (ENGLISH). Both are greyed out, as the 4P rows are, until what they switch is ready: new modes on a page of the MODE MENU of their own, and translations.

### Technical
- `exsetting.c`: two rows of `greyed = 1` (shown in the grey colours, their value can't be changed) on a placeholder value (`stub_value`), nothing saved in a3mx.cfg; LANGUAGE's names are `v_language` (ENGLISH).
- Checked by eye: both pages, the rows in grey, the cursor's bar and descriptions on them.

## 0.198.1
### For players
- **The rest of the overnight readable batch, checked and written up:** characters' steps that pick between two ways on, sparks and effects set up from their owner, three specials that start without a command, the sound thread's flags, the lists of pictures a screen loads and a few of the link's questions. They went up in 0.197.0; this release records them. Nothing plays differently.

### Technical
- 0.197.0 also removed `object/batch_tiny338.c`, `batch_tiny93.c`, `batch_steps296.c` and `batch_tiny18.c` (47 functions): `src/core/fighter/step_choosers.c` (new: steps by the opponent, by who plays the fighter, by a flag the move set, by a button), `src/core/gfx/picture_lists.c` (new), `src/core/syslib/sound_calls.c` (new), and more in `fighter/commands.c`, `fighter/specials.c`, `gfx/textures.c`, `network/state.c`, `object/effect_steps.c` and `task/boot.c`. Its changelog entry left them out.
- docs/PSP_PROGRAM_MAP.md: the four rows point at the new files.
- Checked on 0.197.0: parity identical in 28 scenarios (arcade_fight, arcade_ending, attract_mode, boot_to_menu, free_battle, mode_menu, network_match, select_choices, stage_objects_01 and fighters 01-19), run one at a time; they run 38 of the 47 functions. Snapshot test, 200 cases each: 46 of 46 identical in memory (0x088167CC, start-up only, left out). Two step choosers (0x089BBFFC, 0x08914648) leave a different v0 in some cases, a value their handlers leave relative to the stack, which now has no frame of its own; their callers do not read it.

## 0.198.0
### For players
- **The ALPHA versions hit with their own game's damage** (EX. ANTHOLOGY > ALPHA SELECT, experimental, OFF by default): each older version's attacks take Hyper Street Fighter Alpha's damage levels (Alpha Ryu's standing jab is weaker than Alpha 3's, for example). Needs the Anthology disc imported again (the launcher's Build / Run), which now also writes the versions' numbers.
- **S-ISM B's parry plays a sound** (the gauge-full chime for now).

### Technical
- `tools/anthology_numbers.py` (new, run by build.py's Anthology import): Hyper keeps every version's attack records in Alpha 3's numbering; the records whose damage level (+8) differs from the character's Alpha 3 one go to `assets/us/anthology/versions/numbers.bin` (58 versions, 4,995 numbers). `anthology_rules.c`: fighter_load_ism_data 0x08862D88 wrapped: a version's fighter gets its own copy of its ISM's attack records (+224) with those laid over; the parry plays cue 0x31 through 0x0887C408.
- Checked headless: Alpha Ryu's own records read back Hyper's levels, the Alpha 3 opponent's untouched; a parry still parries. Not yet checked: damage dealt in a fight with clean hits.

## 0.197.0
### For players
- **More of the code made readable:** a few characters' dashes, back-steps, rush and charge moves, effect scripts, a sliding piece and an arm piece, the air special and super starts, and lying down. Nothing plays differently.
- **The progress page now tracks the readable pass:** two more bars show how much of the code is free of the PSP's register bookkeeping, and how much has moved into files named for what it does.

### Technical
- `object/batch_steps282.c` is gone (28 functions): `src/core/fighter/rushes_and_charges.c` (new: dashes, back-steps and the computer's timings, the rush, the charge), and more in `object/effect_steps.c` (effect script steps, a sliding piece, the arm pieces), `fighter/specials.c` (the air special and air super starts) and `fighter/free_steps.c` (the two lying-down waits). Calls in the new file set only the arguments the PSP code sets (`on`, `on2`), as some callees pass the rest on.
- `tools/progress.py`: a "Readable pass" section in the progress block (README.md, docs/ROADMAP.md) and a `readable:` line in its output. A function counts as readable when its body has at most two direct `c->r[...]` uses, and as in a named file when it is outside `src/core/object/batch_*.c`. Today: 8,103 of 14,881 readable, 2,354 in named files.
- docs/PSP_PROGRAM_MAP.md: the row points at the new files.
- Checked: parity identical for arcade_fight, arcade_match, attract_mode and the fighters scenarios 05, 12, 13, 15 and 18, run two at a time; they run 11 of the 28 functions (the rest are moves of characters and modes no scenario plays). Snapshot test, 200 cases each: 28 of 28 identical.

## 0.196.0
### For players
- **ALPHA2C, new in ALPHA SELECT for Zangief and Dhalsim** (EX. ANTHOLOGY, experimental, OFF by default): Alpha 2's own Classical versions of the two, which Hyper has on its disc but never offers. Between ALPHA2 and ALPHA2G, shown as ALPHA2 in blue there and on the VS screen; plays as CLASSICAL, like ALPHA2GC.
- **The older versions' move lists, corrected:** checked against SuperCombo Wiki's Alpha, Alpha 2 and Alpha 3 move lists. Sagat's Tiger Raid and Dan's Hissho Buraiken are back for ALPHA (Alpha 1 had them; 0.191.0 took them out by mistake). The moves Alpha 3 added are gone from ALPHA, ALPHA2 and ALPHA2G alike: Ryu's Metsu Shoryuken, Ken's Shippu Jinraikyaku, Guy's Bushin Musou Renge, Rolento's Steel Rain and Sodom's Yagura Reverse.

### Technical
- `src/extensions/anthology_select.c`: version `V_ALPHA2C` (added last, so the other versions keep their numbers), `has_version` for characters 0x0F / 0x10, `CLASSICAL_VERSION()` for the blue colour (list, Survival / Training TYPE row, VS label as ALPHA2). `anthology_rules.c`: ALPHA2C sets +431 as ALPHA2GC; `NO_MOVE` rows by character and command slot: Ryu 0x388, Ken 0x388, Guy 0x350, Rolento 0x368, Sodom 0x390 for every older version. Test aid `A3MX_NO_MOVE_SLOT` (bans one slot), `A3MX_COMMAND_DUMP` also logs the slots entered.
- docs/HYPER_ALPHA.md: ALPHA2C row, the move-list paragraph rewritten with its source.
- Checked headless: Zangief's ALPHA2C picked, blue in the list and on the VS screen, CLASSICAL in the fight; a banned slot's command never entered; ALPHA's AUTO guard on 0.195.0. Not yet: Sagat's Angry Charge (its slot not tied for certain), specials, the older games' own moves.

## 0.195.0
### For players
- **More of the code made readable (batch 1 of the plan):** the round-end screen pieces (a scrolling list, a colour-cycling object, a bar's row of icons), the computer's checks for something to block, cancels into specials and supers, a few characters' attack starts, effects that follow their fighter, the 2D library's texture copies and the pictures a fight sets up. Nothing plays differently.

### Technical
- Three batch files are gone: `object/batch_roots283.c`, `object/batch_roots284.c` and `object/batch_misc272.c` (60 functions), split by topic:
  - `src/core/hud/scroll_list.c`, `hud/colour_cycler.c`, `hud/icon_row.c` (new): the round-end screen's pieces, with their steps sharing `skipped`, `entries_home`, `waited` and `colours_and_draw`.
  - `src/core/gfx/textures.c` (new, the first file of `src/core/gfx/`): a texture's size, its copy in a slot, the fast pool and new pixels.
  - `src/core/task/fight_pictures.c` (new): the sprite cells, the screen picture, the fight screen's pictures and the fight task's set-up step. `src/core/task/link_steps.c` (new): a linked pair's steps.
  - `src/core/stage/layers_place.c` (new): the stage's layers placed from scroll records.
  - `src/core/fighter/cancels.c`, `fighter/part_stick.c`, `fighter/move_starts.c` (new), and more in `fighter/cpu_block.c` (the two block checks) and `fighter/handicaps.c` (the lot by mode, the timed modes' handicap).
  - `src/core/object/effect_steps.c` (new): effects that count down or follow their fighter, a list-driven picture spawn, a hit spark, a held-then-dropped piece.
- docs/PSP_PROGRAM_MAP.md: the three rows point at the new files.
- Checked: parity identical for arcade_fight, arcade_match, attract_mode, network_match, free_battle_dramatic and the fighters scenarios 11, 16 and 19, one at a time; they run 36 of the 60 functions. Snapshot test, 200 cases each: 57 of 58 identical (`texture_copies_make` differs only when a random texture's huge copy overwrites the stack the original keeps its registers on); the two block checks are not run there, as they call the reach check that loops for ever on random arguments.

## 0.194.0
### For players
- **More of the code made readable:** which tune a fight plays, the fight's queued pictures, and the computer's check for an attack worth blocking. Nothing plays differently.

### Technical
- `src/core/task/fight_tune.c` (new): `fight_tune`, out of `object/batch_roots283.c`. Each mode's rule is a row of `MODE_RULES` (by character, by stage, a fixed tune, the final fights', the two tunes that take turns), and the tunes with a meaning have names.
- `src/core/hud/queued_pictures.c` (new): `queued_six_draw`, from the same file.
- `src/core/fighter/cpu_block.c` (new): `attack_reach_check`, from the same file; the computer's other block checks will join it.
- `object/batch_roots283.c` keeps 5 functions that are already plain C (a scrolling list, the colour cycle, a texture's size, the stage layers' places).
- docs/PSP_PROGRAM_MAP.md: rows for the three new files; the batch file's row counts 5.
- Checked: parity identical for arcade_fight, arcade_match, attract_mode, network_match, free_battle_dramatic and fighters_03, run two at a time; all three functions run there (the queued pictures 51,000 times). Snapshot test: the tune and the pictures identical in 200 cases each; the reach check cannot run there (random arguments make the PSP code itself loop for ever).

## 0.193.0
### For players
- **More of the code made readable:** how strong the computer plays (its level for a round and the lot it draws), and the numbers under the health bars, the hit counts and a bar's icons. Nothing plays differently.

### Technical
- `src/core/fighter/handicaps.c` (new): 5 functions out of `object/batch_roots283.c`. A computer fighter's level by mode, layout and the opponent's handicap (`fighter_level_set`), the round's and the line-up's handicap set-up, and the computers' shared lot (`cpu_draw_lots`, with the PSP loop's quirk for a negative count kept in `fill_lots`).
- `src/core/hud/bar_numbers.c` (new, the first file of `src/core/hud/`): 6 more from the same batch file. The hit counts each side shows, the score and the fight's number as text, what goes under each bar by mode, and a bar's row of icons.
- `object/batch_roots283.c` keeps its other 8 functions for now (the fight's tune, the queued pictures, a scrolling list, the colour cycle, a texture's size, the stage layers' places and the block's reach check).
- docs/PSP_PROGRAM_MAP.md: rows for the two new files; the batch file's row counts 8.
- Checked: parity identical for arcade_fight, arcade_match, attract_mode, free_battle_dramatic, free_battle_rdramatic, free_battle_team and network_match, run two at a time; they run 10 of the 11 functions (the level set 44,000 times, the bar numbers 25,000). Snapshot test, 200 cases each: 11 of 11 identical.

## 0.192.0
### For players
- **More of the code made readable:** what a fighter does while it is free to act: taunting, jumping, falling and landing, recovering, ending a move, and holding a block. Nothing plays differently.

### Technical
- `src/core/fighter/free_steps.c` (new) replaces most of `object/batch_engine286.c`: 14 functions. Each step ends by trying its ways out in turn; a way out is a question and what follows on yes (`try_then`), and the common ones have names (`try_taunt`, `try_buttons`, `try_attack`, `try_stand_up`, `player_acts`). Landing is `landed` / `land`; the two block holds share `block_interrupted`, `block_ends` and `cpu_blocks_low`. `fall_step` keeps its `anthology_fall_frame` wrapper.
- `src/core/fighter/fight_reset.c` (new): `fight_memory_reset`, from the same batch file, with the cleared bytes as two lists.
- docs/PSP_PROGRAM_MAP.md: the row points at the new files.
- Checked: parity identical for arcade_fight, arcade_match, attract_mode and the fighters scenarios 03, 17 and 19, run two at a time; they run 11 of the 15 functions. Snapshot test, 200 cases each: 15 of 15 identical.

## 0.191.0
### For players
- **The older versions now play differently from ALPHA3** (EX. ANTHOLOGY > ALPHA SELECT, experimental, OFF by default). Each plays its Alpha 3 character with its own game's rules on top:
  - **GUARD SELECT > AUTO** really guards for you: a hit is blocked without holding back. ALPHA's lasts 10 blocks a round (Hyper's "AUTO 10"); ALPHA2's and ALPHA2G's doesn't run out.
  - **ALPHA:** chain combos on the ground (a normal that connects goes into a stronger one).
  - **ALPHA2 / ALPHA2G:** custom combos (a punch and the kick of the same strength with half a gauge).
  - **ALPHA2GC:** CLASSICAL.
  - **Move lists, a first pass:** moves a version's game didn't have can't be done: Ryu's Metsu Shoryuken (ALPHA, ALPHA2, ALPHA2G); in ALPHA also Ken's Shippu Jinraikyaku, Guy's Bushin Musou Renge, Sagat's Tiger Raid and Dan's Hissho Buraiken. More to come, and the older games' own moves and numbers.

### Technical
- `src/extensions/anthology_rules.c`: `anthology_abilities` after fighter_handicaps_set 0x08865540 adds World Tour's abilities to the fighter's +792 for the round (0x20 AUTO guard, 0x80 custom combos; ALPHA2GC sets +431); ALPHA's AUTO guard is counted after hit_land_full and cleared at 10 blocks made without holding back; `chains()` lets an ALPHA fighter use S-ISM C's ground chain. `anthology_command` before the seven command checks of `fighter/commands.c` (0x08867708, 0x08868220, 0x08868488, 0x08868640, 0x08868A34, 0x08869008, 0x088699FC): `NO_MOVE` {character, command slot, versions}. Test aids: `A3MX_COMMAND_DUMP` (player 1's command slots, and the ones entered), `A3MX_NO_MOVE_SLOT`.
- docs/HYPER_ALPHA.md: "The ALPHA versions' rules in the fight".
- Checked headless: ALPHA AUTO blocked 10 hits then was used up (again on 0.189.0); ALPHA2's custom combo activation; ALPHA's LP > MP > HK chain; ALPHA2GC CLASSICAL; a removed slot's command never entered (Shinku Hadoken's as the test). The five removals themselves not seen in a fight.

## 0.190.0
### For players
- **More of the code made readable:** blocking and getting back up, the computer's counter move, and a round's line-up. Nothing plays differently.

### Technical
- `src/core/fighter/guard.c` (new) replaces `object/batch_guard279.c`: 11 functions. The guard's stance, shake and stun counter, the two guard crushes (one `guard_crush`), the two knock-ups (one `knock_up`), and the three ways up (`stun_ends` shared).
- `src/core/fighter/cpu_counter.c` (new) replaces `object/batch_cpu280.c`: 6 functions. The computer's twelve prepared answers to an attack: which fit, which is taken, and the script steps that look for one.
- `src/core/fighter/round_setup.c` (new) replaces `object/batch_round278.c`: 3 functions. One against one, two against one, and the line-up by battle kind and mode, with the layouts described at the top of the file.
- docs/PSP_PROGRAM_MAP.md: the three rows point at the new files.
- `.recomp.json`: `status` is `in-progress` again (was `released` since 0.185.2).
- Checked: parity identical for arcade_fight, arcade_match, attract_mode, super_finish, free_battle_dramatic, free_battle_rdramatic, free_battle_team, network_match and the fighters scenarios 03, 07 and 12, run two at a time; they run 9 of the 20 functions (all of the line-up). Snapshot test, 200 cases each: 18 identical; `guard_stun` and `guard_react` differ only for a random fighter pointer outside the memory the test restores.

## 0.189.0
### For players
- **More of the code made readable: how a hit is decided.** The box tests, two hits meeting, a hit landing, throws, the knock-out check, and the pass that runs them every frame. Nothing plays differently.

### Technical
- `src/core/fighter/hit_check.c` (new) replaces `object/batch_hit273.c`: 20 functions. The hit's working record at 0x09358410 and the fields the hit uses are named; the knock-out sides, the throw's damage scaling, the late block and the clash's outcomes are small functions of their own. `hit_land_full` keeps its `anthology_hit_land` wrapper.
- `src/core/fighter/hit_pass.c` (new) replaces `object/batch_hitloop277.c`: 8 functions. The fighters' tries and the pairs whose hits can meet are tables by layout; the two projectile loops are one function.
- Noted while rewriting, and kept: `hit_damage` and `damage_by_values` take the value as a fourth argument; several of these functions answer whatever the last function they call answers, so the calls stay in the PSP code's order.
- docs/PSP_PROGRAM_MAP.md: the two rows point at the new files.
- Checked: parity identical for arcade_fight, attract_mode, arcade_match, free_battle_dramatic, super_finish and the fighters scenarios 01, 03, 05 and 10, run two at a time; they run 21 of the 28 functions. Snapshot test, 200 cases each: 25 identical; the other three (`hit_land` and its two callers) differ only for a random defender pointer in memory the test does not restore, where the first run stuns the defender and the second then finds it stunned.

## 0.188.1
### For players
- **The nightly download is back.** Last night's nightly wasn't published: its notes had grown too long for GitHub. Release and nightly notes are now kept to a length GitHub accepts.

### Technical
- `tools/release_notes.py`: notes over 120,000 characters (GitHub refuses a release body over 125,000, HTTP 422 "body is too long") are cut by `fitted()`: first the technical details give way to a link to CHANGELOG.md at the release's tag or the nightly's commit, then, if still too long, the oldest versions' For players bullets do (with a line saying how many were left out). Used for stable releases and the nightly, on GitHub and GitLab. The nightly since v0.102.5 was 169,664 characters; it is now about 64,000.
- The failed run deleted the previous nightly release and its tag before creating the new one, so there was no nightly until the next run.

## 0.188.0
### For players
- **The code is being made readable, one area at a time.** First: how the game checks a special move's command, how the computer enters one, and how a special or super starts from its command. Nothing plays differently.

### Technical
- `src/core/fighter/commands.c` (new) replaces `object/batch_input266.c` and `object/batch_input267.c`: 43 functions rewritten from register style into plain C. The fighter's, the input timer's and the game's offsets are named, the six copies of the command check share `check_with`, the four "all three buttons" checks share `all_at_once`, and the computer's direction steps share `first_step` / `later_step` / `draw_wait`.
- `src/core/fighter/specials.c` (new) replaces `object/batch_cmd268.c`: 38 functions that start a special or super from its command. Seventeen are rows of one `CommandSpecial` table (command, the reason it may not come out, condition, preparation, number, start); the rest are written out with their own rules (follow-ups, air versions, the supers' extra conditions).
- The rule for these rewrites: memory and results stay identical (parity proves it); the PSP code's stack frames, saved registers and return addresses are no longer reproduced unless something is shown to read them. Calls go through `CALLn` (`guest.h`).
- About 6,900 of the 14,881 functions are still register style, some 1,400 of them run by the scenarios; those come first.
- docs/PSP_PROGRAM_MAP.md: the three rows point at the new files.
- Checked: parity identical for arcade_fight, attract_mode, arcade_match, free_battle and the fighters scenarios 01, 03, 07, 14, 16, 17, 18 and 19, run two at a time; between them they run 59 of the 81 functions (the command check alone about 25,000 times a scenario). Snapshot test, 200 cases each: 79 identical; the other two differ only when a random pointer lands in memory the test does not restore between runs. The full 89-scenario suite was not run for this version.

## 0.187.0
### For players
- **The S-ISMs now play by their own rules** (EX. ANTHOLOGY > S-ISM SELECT, experimental, still OFF by default). Before, every S-ISM played as Alpha 3 with only its look changed:
  - **S-ISM A (red):** the bosses' "Shadaloo" mode the game already has: one bar holding A-ISM's three levels, the meter filling half as fast again; M. Bison is Final Bison.
  - **S-ISM B (blue):** X-ISM's moves, plus **super cancels** (a special on the ground can go straight into a super) and the **parry** (tap forward, or down for a low hit, just before the hit: no damage, both fighters freeze a moment).
  - **S-ISM C (green):** A-ISM's moves, plus **chains** on the ground and in the air (a normal that connects can go into a stronger one: LP, LK, MP, MK, HP, HK), **push block** (blocking, forward and two punches push the opponent back) and the **Alpha counter** also by forward, down, down-forward and two punches or two kicks while blocking.
  - **S-ISM D (pink):** CLASSICAL, with no meter and no supers (Champion Edition).
  - The numbers (parry window, push distance, counter timing) are first guesses, to be matched to Hyper's later.
- **VS screen:** S-ISM A and D now show their S-ISM label (they showed none).
- **Pause:** Hyper's S-ISM gauge dims with the rest of the HUD.

### Technical
- `src/extensions/anthology_rules.c` (new): every rule is an `SFA_FUNC_WRAPPED` extension on decompiled code, active only for a fighter whose player chose an S-ISM (`anthology_fighter_choice`): round_behaviour 0x08831558 (S-ISM A: rule set +371 = 2, the arcade's +0x123 that Hyper sets to 2 / 3 / 4 for red / blue / green; +430 Final Bison; S-ISM D: +431 CLASSICAL), meter_gain 0x0886CA2C and the super gauge test 0x0886C6EC (S-ISM D), fighter_may_start 0x0886C164 (B's super cancel in part 8), fighter_input_edges 0x08859650 (taps, push block's push) and hit_land_full 0x08870A24 (B's parry: the hit marked spent, +127 hold 16 each), fighter_tick_and_routine_64 0x0885B7D4 and fall_step 0x0885AF00 (C's chains through 0x088639CC / 0x08861F68), fighter_punch_and_kick_among 0x0886A264 (C's counter input), vs_name_banner 0x08898F5C (A / D label). S-ISM D's old per-frame meter write is gone for good.
- `anthology_select.c`: the S-ISM gauge's vertex colour halves while paused (GAME + 0x59).
- docs/HYPER_ALPHA.md: "The S-ISM rules in the fight": what Hyper does (zero9 0x295F40), what each S-ISM does here, and Hyper's rule-set tests still to read for exact numbers.
- Checked: headless fights for each rule (meter 0 for D; hadouken into Shinku Hadoken; jump kicks parried; ground and air chains; a push block; the VS label; the dimmed gauge); parity quick check 4 / 4 (boot_to_select, arcade_fight, free_battle, no_extensions) on the first commit. Known open: a black screen with music after pause > MODE MENU > Arcade, seen once in a play test, not reproduced.

## 0.186.0
### For players
- **Every OPTION MODE list is laid out like GAME OPTION:** SCREEN SETTING, SAVE LOAD, EX. SETTING, PLAYER CONFIG and its CONTROLS pages now start their first row where GAME OPTION's does. Labels line up at GAME OPTION's left edge, values sit in one column (GAME OPTION's, or just past the longest label on EX. SETTING's pages), and GAME OPTION's green bar is on every list. Before, each screen had its own place (SCREEN SETTING and PLAYER CONFIG centred, SAVE LOAD further right). This is the same on NORMAL, WIDE and WIDE NATIVE.
- **The pause's BUTTON CONFIG** uses the same columns, with its green bar under the labels too.
- **The pause menu's box and highlight bar are as wide as the longest row:** SCREEN SETTING and PLAYER CONFIG (the PREVIEW fights' last row) ran past both. Every row is centred in the box, FILTER included, which sat a little left.
- **The stray M PUNCH in the pause's BUTTON CONFIG is fixed:** with WIDE NATIVE, Triangle's picture was drawn left of the others. The round-win banner's WIDE NATIVE shift was catching it because it has the same object kind and type.

### Technical
- New `src/extensions/menulist.c` / `.h`: the menus' one layout. It provides GAME OPTION's grid (`menu_row_y`: its twelve rows, and 13 apart from 0x18 for longer lists such as CONTROLS' fourteen; `menu_bar_y`: its bar table), `MENU_X` / `MENU_VALUE_X`, `menu_value_x` (the screen's value column), `menu_rows` (a static list: labels, values, the Cross symbol after a label, greyed rows), `menu_title`, `menu_description`, `menu_page` / `menu_page_step` (a paginated list's x / N and its L / R and left / right on DEFAULT / EXIT), and `menu_bar` (GAME OPTION's bar object, owned by exsetting.c: `exsetting_list_bar`). Host strings go through a ring in guest memory (`menu_str`), replacing EX. SETTING's own pool (`gstr`).
- On it: GAME OPTION's text (0x088B8894 is now `SFA_FUNC_WRAPPED` with `exsetting_game_option_text`; the same strings on the same grid), SCREEN SETTING (`screensetting.c`: rows, values, the Cross symbols; its own bar, kind 0xC type 0xA, hidden, GAME OPTION's in its place, which the FILTER screen moves to its own rows as before), SAVE LOAD (its kind 20 bar hidden likewise), EX. SETTING's pages, PLAYER CONFIG, the CONTROLS pages (symbols, pictures and values to the labels' and values' columns: `SYM_X`, `TWO_SYM_X`), and the pause's BUTTON CONFIG (the game's pictures and ours at `MENU_VALUE_X`, its bar, `exsetting_config_green_bar`, moved left and widened by the same 0x38).
- Pop-up menus (`menulist.h`: `menu_popup_width`, `menu_popup_left`, `menu_popup_text_x`; the game's pause rows are font 3, 12 a letter, centred on x 192 (CONTINUE at 144, BUTTON CONFIG at 114), its panel and bar 160 wide from 112): `pausefilter.c` sizes the pause's panel (once grown) and bar to the longest row shown plus 16, at least 160, centred, with or without the FILTER row, and centres FILTER and the PREVIEW's last row by it.
- `src/extensions/widescreen.c`: the round-win shift of kind 0 type 2 / kind 1 type 12 is now only for the 8-pool's objects (0x09512170, as `find_piece` reads them). The pause's BUTTON CONFIG pictures are kind 0, types 1 - 23, in the 16-pool from 0x09514AB0 down, and Triangle's (type 2) was moved by it while the fight's step is 3.
- Checked: headless frame dumps of every list (NORMAL and WIDE NATIVE), the FILTER screen, CONTROLS' fourteen rows on the screen, the pause's BUTTON CONFIG in WIDE NATIVE (Triangle's picture in the column, before and after a change; not moved in NORMAL before the fix either); the pause menu with SCREEN SETTING (FILTER on) and PLAYER CONFIG (FILTER off) as its last row. pacing_rules, png_cases, difftest; parity identical for option_tour, option_tour_original, screen_setting, save_load, pause_config, pause_config_players, pause_config_original, mode_menu and arcade_fight; wide_fight's WIDE NATIVE check OK.

## 0.185.2
### For players
- **A3MX is listed as a decompilation now, not a recompilation** (the project file recomp.fyi reads). Nothing in the game changes.

### Technical
- `.recomp.json`: `type` is `decomp` and `port` (was `port` and `recomp`), with `approach` and `notes` rewritten for a finished decompilation. The file keeps its name: it is the listing format's (decomps use it too) and the three CI checks read it. `status` is `released` (was `in-progress`).
- docs/ARCHITECTURE.md: the diagram's line for `src/extensions/` no longer says "the recomp's extensions (hooks)".

## 0.185.1
### For players
- **The roadmap and docs now say what is true at 100% decompiled.** Nothing in the game changes.

### Technical
- Docs brought up to date with the finished decompilation; no code changed. docs/ROADMAP.md: "Where things stand" rewritten, and 37 boxes ticked that 0.178.0 - 0.185.0 completed (phase 2's library, graphics, sound and save functions; phase 3's dispatchers, select screens, battle core, fighters and all eleven modes; phase 4's four extensions that were waiting on hooked functions; phase 8's "no translated code runs"). One box added to phase 2 for what is still open there: typed platform interfaces in place of the emulated PSP OS calls.
- docs/ARCHITECTURE.md, docs/DECOMPILING.md, docs/BUILDING.md: extensions are described as wrapped around decompiled functions (hooks are gone), and the translations as the originals the tests compare against. docs/KNOWN_ISSUES.md D3: what parity does and does not cover now.

## 0.185.0
### For players
- **The whole game is decompiled: 14,881 of 14,881 functions, 100% of the program's instructions are now hand-written C.** The last ten: the two text passes, the full printf, the SURVIVAL MODE RANKING screen (the program's largest function) and four stray entry points. Nothing plays differently.

### Technical
- `src/core/object/survival_ranking.c` (new): 0x088C3F1C, about 6,200 instructions written out row by row in the PSP code, as four pages of two `RankList`s drawn by shared row functions (wins, times, points, names; the team page's pairs), with its text buffers, tables and records named. The original's slips are kept (`PAGE2_RIGHT_MARKS`: three time marks drawn from the wrong buffer). Its unreached entry 0x088C4158 (a branch's delay slot the analysis took for a function) runs the same pages from the registers.
- `src/core/object/batch_tails635.c`, `batch_tails636.c`: the two text passes (0x0880B098 with its loop entries 0x0880B30C / 0x0880B3A8, and 0x08812520), `SFA_FUNC_WRAPPED` with selectscreen.c's drawing after them. No hooks remain: `tools/data/hooks.txt` is empty and `BY_HOOK` is gone.
- `src/core/object/batch_tails639.c`: the full vfprintf 0x089F40E0 (floating point e f g E G) with its unreached entry 0x089F4A98; `batch_lib405.c`: vfiprintf's unreached octal entry 0x089F5F94; `loader/pac.c`: pac_load's unreached sound entry 0x08808910.
- docs/PSP_PROGRAM_MAP.md: a row for each; README.md / docs/ROADMAP.md progress bars at 100%.
- Checked: each function by reading it against its translation and by the snapshot test. The ranking screen ran there on all four pages at first rows 0, 3, 7 and 9, with START held and with out-of-range pages (200 cases each, memory identical; records poked to reach "ALL", the colour before the table and a wrapped colour). arcade_fight and attract_mode parity identical after each batch and after merging 0.184.1.

## 0.184.1
### For players
- **PREVIEW can't start again by accident:** holding Cross on the pause menu's QUIT GAME? YES used to start the preview again as soon as SCREEN SETTING or PLAYER CONFIG came back. Now the PREVIEW row stays greyed and ignores Cross for a second after you come back, and until Cross and START are let go on every pad.
- **The PREVIEW fights are one round at TURBO2**, whatever GAME OPTION says. Your GAME OPTION settings are not changed.
- **The pause's BUTTON CONFIG:** the attack pictures all keep to one column (one was seen left of the others and higher).

### Technical
- `src/extensions/preview.c`: `preview_ready()` (new, `preview.h`): no preview running, 60 frames since the last one ended (`ended_at`), and Cross / START let go on every pad since then (`wait_release`, from `preview_pad`). `preview_start` checks it; SCREEN SETTING greys PREVIEW through `disabled()` and PLAYER CONFIG through its own colours (exsetting.c). `start_fight` writes GAME + 76 (ROUNDS 0: 1), + 48 (SPEED 2: TURBO2) and + 118 (0) after copying the options (0x088B8DFC); leaving copies them again, so GAME OPTION shows its own.
- `src/extensions/exsetting.c` (`exsetting_pause_text`): the game's attack pictures get the x (+0x12) most of them have, as well as our row's y.
- Checked: headless dumps: YES with Cross held for two seconds leaves PLAYER CONFIG on a greyed PREVIEW, which turns normal once Cross is up and a second has passed; Cross then starts it again. pacing_rules, png_cases, difftest; parity identical for option_tour, screen_setting and pause_config_players. The pause's BUTTON CONFIG pictures in one column over several frames.

## 0.184.0
### For players
- **More of the game decompiled (906 more functions; 14,871 of 14,881, 99.70% of the program's instructions now hand-written):** fighters' move steps, throws and hit actions, the display-list commands, the training and record pages, the ranking and tournament bracket screens, the boot logo scenes, sound streaming and the voice mixer, the C library (fmod, log, log10, sprintf), the link lobby, and most of the functions the extensions hook into. Nothing plays differently.

### Technical
- `src/core/object/`: batches 525 to 634 (new): `batch_tails525.c` - `batch_tails634.c`, plus register-faithful rewrites of `batch_link410.c` (lobby list rows) and the net123 peer send for the entries into them. Mid-function entries are decompiled as `name_run(c, entry)` helpers.
- Hooked functions are now decompiled too: each is `SFA_FUNC_WRAPPED` with its extension as a before / after function (`int ext(Cpu *c, uint32_t a0, int after)`; nonzero before the call takes over, calling `inner_f_<addr>` itself). Converted: sysdata.c (3), hooks.c (4), selectscreen.c (`selectscreen_own_side`), netplay.c (`netplay_list_menu`), playercfg.c (`playercfg_new_presses`, `playercfg_read_pad`), exsetting.c (`exsetting_config_green_bar`), cheats_unlocks.c (`cheats_unlocks_mode_cleared`, `cheats_unlocks_ism_pluses`). Their addresses left `tools/data/hooks.txt` and `BY_HOOK`; `ext_features.c` gains the `netplay_` and `playercfg_` prefixes. Two hooks remain (the text passes 0x0880B098 / 0x08812520).
- Left: the two text passes, the giant function 0x088C3F1C (and its entry 0x088C4158), vfprintf 0x089F40E0, and the fragments 0x08808910, 0x089F4A98 and 0x089F5F94.
- docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- Checked: each function by reading it against its translation and by the snapshot test (200 cases); the few that differ there differ the same way with the original translation pasted in (harness hangs or bad pointers). Quick parity identical after every batch for the scenarios that reach it, and after the rebase onto 0.183.0 for boot_to_menu, arcade_fight, arcade_match, pause_config, pause_config_players, screen_setting, option_tour, option_tour_original, stick_menus, free_battle_rdramatic, network_match, no_extensions, mode_menu and select_choices.

## 0.183.0
### For players
- **PLAYER CONFIG is a list:** CONTROLS, PREVIEW and EXIT, in place of the five tiles. CONTROLS opens the button pages, one a pad (P1 CONFIG to P4 CONFIG), turned with L / R (or left / right on DEFAULT and EXIT) as EX. SETTING's pages are, with the page number and side arrows. Each page shows its pad's numbered bubble before its name, as on the MODE MENU bar, even with MODE MENU ICONS off.
- **PLAYER CONFIG > PREVIEW:** a fight to play test your buttons. Whichever pad presses Cross on PREVIEW (pads 1 to 4) plays at once, with its own P1 to P4 CONFIG (L2 and R2 too), on GAME OPTION's PLAYER SIDE, against the computer, one random fight after another.
- **The PREVIEW fights pause with the game's pause menu:** START gives CONTINUE, BUTTON CONFIG, FILTER (with the filters on) and, in place of MODE MENU, the screen you came from: SCREEN SETTING or PLAYER CONFIG. QUIT GAME? is the game's question; YES takes you back to that screen, on PREVIEW. What you change in BUTTON CONFIG or FILTER is kept.
- **SCREEN SETTING > PREVIEW, 2P can join:** PRESS (SELECT) TO JOIN replaces PRESS (Circle) TO EXIT. SELECT on pad 1 plays the PLAYER SIDE fighter, SELECT on pad 2 the other one, and either pad can pause. Circle no longer leaves the preview (leave from the pause menu).

### Technical
- `src/extensions/filterpreview.c` is now `preview.c` (+ `preview.h`): one preview for both screens, `preview_start(c, PREVIEW_SCREEN_SETTING | PREVIEW_PLAYER_CONFIG, pad)`, `preview_back(from)` for the screen's cursor, `preview_return_name()` for the pause menu. The 0.181.2 return (options copied into the game state again with 0x088B8DFC, players present and the mode put back) is shared by both. Jump-in is per pad (pads 1 and 2: `jumped[]`, `handing[]`), the other fighter given to pad 2 on its own slot (hooks.c feeds pad 2 into the slot pad 1 doesn't play). The fade-out-and-back on Circle is gone.
- `src/core/task/mode_menu.c`: 0x088325DC (`game_back_to_mode_menu`, decompiled) is now `SFA_FUNC_WRAPPED` with `preview_back_to_mode_menu` (feature menus, `ext_features.c`): during a preview, the pause's YES (its call from 0x08834D00, return address 0x08834EB4) goes to the preview's screen instead; F2 (quitkey_nosave set) still goes to the MODE MENU.
- `src/extensions/pausefilter.c`: the preview's pause is the normal menu (the 0.173.0 FILTER-screen-only pause and its injected START are gone); the last row's text is the preview's screen, centred where the game's MODE MENU was, with or without the FILTER row.
- `src/extensions/exsetting.c`: PLAYER CONFIG (`players_screen`) is a list drawn like EX. SETTING (rows centred as SCREEN SETTING's, Cross symbols, descriptions); the CONTROLS pages (`control_pads[]`, one a pad: a page more is an entry more) use EX. SETTING's arrows and page number; `exsetting_players_reopen` brings PLAYER CONFIG back on PREVIEW. P1 - P4 CONFIG's tiles are no longer drawn.
- `src/extensions/playercfg.c`: `pcfg_swap_in` / `pcfg_swap_out` put the preview pad's config (and L2 / R2) where the game reads its slot's, and back, with the slot's edits from the pause's BUTTON CONFIG going to the pad; `pcfg_swap_hold` around `settings_save` and `store_shutdown` so a3mx.cfg and a3mx.dat always get the configs as they live. `src/platform/main.c`: `preview_route` gives PLAYER CONFIG's pad as pad 1 (before L2 / R2 are split off), `preview_pad` in place of `filterpreview_pad`.
- `src/extensions/padicons.c`: `padicons_bubble` draws one pad's bubble at the end of the text pass (selectscreen.c calls `padicons_draw` with MODE MENU ICONS or menus on; the MODE MENU's icons still need MODE MENU ICONS).
- `tests/scenarios/option_tour.txt`: PLAYER CONFIG's part follows the list (CONTROLS > P1 CONFIG as before, then R to P2 CONFIG, the list's EXIT two rows down). docs/DISPLAY.md and docs/PLAYER_CONFIG.md updated.
- No new hooks; no undecompiled function touched. The pad mapping is main.c's and the existing hooks.c's.
- Checked: headless frame dumps of SCREEN SETTING > PREVIEW (the prompt, pad 1 and pad 2 jumping in and walking, 2P PAUSE, the renamed row, QUIT GAME? YES back on PREVIEW) and PLAYER CONFIG (the list, P1 and P2 pages with bubble and page number, PREVIEW by pad 3 and by pad 1 with PLAYER SIDE 2P: the pad moves its fighter and L2 set to S.COMBO1 LV3 does the super; the pause's BUTTON CONFIG shows pad 3's buttons, its edit saved to P3 CONFIG and P1 CONFIG untouched; SELECT + START to the MODE MENU; without the filters, the three-row pause reading PLAYER CONFIG). pacing_rules, png_cases, difftest; parity identical for option_tour, option_tour_original, screen_setting, pause_config, pause_config_players, quit_to_menu, mode_menu, no_extensions and arcade_fight.

## 0.182.0
### For players
- **More of the game decompiled (3,766 more functions; 13,965 of 14,881, 92.87% of the program's instructions now hand-written):** again functions no test scenario reaches: characters' and objects' move steps, the special-move input checks, the menus and the record pages (save, erase, the stat editor), round results, the ranking table, sprite drawing and more. Nothing plays differently.

### Technical
- `src/core/object/`: batches 446 to 524 (new): `batch_tails446.c` - `batch_tails524.c`, written one by one; near-identical functions share static helpers (and a few, such as the special-move checks, are table driven). docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- Checked: every new function by reading it against its translation, and each one the arcade_fight frame 4600 snapshot reaches by the snapshot test (200 cases). The handful that differ there differ in the same way with the original translation pasted in their place (random bad pointers, a hang, or a host stack overflow in a callee chain), so the differences are the test's own. arcade_fight and attract_mode parity identical after every batch and after the rebase onto 0.181.2.

## 0.181.2
### For players
- **GAME OPTION after SCREEN SETTING > PREVIEW:** coming back from the preview fight, GAME OPTION showed DIFFICULTY and DAMAGE at one star, TIME 30, ROUNDS 1, S.C. GAUGE 0 and both volumes 0. Leaving it then saved those values over your own. Your settings now stay as you set them. The preview's fights also use them now, after the first one. If yours were reset already, set them again in GAME OPTION (or DEFAULT).

### Technical
- `src/extensions/filterpreview.c`: the preview goes from OPTION MODE to Free Battle and back without the MODE MENU, which copies the options into the game state on its way in (0x088B8DFC, `options_to_game` in option_mode.c). Leaving the fight clears that copy (GAME + 45 - 123, + 187 / 188), and GAME OPTION shows and edits it, writing it back into the options as its rows run. Both `start_fight` and `leave_fight` now make that copy as the MODE MENU does. The players present (GAME + 0x35, which the original BUTTON CONFIG reads to choose whose buttons it shows) are also put back as OPTION MODE had them; leaving the fight left them cleared.
- Checked: headless run, PREVIEW then Circle back, out of SCREEN SETTING and into GAME OPTION: the values are the saved ones (before: all at their lowest, as in the report). SCREEN SETTING, EX. SETTING, PLAYER CONFIG (P1 CONFIG) and SAVE / LOAD after a PREVIEW match the same pages without one; they read the saved settings directly, not a copy. difftest, pacing_rules and the screen_setting parity scenario pass.

## 0.181.1
### For players
- **SCREEN SETTING > PREVIEW with GAME OPTION > PLAYER SIDE on 2P:** pressing SELECT on pad 1 to jump in turned the computer off but gave you nothing to play. You now jump in on the 2P side, as a 2P-side player starts any fight, and SELECT again hands that fighter back to the computer. PLAYER SIDE 1P plays as before.
- **PREVIEW, handing back in the air:** pressing SELECT to hand your fighter back to the computer while jumping left it standing in the air for a moment before it dropped. Your buttons now stop at once, the fighter falls and lands, and the computer takes over on the floor. SELECT again before it lands keeps you in.

### Technical
- `src/extensions/filterpreview.c`: Free Battle is now chosen from player 1's slot (GAME + 0x35 = 2 when 0x08AD8FE4, the local pad's slot, is 1 for PLAYER SIDE 2P), as the MODE MENU chooses it from that slot, so the select sets fighter 2 up for the player; the jump-in's computer flag (+373) and pad (+336) are kept and restored on that fighter. A hand back while the fighter's +73 (in the air) is set waits for it to clear (at most 300 frames), with player 1's buttons cut meanwhile; a round ending first hands it back as well.
- `src/extensions/widescreen.c` (`widescreen_plain_halves`): parentheses round the first `&&` group (0.180.4's `||`), which clang flagged with -Wlogical-op-parentheses. The logic is unchanged.
- Checked: headless frame dumps of PREVIEW with PLAYER SIDE 2P (SELECT, then down held: fighter 2 crouches and blocks), 1P (fighter 1 does, as before), and a jump with SELECT pressed mid-air (the fighter falls, lands, then the computer plays; buttons after it are ignored). Non-parity tests and the screen_setting, arcade_match and wide_fight parity scenarios pass.

## 0.181.0
### For players
- **The I-ISM wipe's I is thicker:** its stem is 80 pixels wide instead of 64, and its serifs 40 high instead of 32, so the I reads as solidly as the X, A and V (with i_ism_display on). The yellow and the gold logo are as before.
- **More of the game decompiled (3,163 functions, 62.27% of the program's instructions now hand-written):** this time functions no test scenario reaches: the step dispatchers of the moves and objects the scenarios don't play, characters' and objects' move steps and the ends of routines, small searches and checks, and the library's multiply and compare of doubles. Nothing plays differently.

### Technical
- `src/core/object/`: batches 436 to 445 (new): `batch_float436.c`, `batch_steps437.c` (569 dispatchers, one line each), `batch_shapes438.c` and `batch_shapes442.c` (959 functions in 30 repeated shapes, each shape a helper), `batch_tails439.c`, `batch_tails440.c`, `batch_small441.c`, `batch_tails443.c` - `batch_tails445.c` (written one by one). docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- New test tool: `src/core/snaptest.c`, `a3mx --work work --headless --no-extensions --snaptest SNAP LIST [N]` (docs/TESTS.md). It runs each listed function from a user-RAM snapshot (`--snap FRAME:FILE`) with random registers and arguments, as the original translation and as the hand-written function, and compares user RAM, the low 64 KB, the scratchpad, VRAM and the saved registers. A case that differs is run as the original again and only counts when that repeats; a bad pointer that faults stops the case; a function gets at most 5 seconds. `decomp.c` can run one chosen function as the original (`decomp_set_original_one`), and `rt_fatal` and calls into the OS jump back to the test while it runs (`main.c`).
- `src/extensions/i_ism_display.c`: the I's quads (`I_LEFT`, `I_MIDDLE`, `I_RIGHT`): serifs 24 - 64 and 192 - 232, the stem's middle column 24 - 104 (screen 152 - 232).
- Checked: every new function by reading it against its translation and by the snapshot test from the arcade_fight frame 4600 snapshot (200 cases each). Its only differences came from random bad pointers: writes into memory the test does not restore, which the step dispatchers' handlers then read; the code of those functions is the translations' line for line. arcade_fight and attract_mode parity identical after the batches; the difftest for the doubles (2,000,000 cases each). The I-ISM wipe by frame dumps (WIDE NATIVE, with and without the logo).

## 0.180.6
### For players
- **ALPHA SELECT on the character select screen:** for some characters (AKUMA among them) the name strip beside the panel's tape (1P AKUMA) stayed on screen on its own while the panel slid out between ALPHA SELECT, MODE SELECT and ISM SELECT. It now slides out and back in with the panel, as RYU's always did. Seen in WIDE NATIVE; the same code runs in every screen size.

### Technical
- `src/extensions/anthology_select.c` (`back_offset`): the panel's slide-out and slide-in moved the name strip by its pictures 244 / 280 (245 / 281 for player 2). Some characters' names are a picture of their own drawn by the same sprite (AKUMA's 286; RYU's name is part of 280), which was left where it was. The strip's sprite is now remembered from 244 / 280, and every picture it draws moves with it.
- Checked: Arcade with ALPHA SELECT and S-ISM SELECT on (your settings), player 1 as AKUMA, WIDE NATIVE (software renderer, frame dumps every 5 frames): the strip leaves and comes back with the panel at each step; RYU unchanged.

## 0.180.5
### For players
- **WIDE NATIVE, the win screen in Arcade (and DRAMATIC BATTLE's story fights):** the second scrolling column on the right (THE NEXT CONFRONTATION, or GLORY? CAN YOU MATCH THE WAY OF GLORY?) now moves out to the 16:9 edge with the WINNER column, in the same order as on the 4:3 screen. It used to stay at the 4:3 picture's side, inside the moved WINNER column. NORMAL and WIDE were never affected.

### Technical
- `src/extensions/widescreen.c` (`widescreen_edge_shift`): the win screen's and the CONTINUE / SELECT / EXIT screen's column rule (kind 18) now takes type 3 as well as types 4 and 6. Type 3 is Arcade's outer right column (x 372, outside WINNER at 356); Free Battle's win screen has no type 3.
- Checked: arcade_match in WIDE NATIVE (software renderer, frame dumps): WINNER and the second column both at the right edge, WINNER inside; the quote and translucent bands stop at WINNER (0.180.4). DRAMATIC BATTLE's win screens (player and computer winning) checked the same way.

## 0.180.4
### For players
- **WIDE NATIVE, the win screen after a fight:** the dark red band under the winner's quote now stops at the scrolling columns on each side, as it does on the 4:3 screen. It used to run on to the screen's edges behind both columns. NORMAL and WIDE were never affected.

### Technical
- `src/extensions/widescreen.c` (`widescreen_plain_halves`): the band (a plain rectangle, step 4 type 1) is moved 48 out each side to the columns (`widescreen_plain_adjust`), which makes it span the whole 4:3 picture, so the renderer carried it on to the 16:9 sides. It is now drawn in two halves, like the profile screen's text box, so it ends where it is drawn.
- Checked: Free Battle win screen in WIDE NATIVE (software renderer, frame dumps): the band runs from the left column's inner edge to the right column's, with nothing outside them; NORMAL's band likewise ends at the right column.

## 0.180.3
### For players
- **WIDE NATIVE, the CONTINUE / SELECT / EXIT screen after a Free Battle:** the scrolling columns down the sides (STREET FIGHTER ALPHA3 on the left, WINNER and the name on the right) now stay at the 16:9 screen's edges, as on the win screen before it. They used to jump back to the 4:3 picture's sides as the menu faded in. NORMAL and WIDE were never affected.

### Technical
- `src/extensions/widescreen.c` (`widescreen_edge_shift`): the rule that moves the win screen's columns (kind 18 types 4 and 6) out by the margin applied only to the win screen (GAME + 2 = 2, + 4 = 4). The menu after it is a screen of its own (GAME + 2 = 3) that keeps the same columns scrolling, and is now covered too.
- Checked: Free Battle in WIDE NATIVE (software renderer, frame dumps), the fight lost, then the win screen and the CONTINUE / SELECT / EXIT screen: the columns stay at the 16:9 edges throughout.

## 0.180.2
### For players
- **WIDE NATIVE, BIRDIE's stage:** as the VS screen wiped into the stage, the railway signal and the red girders stood 48 pixels to the right of where they belong for the moment before the fighters appeared, then jumped back. They are now in place from the first frame. The same went for a piece of SODOM's stage. NORMAL and WIDE were never affected.

### Technical
- `src/extensions/widescreen.c` (`widescreen_edge_shift`, `widescreen_edge_copy`): the map and VS screens' rule that moves their side pieces out by the margin (kind 19 types 4 - 7, kind 14 types 0 and 2) also matched stage objects of the same kind and type, which are drawn under the wipe that ends the VS screen (BIRDIE: kind 19 types 4 and 5; SODOM: kind 14 type 0). The screens' pieces are in the 32-pool; a stage's objects in the 16-pool (`core/stage/objects.c`, object_make_16), which the rule now leaves alone.
- Checked: BIRDIE's stage in WIDE NATIVE (Free Battle, software renderer, frame dumps) has the signal and girders in place through the wipe and into the fight; `--hash-log` of arcade_fight in WIDE NATIVE (map and VS screens) identical before and after, built with the same VERSION.

## 0.180.1
### For players
- **Back to the MODE MENU from a mode, the auto-save's pause is shorter:** about a third of a second instead of 0.87 s on the RTX 4070 laptop (OpenGL 873 -> 328 ms, Direct3D 12 871 -> 341 - 374 ms). The picture is held while the game saves, as before. What is left is the time the back / cancel sound is still playing; it is no longer clipped at its end.

### Technical
- `src/platform/main.c` (`rt_display_held_fast`) / `hle_sys.c` (`audio_out`): a paced hold (`rt_hold_display_paced`) is paced only while the game is making sound: a frame where any channel has a sample above 16, or the frame after one. Once the game is silent, the held frames run at full speed. Held frames at full speed no longer queue their silence, so sound queued before them plays out instead of being skipped as late (`host_sdl.c`). The auto-save used to skip 50 ms of the cancel sound's end this way: "running late, 50 ms ... skipped".
- The frames themselves don't change, only how long they take, so the game's state and the recorded sound are the same.
- This covers every paced hold:
  - the auto-save on the way back from any mode (`sysdata.c`), and the same with a failed save (it continues as before) or with F2 (no save: no hold);
  - OPTION MODE's start (`exsetting.c`, 30 frames for the MODE MENU's confirm sound);
  - its SAVE / LOAD rows and the EX. SETTING page switch;
  - World Tour and ENTRY MODE's loads.
  Each is paced while its sound plays, then fast. A hold during which music keeps playing stays paced throughout, as before.
- Checked:
  - `--hash-log` identical before and after (both built as 0.179.3): a run through the auto-save twice (OPTION MODE and back, twice, then ARCADE), arcade_fight, quit_to_menu;
  - the game's own sound (`--record-audio`) byte-identical;
  - the settings (`a3mx.dat`, `a3mx.cfg`) written byte-identically, and read back in a new run;
  - ctest pacing_rules passed.
  The sound as heard was not recorded: the host queue no longer reports skipping any of it.

## 0.180.0
### For players
- **SCREEN SETTING > PREVIEW keeps going:** when a fight's round ends, the picture fades to black and another fight starts (two new random fighters on a new random stage), until you press Circle to go back to SCREEN SETTING. You get as long as you like to judge a filter.
- **Jump in with SELECT:** in the preview, player 1's SELECT takes over fighter 1 with player 1's controls, and the PRESS (Circle) TO EXIT prompt goes away (Circle is a button of the fight then). SELECT again hands the fighter back to the computer and the prompt comes back. You stay in from fight to fight until you press SELECT again. In the preview SELECT does nothing else (whatever it is normally mapped to is not passed on). SELECT + START still goes back to the MODE MENU.
- **PREVIEW now works where filters can't be shown:** where no renderer here can draw a filter (the Vulkan / Direct3D 12 / Metal renderers without librashader's runtime for them), PREVIEW is no longer greyed out. The fights run as usual, but START does not open the FILTER screen, since no filter could be applied.
- **The greyed FILTER now reads UNAVAILABLE** instead of OPENGL ONLY, which wasn't true (a librashader with the other runtimes works there too). The FILTER screen's note says NO COMPATIBLE RENDERER FOUND.

### Technical
- `src/extensions/filterpreview.c`: the round's end now fades to black and calls `next_fight` (the mode left as `leave_fight` leaves it, now `end_fight`, then `start_fight` again) in place of going back to OPTION MODE; the new fight fades in from the black once it is up (`unfade_step`). Circle during that fade still goes back. Player 1's SELECT is acted on when it is let go without a START pressed while it was held, so SELECT + START (quitkey) doesn't also toggle. Jumped in: fighter 1's +373 (played by the computer) and +336 (its pad) are put back as the select set them up for player 1 (read on the fight's first frame) instead of being forced to the computer's each frame; player 1's buttons pass to the game except SELECT; Circle doesn't leave and the prompt isn't drawn. START reaches the game only when `shader_unavailable()` is NULL.
- `src/extensions/screensetting.c`: PREVIEW is no longer `disabled()` by `shader_unavailable()`; FILTER still is. `ge_sdlgpu.c`: the reason is now "UNAVAILABLE" (fits the 11-letter value). `filterscreen.c`: "NO COMPATIBLE RENDERER FOUND."
- The preview runs only with the shaders feature, which the parity scenarios don't turn on, so their hashes are not affected. No undecompiled code is hooked: the changes are in the extension's own logic.
- Checked (software renderer, scripted input): 16,000 frames of PREVIEW ran four fights back to back, each fading out at the round's end and in on the next VS screen; SELECT at frame 3200 let player 1 walk fighter 1 forward, Circle while in did nothing and the prompt was gone, SELECT again brought the computer and the prompt back, and Circle then faded back to SCREEN SETTING on PREVIEW. Not run on a renderer without FILTER (the UNAVAILABLE path), which needs Vulkan / Direct3D 12 without librashader's runtime.

## 0.179.3
### For players
- **WIDE NATIVE: the character select screen's "1P RYU 1P RYU ..." row is readable again for every fighter.** A name of more than three letters (BIRDIE, E.HONDA, KARIN, BLANKA ...) was drawn over copies of itself, a garbled row, from 0.166.1 on. RYU, KEN, DAN and GUY looked right, which is why it went unnoticed.

### Technical
- `src/extensions/widescreen.c` (`widescreen_edge_copy`): the 1P / 2P name rows (kind 16 type 6, drawer 2) are drawn again one period to each side. The period was taken as 64 units, which is the period of a three-letter name only. The game keeps the row's own period in the sprite's + 76 (8.8 fixed point): 0x4000 (64) for "1P RYU", 0x5000 (80) for "1P BLANKA", and so on. Measured from the row's jump back as the cursor moved: 63 / 64 at 0x4000, 78 / 79 at 0x5000. That value is used now, with 64 if it is ever 0.
- The renderers and the 0.179.1 texture cache are not involved: the software renderer drew the same garbled row, and so did a build with 0.179.0's texture cache.
- `last_run.txt` (and the log) now say which present mode the Vulkan / Direct3D 12 / Metal renderers' swapchain has: `present_mode=VSYNC` (waits for the refresh, never tears: Vulkan FIFO, Direct3D 12 `Present(1, 0)`, Metal `displaySyncEnabled`) or `IMMEDIATE` with VSYNC off (may tear; MAILBOX if IMMEDIATE is not offered). If SDL refuses a mode, a warning now says so and the old mode is kept; before, the refusal was silent (`ge_sdlgpu.c` `gpu_vsync`, `perf.c`). Measured on the RTX 4070 laptop: VSYNC ON gets VSYNC and OFF gets IMMEDIATE, on Vulkan and Direct3D 12, windowed and full screen.
- Looked into on the way, not changed:
  - The ~870 ms pause on going back to the MODE MENU from a mode is the settings' auto-save. The picture is held, paced, while the save runs its own frames (`sysdata.c`, `rt_hold_display_paced`); no frame takes longer than 23 ms. It is the same on OpenGL, Direct3D 12 and 0.179.0.
  - Direct3D 12 in fights: a 14,000-frame run of preview fights showed no hitch over 151 ms, and none in the fights. The 100 - 470 ms and 2.8 s fight hitches in a 19-minute session were not reproduced.
  - SCREEN SIZE NORMAL (also after switching from WIDE NATIVE in SCREEN SETTING, or through WIDE): the bands' pictures as drawn are whole. The STREET FIGHTER ALPHA3 band over the portrait lines up with the rest in every frame, measured on the software renderer and on Direct3D 12 at x4, fresh and switched. Just after the cursor moves, the new "1P NAME" row drops in through the PLAYER SELECT band for a few frames; the original game does the same (pixel-identical with `--reference` and few extensions).
  - VSYNC: the "the swap doesn't wait" fallback (pacing.c) can trip on Vulkan / Direct3D 12 when a held picture ends (OPTION MODE, SCREEN SETTING, a save). The frames held back go into the swapchain's queue without waiting, and more than a quarter of a 120-frame check comes back early. Pacing then moves to the 60.00 Hz timer until the window changes. The present mode stays VSYNC, so nothing tears; only how frames are timed changes. That is why one Direct3D 12 log said "timer" and another "the monitor".
- Checked: `--hash-log` of arcade_fight identical before and after in NORMAL and in WIDE NATIVE (both built as 0.179.2). On a select screen where the cursor moves over the fighters (WIDE NATIVE), the fighters' hash is identical. The memory and picture hashes differ from the first move off RYU (frame 1963), as the row is drawn in other places. The select screen was checked by eye on Direct3D 12 before and after (RYU, CODY, VEGA, KEN, E.HONDA, KARIN, BLANKA).

## 0.179.2
### For players
- **The S-ISM wipe's S, redrawn with a steeper, cleaner middle:** the S (every S-ISM, each in its colours) keeps its rounded bends, but its middle now slopes as steeply as the Z of the Japanese version's Z-ISM wipe, and its open ends are cut at a slant to points on the 4:3 picture's corners, as the I-ISM's I's serifs reach the sides. The edges step evenly, one row at a time, instead of the big uneven steps of 0.175.1's shallow middle. In WIDE NATIVE the margins stay the wipe's colour.

### Technical
- `i_ism_display.c`: the S is still a stroke 48 wide with rounded bends, now along (384, 32), (80, 32), (304, 192), (0, 192) in the column's rows from y 16 (the screen's top), so the diagonal runs 7 pixels across for every 5 rows (the Z-ISM's slope, measured from Dan's 4:3 screenshot of the Japanese version: 7 across per 6 rows of the 272-row screen). `in_s` cuts the top bar's right end from x 384 on row 8 and the bottom bar's left end from x 0 on row 215, each slanting 7 per 5 rows (the diagonal's slope mirrored). `make_s` samples every row at its middle (was every 2 rows: steps 9 - 10 pixels across and 2 - 3 screen rows down), each row's open part a quad lengthened while the next row's is the same (118 / 146 / 118 quads in the three columns). The Z-ISM's own shape is not on the US disc (the program's wipe shapes are X, A and V only), so the slope was taken from the screenshot.
- Checked: compiled with no warnings. Not run in game: the S-ISM wipe needs the Anthology files and an S-ISM chosen, and the parity scenarios run with `anthology` off, so their hashes don't reach this code. The shape's place and scale were read from a run (the shapes' y scale 1, offset 8, the columns' place y -16 at rest): the game's 224 rows are stretched to 272 on the way to the screen, so each row is 4 or 5 pixels tall at scale 4.

## 0.179.1
### For players
- **Fewer stutters in fights, on every renderer:** the 50 - 300 ms pauses as a fight began (seen in the FILTER preview fight, on OpenGL, Vulkan, Direct3D 12, Metal and the software renderer alike) are gone on Windows (measured on Vulkan, OpenGL and Direct3D 12; the Mac is not checked yet), and so is the 20 - 100 ms one every 10 seconds on Direct3D 12. On the RTX 4070 laptop the preview fight's longest frame went from 219 - 300 ms to 17 ms. Nothing plays differently.

### Technical
- **Fighters and stages from `assets/` (the main cause):** the first time Windows opens a file after it starts, or after the virus scanner's definitions change, it scans it, about 2 - 3 ms a file here (`open` 204 ms for a stage folder's 93 files, 3.5 ms the second time). An archive built from `assets/` opens 15 - 100 files (raw entries, `.pad` files, newer PNGs), so its first build held the game's thread: measured in the preview fight, `pl00_u` 73 ms, `pl11_u` 90 ms, `st15` 283 ms, each a hitch on screen; `disc_kb` stayed 0 because those reads are not the disc's. `src/platform/hle_io.c`: a thread of low priority (SDL) opens and closes every file a build always reads once at the start, the fighters' and stages' folders first, then the rest; not PNGs, TXTs or `sprites/`, which a build opens only when edited. It reads nothing for the game. The log ends with `assets: N files opened ahead in T s` (about 6,700 files: 20 - 27 s cold, 0.5 s once scanned). Not with `--fast`. docs/ASSET_LOADING.md.
- **Music (ATRAC3 / ATRAC3+):** `sceAtracSetDataAndGetID` decoded the whole track at once on the game's thread, 15 - 65 ms for a fight's music as it started. `src/platform/atrac_decode.cpp` / `hle_atrac.c`: the file is copied and decoded as it is played, frame after frame through one decoder, keeping the samples for the loop, so every sample is the one the whole-file decode gave.
- **Direct3D 12, every 600 frames:** the texture cache freed every texture unused for 10 seconds on each 600th frame, hundreds at once in a fight, and SDL GPU's Direct3D 12 (a committed resource per texture) took 20 - 100 ms destroying them in the next frame's submit: hitches at frames 1801, 2401, 3001 ... (arcade_fight: 108, 65, 57 ms with 685, 336, 245 freed). `src/platform/ge_texcache.c`: two small slots each frame and one large one every 8 frames are looked at, so every slot once in 512 frames and never more than three textures freed in a frame. After: those frames 17 - 18 ms.
- Not changed, found on the way: the ~68 ms pauses on entering OPTION MODE and SCREEN SETTING and on starting the preview are the extensions' held display (`rt_hold_display`, by design, while the screen is built behind), each followed by one ~33 ms frame as the swap queue fills again; `hitch_1` at frame ~254 is the boot screens held by `boot_to_menu`.
- Checked: `--hash-log` of arcade_fight (6000 frames, headless) identical before and after, with `--no-assets` and with the assets/ folder (the version number aside: the boot screens write it into memory, so 0.179.1 differs from 0.179.0 in frames 139 - 479; built as 0.179.0 the hashes match exactly), and the two sound channels it recorded (`--record-audio`, 100 s and 76 s) byte-identical; ctest pacing_rules, png_cases, asset_pac, assets_in_game, stage_strips and pac_roundtrip passed. Timed runs on the RTX 4070 laptop (windowed, `--perf-log`): the preview fight with Dan's settings on Vulkan and OpenGL, arcade_fight on Direct3D 12 and OpenGL. The full parity suite has not been run.

## 0.179.0
### For players
- **More of the game decompiled (166 functions, 54.17% of the program now), and with it every function the test scenarios run:** the sound engine's sequencer (a track's events read and carried out, notes started and bent, voices found for them, and the tick that plays it all), the sound's own thread and its queue of requests, a round's set-up and what follows a fight by the kind of game, a mode's start, the practice mode's menu and dummy, the lobby's screens of the link play (a player picked, a match asked for and agreed, the rules set and shown, the game made ready), the frame's text drawn and the screens swapped, the library's printing of numbers into text, its power routine, square root and more of its arithmetic for doubles, and the program's start and exit. Nothing plays differently.

### Technical
- `src/core/object/`: batches 399 to 435, `batch_train399.c` - `batch_float435.c` (new). docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- Every function a parity scenario runs now has a decompiled body, apart from three the analysis has no listing for (0x088888E8, 0x088889A0, 0x08834AC8). What is left is only checked by reading until scenarios reach more of the game (the practice mode, more of the link play).
- `batch_lib433.c`: the library's `powf` keeps the original's order of float operations in its expressions and turns the compiler's fused multiply-add off for the file.
- `src/core/difftest.c`: float and double routines can be tested now (generators for floats and doubles; a case says whether its result is in v0, v0/v1 or f0). 17 new cases: `powf` and its core (with the library's way of reporting errors set to each of its four values), the square root, scaling, sign copy, the doubles' add, subtract, divide, negate and rounding, and the conversions between floats, doubles and whole numbers. It found one wrong branch in the new `powf` (a number below the usual form was not read back after being scaled up), fixed before release. docs/TESTS.md.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each group of batches; the difftest's 27 routines match their originals on 2,000,000 inputs each. 102 of these functions are not run by any scenario: 11 of the practice mode, 53 of the sound sequencer (events and settings the game's music does not use), the 17 maths routines of batches 434 and 435 (under the difftest instead), and small pieces of the library, the lobby and the engine's other game kinds.

## 0.178.1
### For players
- Nothing changes in the game. The software renderer draws exactly the same pictures, about a quarter faster, so the full test suite finishes sooner.

### Technical
- **Nightly CI fixed (`tools/pins.py --check`):** the pin of `cmake/patches/sdl-gpu-native-handles.patch` (0.176.0) was taken from a Windows checkout, where the patch had CRLF line endings. Git stores it with LF, so the Linux runners got other bytes and another SHA-256. `.gitattributes`: `*.patch text eol=lf`, so every checkout has the stored bytes; the pin (tools/data/pins.json, docs/DEPENDENCIES.md) is now the LF file's `135150...ffd4`. The patch itself is unchanged. On Windows, SDL3 in `.tools` is built once more (cmake/SDL3.cmake stamps the patch's SHA-256).
- `src/platform/ge_soft.c`: the drawing registers are decoded once per primitive (`st_load`) instead of for every pixel and texel. A triangle's covered pixels in each row are found by halving: each edge's value rises or falls with x through monotonic rounding steps, so the covered pixels form one run. The per-pixel helpers are always inlined, and `(int)floorf` is replaced with `ifloor`, which gives the same integer for every float without the library call. Texels and frame buffer pixels are still read from memory for every pixel, so a texture drawn from the frame buffer being drawn behaves as before.
- Why `ctest` was ~10x slower than the decomp's own parity runs: rendering was 85% of a test's frame time (12.4 of 14.6 ms in arcade_fight), and the decomp runs skip it (`--renderer lazy`, memory hashes only, 4 scenarios at once). ctest keeps the picture check. On a desktop, raise `-j` as docs/TESTS.md says (about half the core count).
- Checked: all 89 scenarios (both screen sizes for the 3 wide ones) run with the 0.178.0 and the new build gave byte-identical `--hash-log` files, with memory, picture and fighters hashes for every frame. The total run time went from 16,788 s to 12,694 s (x1.32). arcade_fight: busy render 12.4 ms down to about 8 ms a frame.

## 0.178.0
### For players
- **Much more of the game decompiled (761 functions, 52.03% of the program now):** the judge of a round and the fight's frame, a round's start and end, the pause menu, the attract mode's script, the save screen with its waits and the settings saved and loaded by the game itself, the fight's status display laid out, the cpu's choices, 29 characters' move inputs, a fighter's walk, names drawn with the system's font, and the link play's rooms, player lists, requests and course. For the first time the library the game is built on is decompiled too: the frame's start and its drawing lists, the drawing hardware's set-up and commands, the sound's voices, banks, sequences and requests, the music stream's thread, the save dialog, the frame's memory pools, its own arithmetic for doubles, and the program's entry. Nothing plays differently.

### Technical
- `src/core/object/`: batches 307 to 398, `batch_net307.c` - `batch_lib398.c` (new). docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- The library (0x089E347C on) is written the same way as the game's code. Its routines' shared ends and mid-loop entries, which the analysis lists as functions of their own, are small functions the bodies end in (`tail_...`).
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each group of batches. Of batches 379 to 398, 21 small library pieces (shared ends, parts of the arithmetic, the channels let go) are not run by any scenario.

## 0.177.1
### For players
- **FILTER's library built before 0.176.0 (OpenGL only) is now noticed:** the launcher's Dependencies tab no longer counts it as there and offers **Get librashader...** again, which makes it with the runtimes FILTER needs on the other renderers (Metal on macOS, Vulkan and Direct3D 12 on Windows, Vulkan on Linux). A build ends with a note saying the same. Before, the launcher showed it as found and hid the button, so FILTER stayed OPENGL ONLY on Metal (found on a Mac). Until it is made again the old one is still used, so FILTER works on OpenGL as before.

### Technical
- `src/launcher/deps.cpp` / `deps.h`: `Dep::kind`, the runtimes this system wants (`pins.json` `prebuilt.<system>.kind`); the library in the tools folder's `librashader/` whose `a3mx-built.txt` (`<commit> <kind>`) names another kind is not `here`, and its detail says which it has. A library without a stamp (put there by hand) or found elsewhere is taken as it is.
- `tools/librashader.py`: `stale()`, the kind of an out-of-date library in `.tools/librashader/` (`main` already makes it again when run, as the stamp differs). `tools/build.py`: after a build, a note when it is out of date. docs/DISPLAY.md.
- **Metal tried on a Mac (M1 Pro, 120 Hz) with FILTER:** after `./build.sh --librashader` made the library with Metal, CRT GUEST draws on the Metal renderer; 11,719 frames, 3.8 ms busy a frame (present 1.6 ms with the filter, 0.5 without), the same hitches as without it. docs/BUILDING.md no longer calls Metal untested or the GPU renderer FILTER-less.
- Checked: `deps_list` on a tools folder with stamps `opengl` (not here, with the note), `opengl+vulkan+d3d12` and none (here); `stale()` the same; `deps.cpp` compiles. Not run on a Mac.

## 0.177.0
### For players
- **More of the game decompiled (20 functions, 45.05% of the program now):** the block's start and first step, an air move's way down with its attack and throw, a forward dash that can turn into a move, a reaching grab, a rolling attack with its sparks, two held projectiles' releases, three helper fighters' starts, an entrance that walks in, the taunt's wait, the side mark's start, the piece that follows characters 17 and 19, the screen object that serves each frame's requests, and the wireless link's peer and list entries. Nothing plays differently.

### Technical
- `src/core/object/`: `batch_steps301.c` - `batch_steps306.c` (new). docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each batch, and every one of these functions runs in a scenario.

## 0.176.0
### For players
- **FILTER now works with the Vulkan and DirectX 12 renderers** (and Metal on macOS, built but not yet tried on a Mac): the same shaders, drawn by librashader's own runtime for that API. The eleven tuned filters look the same as with OpenGL. Where it can't be had (see below), SCREEN SETTING still greys FILTER with OPENGL ONLY and the log says why.
- **Windows: `build.cmd` now also fetches Microsoft's shader compiler** (the pinned DirectXShaderCompiler release, about 32 MB, once) and puts `dxcompiler.dll` and `dxil.dll` beside the game: FILTER with DirectX 12 compiles its shaders with them. OpenGL and Vulkan don't need them.
- librashader (FILTER's library) is built with more runtimes now: OpenGL plus Vulkan and Direct3D 12 on Windows, Vulkan on Linux, Metal on macOS (still no Direct3D 9 / 11). One built before (OpenGL only) is built or downloaded again.

### Technical
- SDL: `cmake/patches/sdl-gpu-native-handles.patch` (4 files, ~110 lines), applied when SDL is built (`cmake/SDL3.cmake` PATCH_COMMAND, `tools/sdl3.py`) by the new `tools/apply_patch.py` (exact or the build stops; needs no git or patch). It adds SDL_GPU's native objects as device properties: Vulkan instance / physical device / device / queue / queue family, Direct3D 12 device / command queue, Metal device / command queue, and two functions giving a command buffer's and a texture's native object (with the layout or state SDL keeps the texture in outside passes). No new exported functions. Listed in docs/DEPENDENCIES.md under the new "Patches to dependencies" (`pins.json` "patches", checked by `tools/pins.py`), to drop once SDL has its own way (libsdl-org/SDL#10876). Not offered upstream as it is: SDL takes no AI-written code. An SDL built without the patch (the launcher-only preset, without Python) just leaves FILTER OPENGL ONLY.
- `shader_sdlgpu.c` (new): FILTER for `ge_sdlgpu.c`. Each frame with a filter: the target blitted into 480 x 272, then natively into SDL's command buffer the output's barrier (Vulkan: to COLOR_ATTACHMENT_OPTIMAL; Direct3D 12: input PIXEL_SHADER_RESOURCE, output RENDER_TARGET), the chain's frame, the barriers back, and that command buffer submitted before SDL's present pass (so Direct3D 12's descriptor heaps set by librashader never meet SDL's). `shader_sdlgpu_mtl.m` (new): the Metal runtime (Objective-C, `-fobjc-arc`; `enable_language(OBJC)` on Apple). `src/platform/vk_min/vulkan/vulkan.h` (new): the few Vulkan declarations needed, so no Vulkan SDK. `shader_gl.c` shares its library loading, failure marks and description with it; `--dump-filtered` reads the SDL GPU renderer's filtered frame too.
- `tools/librashader.py`: runtimes per system (`runtime-opengl,runtime-vulkan,runtime-d3d12` / `runtime-opengl,runtime-vulkan` / `runtime-opengl,runtime-metal`), the build's kind in its stamp; a published prebuilt is used only when its `kind` matches. `.gitlab-ci.yml`: the publish jobs at `0.12.1-full`, and a macOS one. `pins.json`: the prebuilt entries (to be published), the dxc release now also used by `tools/build.py` on Windows (`dxc_beside`); `tools/downloads.py` and the launcher's Dependencies tab list it.
- Checked (Windows, RTX 4070): the eleven tuned filters on Vulkan and Direct3D 12 against OpenGL, two frames each (`--dump-filtered`): no pixel over a tolerance of 24 but one (Direct3D 12, CRT ROYALE: 25 of 255); Vulkan within 6 levels of 255 and nine of the eleven within 1 on both. CRT ROYALE on Direct3D 12 differs most: by 1 level on average, 17% of its pixels by more than 8, 57 pixels of 2 million by more than 16 (librashader compiles its dozen float passes for Direct3D 12 through SPIR-V to DXIL, whose rounding differs from OpenGL's GLSL compiler); not visible side by side; the game identical on all 6,000 frames of arcade_fight with FILTER on (Vulkan with CRT GUEST, Direct3D 12 with CRT ROYALE) against OpenGL without; Direct3D 12 without the DXC libraries greys FILTER with the reason. Metal: not run yet.
- Docs: DISPLAY.md (FILTER on every GPU renderer; the library's runtimes), BUILDING.md (the renderers, the DXC download), ARCHITECTURE.md (platform), DEPENDENCIES.md (patches).

## 0.175.1
### For players
- **The I-ISM and S-ISM wipes reach the 4:3 edges, as the X-ISM's X does:** the points of the I's serifs now touch the 4:3 picture's sides (they stopped 16 short) and its stem is as wide as the VS screen's middle bar behind it; the S (every S-ISM, each in its colours) is redrawn: its ends and the outsides of its curves meet the sides (it ran from x 42 to 342) and its middle slopes down from left to right instead of lying flat. In WIDE NATIVE the margins stay the wipe's colour beside the S's ends. The logo's line spacing is unchanged (the game's own, as in the X-, A- and V-ISM wipes into a fight).

### Technical
- `i_ism_display.c`: `I_LEFT` / `I_RIGHT` serif points at x 0 / 384, `I_MIDDLE`'s stem 160 - 224 (was 168 - 216); `S_LINE` (384,48), (54,48), (24,78), (24,92), (360,164), (360,178), (330,208), (0,208), cut at 0 and 384; `make_s` ends columns 0 and 2 with an empty quad on the 4:3 edge so `shapes.c`'s WIDE NATIVE rule fills the margin at the column's full height. Compiled; not run (a small shape change, the maintainer's call).

## 0.175.0
### For players
- **More of the game decompiled (98 functions, 44.69% of the program now):** the pieces that follow a fighter's frame for six characters, four characters' guard moves, a super's start from the ground or the air, a held projectile's release, a dive kick with its throw, falling attacks' follow-ups, a helper fighter's start, the throwing taunt, the mark beside a fighter, the fight task's step, the wireless link's list entries and time-outs, the two play clocks, and many move starts behind their command checks. Nothing plays differently.

### Technical
- `src/core/object/`: `batch_moves292.c` - `batch_moves295.c`, `batch_steps296.c` - `batch_steps300.c` (new). docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each batch. Every function of `batch_steps296.c` - `batch_steps300.c` runs in a scenario; of `batch_moves292.c` - `batch_moves295.c` (moves of other ISM choices and steps no scenario plays) only 0x08984EA8 does, and the rest were checked against the original code only.

## 0.174.1
### Technical
- The perf log and `last_run.txt` count the Vulkan / DirectX 12 / Metal renderer's wait for the monitor as swap, as OpenGL's: SDL3's GPU API waits while acquiring the swapchain's image (and possibly while submitting the frame), inside presenting, where OpenGL waits in the swap. Until now that wait was counted as present and as work, so `busy_ms`, `present_ms` and `slow_frames` looked worse than OpenGL's although the frames reached the screen as smoothly (seen on an M1 Pro with Metal: 701 "slow" frames against OpenGL's 5, the same `shown_p99`). `perf_swap_in_present` (perf.c), timed in `ge_sdlgpu.c`; nothing drawn or played changes.

## 0.174.0
### For players
- **New: Vulkan and DirectX 12 renderers** (the launcher's Renderer, or `--renderer vulkan` / `d3d12`): the same GPU renderer through SDL3's GPU API, drawing what OpenGL draws. OpenGL stays the default. **Metal** (macOS) is built from the same code but hasn't been tried on a Mac yet ("Metal (untested)"). If the API can't be had on the PC, the game uses OpenGL and its log says why.
- FILTER needs OpenGL: with Vulkan, DirectX 12 or Metal the picture is shown plain, SCREEN SETTING greys FILTER and PREVIEW and FILTER reads OPENGL ONLY. The chosen filter is kept for OpenGL.

### Technical
- `ge_state.c` (new): each GE primitive into triangles and an explicit `GeDrawState` (target, scissor, texture and its sampling, texture function, alpha test, blending as API-neutral factors, colour mask); backends no longer read the GE's registers. `GeBackend.draw` takes `(const GeDrawState *, triangles, n)`. `ge_texcache.c` (new): the texture cache (small textures hashed, big pages checked 8 rows at a time against a copy) moved out of `ge_gl.c` unchanged, shared by both backends through `GeTexOps`.
- `ge_sdlgpu.c` (new): the SDL3 GPU backend (`ge_backend_sdlgpu`): render targets per frame buffer at 512·S × 272·S, batches recorded into one render pass per run of draws into a target, pipelines cached by blend state and colour mask, texture uploads in copy passes between them, sharp-bilinear presentation to the swapchain, readback for `--dump`, VSYNC as the present mode. `host_sdl.c`: a window without OpenGL for it (`host_init(…, 2)`, `host_window`), and the OpenGL window again if it can't start (`host_reopen_gl`). `main.c`: `--renderer vulkan|d3d12|metal`. Not there yet: FILTER (librashader needs the API's own device, which SDL_GPU doesn't hand out), the perf log's GPU time (no timer queries), mip-mapped presentation below half size.
- Shaders: `src/platform/gpu_shaders/` (HLSL, and MSL for Metal), compiled once by `tools/gpu_shaders.py` into `src/platform/gpu_shaders.h` (DXIL with the Windows SDK's dxc, SPIR-V with Microsoft's DirectXShaderCompiler v1.9.2609, pinned in `tools/data/pins.json`, maintainers only): builds need no shader compiler.
- Checked: OpenGL draws what 0.173.0 drew (1,400 frames compared byte for byte; only the version text on the boot screen differs) with the same game state; OpenGL, Direct3D 12 and Vulkan against the software renderer on arcade_fight and wide_fight (WIDE NATIVE) at x2: the game identical on all 6,000 frames, pictures within the gl_renderer tolerance (worst 0.40% of 4x4 squares over 32); Direct3D 12 and Vulkan byte-identical to OpenGL (800 frames each). Metal untested.
- Launcher: Vulkan and DirectX 12 (Windows) / Metal (untested, macOS) are real choices now. Docs: ARCHITECTURE.md (platform), BUILDING.md (Renderer, `--renderer`), DISPLAY.md (FILTER needs OpenGL), DEPENDENCIES.md (dxc).

## 0.173.1
### Technical
- macOS / Linux: `build.sh`, `launcher.sh` and the Docker test scripts are marked executable in git, so a fresh clone or download runs them without `chmod +x` ("permission denied" before). `.DS_Store` (macOS Finder) is in `.gitignore`.

## 0.173.0
### For players
- **New: START in SCREEN SETTING > PREVIEW opens the FILTER screen over the fight.** Player 1's START pauses the preview fight with the FILTER screen up at once (no pause menu, no hint). Cross chooses a filter (in use and kept at once), Circle keeps the one you had, and either way the fight goes on, drawn through it; it is still the filter in use back on SCREEN SETTING. Circle while the screen is up only closes it.
- **New: favourites on the FILTER screen.** Triangle stars or unstars the filter under the cursor. A starred filter has the game's own star (GAME OPTION's DIFFICULTY star) after its name in every category, and is listed in FAVOURITES, now the first category: OFF, then every starred filter. The eleven tuned filters, now also in a category of their own (TUNED), start starred on a new `a3mx.cfg`; star or unstar any filter. Kept in `a3mx.cfg` (`favourite=` lines). Left / right on SCREEN SETTING's FILTER row go through FAVOURITES when the filter in use is there.
- **A filter that fails when chosen** (its preset unreadable, its shaders not compiling, or failing while drawing; your own CUSTOM ones are listed untested) is greyed on the FILTER screen with the reason for the rest of the run, instead of looking choosable.

### Technical
- `filterpreview.c`: player 1's START reaches the game in the preview fight, and while it is paused player 1's buttons reach the FILTER screen; Circle doesn't leave the preview while paused, and the PRESS (Circle) TO EXIT prompt is hidden then. `pausefilter.c`: in the preview the pause opens `filterscreen_open_pause` at once, and when that screen closes a START is put into the pausing player's new presses for one call of the menu (0x08834AC8, decompiled, already wrapped), then taken out again. No new hooks; no translated function touched (0x08834A04, 0x08834D00 and 0x08812520 untouched).
- `shader_list.c`: FAVOURITES is category 0, a list of its own (`filter_category_at` / `filter_category_pos` replace the contiguous `filter_category_first`); the eleven are category TUNED. `filter_favourite`, `filter_set_favourite`, `filter_favourites_*`; `settings.c` reads and writes `favourite=` / `favourites=NONE` (a3mx.cfg lines up to 1400 characters now). `exsetting_star` (exsetting.c) puts the DIFFICULTY star (opt_u's first texture, from `assets/`; a drawn star without it) into font 1 as glyphs 0x7F / 0x80 in colour 15 on the project's own font page; the game's own font pages are unchanged. `shader_gl_failed` (shader_gl.c): why a filter couldn't be shown this run.
- Docs: DISPLAY.md (FILTER: favourites, PREVIEW's START, failed filters greyed).

## 0.172.0
### For players
- **New, experimental: imports from Hyper Street Fighter Alpha** (on Street Fighter Alpha Anthology, PS2). Choose your own Anthology disc image on the launcher's Paths tab (Show optional images) and Build / Run imports what the game can use into `assets/us/anthology/`. Nothing happens without the disc. Then OPTION MODE > EX. SETTING has a new page, **EX. ANTHOLOGY**, every setting OFF until you switch it on:
  - **ANTHOLOGY DATA**: FOUND or NOT FOUND, whether the disc has been imported (shown, not set). NOT FOUND greys every row below; what they were set to is kept for when it is found again.
  - **ANTHOLOGY**: the whole extension, on or off at once.
  - **T.HAWK WALKBACK**: T. Hawk walks back with Hyper's own pictures (the PSP plays his walk forward backwards).
  - **ALPHA SELECT**: after the character, pick ALPHA, ALPHA2, ALPHA2G, ALPHA2GC or ALPHA3 (and, for the older ones, GUARD SELECT: MANUAL / AUTO), in Arcade and in Survival / Training's TYPE row. The VS screen labels each side's choice. For now every version plays by Alpha 3's rules: the older versions' rules come once the code they need is decompiled.
  - **S-ISM SELECT**: MODE SELECT also offers the four S-ISMs (A red, B blue, C green, D pink for the SF2 fighters), with Hyper's S-ISM gauge. They also play by Alpha 3's rules for now, and S-ISM D keeps its supers.
  - **S-ISM PRESENTATION**: the S-ISMs' own wipe into the fight (an S in the ISM's colours, S-ISM D's pink logo) and S-ISM D's pink health bar. Off: the wipe of the ISM the S-ISM plays as.
  - Experimental: it is optional content while A3MX is before 1.0, and may change.
- **ISM PRESENTATION (EX. DISPLAY) is only the I-ISM's now:** an entry's yellow I and gold logo in the wipe into the fight, the I-ISM ranking, and (new) an entry's ISM shown as I-ISM in yellow on the Survival / Training select. The S-ISMs' wipes are EX. ANTHOLOGY's S-ISM PRESENTATION.
- **Fix: an entry playing CLASSIC gets X-ISM's red wipe,** as in the original game; it got the I-ISM's gold one.

### Technical
- `src/extensions/anthology.c`, `anthology_select.c` (new): wrappers (SFA_FUNC_WRAPPED) on decompiled functions only: the sprite draw and cache fills (`sprite_cache.c`), the character select's and Survival / Training select's steps (`cursor.c`, `battle_select.c`), the HUD's gauges (`runners.c`, `hud.c`). No hooks on code that isn't decompiled. `ext_features`: FEAT_ANTHOLOGY on the new EX. ANTHOLOGY page; with it off, or without the imported files, none of it runs, and EX. ANTHOLOGY's rows only check the files are there (nothing is loaded or taken from the game's memory).
- The wipe's wrappers (`ism_presentation_logo_start`, `_fading_shape`, `_shape`) and the Survival / Training box's (`ism_presentation_bselect_box`) are on FEAT_ANY, each part checking its own switch (I-ISM: ISM PRESENTATION; S-ISM: S-ISM PRESENTATION with ANTHOLOGY). a3mx.cfg: `anthology`, `hawk_walkback`, `alpha_select`, `sism_select`, `sism_presentation`, all OFF by default. The test features leave the Anthology off (`tests/parity.py`), so assets_in_game and stage_strips play the same on a computer that has imported the disc.
- Tools: `tools/anthology.py`, `anthology_hawk.py`, `anthology_hud.py`, `anthology_d06.py`; `tools/build.py --anthology-iso`; the launcher's Paths tab checks the Anthology image (`disc_check.cpp`). Docs: docs/HYPER_ALPHA.md, docs/ANTHOLOGY_EXTENSION.md; `tests/watch/hawk_walkback.txt`.
- Checked (on 0.169.0, before main's 0.170.0 - 0.171.1 were merged in): parity (memory hashes) passed for the 20 tests run; with ANTHOLOGY off the game's memory and picture were the same as main's in every frame of the scenarios compared, but for EX. SETTING's page count (7 pages, not 6).

## 0.171.1
### For players
- **Fix: EX. FIGHTERS GUARD OFF now draws the ISM-coloured background bar (as CLASSIC fighters have) in place of the guard gauge, 1P and 2P, instead of leaving the space empty.**

### Technical
- `src/core/object/hud.c` (`part_guard`): the HUD's layout (0x0888DB10) places the no-guard picture (1P element +0x674, picture 0x16C; 2P +0xCB4, 0x10E) only for a side that can't guard, so with GUARD OFF it is placed where the layout put the first guard mark, then drawn. The stun bar is unchanged. Comments in `cheats_unlocks.c` and docs/PLAYERS.md updated.
- Checked: GUARD OFF isn't in any parity scenario, so they play as before (the full run was cut short on a busy PC: 47 passed, none differed); 1P OFF, 2P OFF, both and NORMAL looked at in an Arcade fight (Ryu A-ISM v Dan V-ISM).

## 0.171.0
### For players
- **Downloading the FILTER shaders no longer tests them** (several minutes in a small window, and a preset that brought the game down could stop the build). The list of presets FILTER offers is now shipped with the project: `tools/data/shader_catalogue.tsv`, made once on 2026-11-26 for the pinned slang-shaders commit (858 presets), the same list as before. Your own presets (CUSTOM) are listed as they are; one that fails when chosen is shown plain and the log says why.
- Nothing changes on screen or in play from the renderer's side: the GPU renderer is now reached through a backend interface, the first step towards Vulkan, DirectX 12 and Metal (one SDL3 GPU backend).

### Technical
- `tools/data/shader_catalogue.tsv` (new), read by `shader_list.c` when there is no `a3mx_catalogue.tsv` beside the shaders (an older download's is still read first). `tools/shaders.py` only downloads and checks now: its catalogue step and `--catalogue` are gone, and with them the game's `--filter-test` (`shader_gl_test`). The launcher's Download the FILTER shaders and `build.cmd` / `build.sh --shaders` go through `tools/shaders.py`, so none of them runs a test window any more. docs/DISPLAY.md (FILTER) updated.
- `src/platform/ge_backend.h` / `ge_backend.c` (new): `GeBackend`, the renderer backend interface (init; draw `GeVtx` primitives with a scissor; list start / memory written for the texture cache; present, present a software frame, frame end, finish, read back; scale, GPU name, scale reason), `ge_backend` (the one in use) and `ge_backend_init`. `ge_gl.c`'s `ge_gl_*` functions are static now, offered as `ge_backend_gl`; `ge_soft.c`, `hle_ge.c`, `host_sdl.c` and `main.c` call `ge_backend->...`. `ge.h` no longer declares `ge_gl_*`.
- Checked: ctest: 94 of 96 passed with -j8. assets_in_game passed when run again on its own (798 s, against a 900 s limit). stage_strips passes with both 0.169.0 and this build but takes 760-840 s on the Windows test machine against its 600 s limit; it uses the software renderer headless, so this change never runs there. The OpenGL renderer drew byte-identical frames before and after (arcade_fight at scale 1 every 10th frame and at scale 2 every 15th, wide_fight at scale 3 every 15th: 1400 frames), with the same memory and frame-buffer hashes on all 6000 frames of each run. docs/ARCHITECTURE.md (platform), BUILDING.md (launcher's Renderer) and DISPLAY.md (FILTER) describe it.

## 0.170.0
### For players
- **More of the game decompiled (269 functions, 43.89% of the program now):** the fighter's own frame (its round start with each mode's handicaps, the timers that count down every frame, the dizzy wait and the knock-out it can end in), the jump, fall, recovery, move-end and block steps with the taunt check, the counter out of a block for every character, the fight's tune, the score and fight numbers under the bars, the hit counts shown to each side, the cpu's handicap levels and draw of lots, the 2D library's texture copies, and many small move steps; also standing up and recovering from stun, dash and air-dash sparks, back-steps, a rush, charge moves, arm and held pieces, air special and super starts, and the wireless link's receive loops and thread. Nothing plays differently.

### Technical
- `src/core/object/`: `batch_steps282.c`, `batch_roots283.c`, `batch_roots284.c`, `batch_engine285.c`, `batch_engine286.c`, `batch_moves287.c`, `batch_tiny288.c`, `batch_tiny289.c`, `batch_moves290.c`, `batch_moves291.c` (new); more in `batch_guard279.c`, `batch_misc272.c` and `batch_net281.c`. docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- Fixed before release: the two arm piece functions (0x08987AB0, 0x08987E88) read each other's half of the pose table 0x08A93D8C; attract_mode and fighters_06_balrog_vega caught it.
- The ready list (reached functions whose callees are all decompiled) had run dry: this release takes the functions it was waiting on (kept aside until now) and then works down the call trees that stay out of the library.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios on the final code. 156 functions of `batch_moves287.c`, `batch_tiny288.c`, `batch_tiny289.c`, `batch_moves290.c` and `batch_moves291.c` (counters, moves of other ISM choices and other steps no scenario plays) did not run in any scenario and were checked against the original code only; so were 0x08862C48, 0x088629CC, 0x089D913C, 0x0886C8F4, 0x088F5DBC, 0x08905438, 0x08968A1C, 0x08987D2C, 0x0898C268, 0x08943F04, 0x088873DC, 0x0884A264, 0x088598F0, 0x088599EC, 0x08859B44, 0x0887E868, 0x08863D24, 0x08863D4C and 0x0887BE00.

## 0.169.0
### For players
- **More of the game decompiled (31 functions, 41.87% of the program now):** the frame's hit pass (every fighter's and projectile's hits, hits meeting hits, a projectile's flight), guard stun with its push-back and shake, guard reactions and guard crushes, knock-ups and landing from a hit, the round's line-up (one-on-one, two-on-one and three-fighter rounds), the cpu's counter-move choice, more command-input elements and the wireless link's receive. Nothing plays differently.

### Technical
- `src/core/object/`: `batch_hitloop277.c`, `batch_round278.c`, `batch_guard279.c`, `batch_cpu280.c`, `batch_net281.c` (new); more in `batch_input276.c` and `batch_jumps275.c`. docs/PSP_PROGRAM_MAP.md: a row for each batch; README.md / docs/ROADMAP.md progress bars updated.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each batch. 0x08864044, 0x08863F80, 0x0886D150, 0x0886D054 and 0x088DD134 did not run in any scenario and were checked against the original code only.

## 0.168.1
### Technical
- README.md / docs/ROADMAP.md: the progress bars brought up to 0.168.0 (`tools/progress.py --update-docs`); the 0.168.0 entry below.

## 0.168.0
### For players
- **More of the game decompiled (325 functions, 41.46% of the program now):** every super-combo start, command and air throws with their holds and landings, the whole hit test (hit and hurt boxes, a hit landing on the defender, two hits clashing, the attacker / defender pairing), command-input steps, special jumps, special and super cancels, and more of the move starts and menus. Nothing plays differently.

### Technical
- `src/core/object/`: `batch_moves259.c` - `batch_moves265.c`, `batch_menu263.c`, `batch_input266.c`, `batch_input267.c`, `batch_cmd268.c`, `batch_pads269.c`, `batch_target270.c`, `batch_grabs271.c`, `batch_misc272.c`, `batch_hit273.c`, `batch_holds274.c`, `batch_jumps275.c`, `batch_input276.c`, `super_start.h` (new); `batch_supers258.c` now has all 75 super-combo starts. docs/PSP_PROGRAM_MAP.md: a row for each batch.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each batch. About 16 small leaves (among them 0x08826260, 0x0882A410, 0x08873850, 0x088693B0, 0x08870AF8) did not run in any scenario and were checked against the original code only.

## 0.167.0
### For players
- **Most extensions are switched in the game now, so everyone runs the same build:** OPTION MODE > EX. SETTING has two new pages. **EX. GAME** has Boot to the MODE MENU (off by default; from the next start), Mode Menu Shortcut (was the F2 / SELECT + START key), Shared Entry Pool (was I-ISM for both sides; on by default), 1P - 3P PRIORITY and VIRTUAL PSPS. **EX. DISPLAY** has MODE MENU icons, ISM presentation, Scaled endings and Stage Extensions. They take effect at once and are kept in `a3mx.cfg`.
- **GAME OPTION > DEFAULT keeps MODE SELECT ON,** as a new save has it (the game's own default is OFF).
- **New: SCREEN SETTING > FILTER has a screen of its own, with every shader that works:** Cross on FILTER opens a list by category (FAVOURITES: the eleven as before; then CRT, SCANLINES, HANDHELD, NTSC, EDGE SMOOTHING ... from libretro's slang-shaders, 858 presets that the game loads and builds; CUSTOM: your own `*.slangp` in `configs/shaders/`). L / R (or the side arrows' left / right) change the category, Cross chooses and goes back, Circle cancels. **SCREEN SETTING > PREVIEW** starts a real one-round fight between two random computer fighters, HUD shown, drawn through the filter (Circle, or the round's end, comes back). `tools/shaders.py` tests every preset through the game after downloading (`--catalogue` to do it again) and no longer unpacks folders that are never offered (Mega Bezel, HDR, ...). ReShade isn't part of it: run it over the window yourself (docs/DISPLAY.md).
- **New: FILTER in the pause menu,** so the filter can be changed mid-fight: Cross opens the same FILTER screen over the paused fight (whoever paused), Cross chooses, Circle cancels.
- **FILTER: a preset's own pictures (console borders, a VHS's lettering) are the right way up,** and a preset no longer leaves the game's menus broken after it (the graphics state it changes is put back after every frame).
- **librashader (FILTER's library) is built with OpenGL only** (no DirectX 9 / D3DX9_43 or Visual C++ runtime needed) and, once published by the pipeline, downloaded instead of built: no Rust needed. The launcher finds it in more places (`.tools/`, beside the game or the launcher), links to rustup.rs, and installs Rust into the tools folder if it has to build it. A release fails without it.
- **SCREEN SETTING's greyed rows** (HUD MESSAGES outside WIDE NATIVE, VSYNC when it can't sync) use EX. SETTING's greyed colours.
- **New: EX. FIGHTERS > GUARD OFF:** each fighter's GUARD row has OFF after NONE: no guard gauge, as before Alpha 3. That fighter's guard is never damaged, so it never crushes, and its guard gauge and GUARD label aren't drawn (both sides' when both are OFF). Not in network battles, like the other cheats.
- **New: EX. DISPLAY > HEALTH GRADIENT:** OFF draws the health bars in one solid yellow (the PSP's own, from the middle end of its gradient), as the arcade game and the earlier games do; ON (the default) keeps the PSP's green-to-yellow shading. Kept in `a3mx.cfg` (`[ex setting] health_gradient`).
- **Each EX. SETTING page has its own banner** in place of "EX. SETTING": EX. GAME, EX. DISPLAY, EX. UNLOCKS, EX. FIGHTERS, EX. EXP.
- **New: SCREEN SETTING > HUD MESSAGES (WIDE NATIVE):** EDGES moves the fight's messages (combo counts such as "14 HIT MARVELOUS!!!" with their rating, LEVEL n SUPER COMBO FINISH, FIRST ATTACK, COUNTER HIT, REVERSAL ...) on both sides, after the KO too, and Survival's timer out to the 16:9 screen's edges, each toward its own side and as far in from it as it is from the 4:3 picture's. EDGES by default; greyed out unless SCREEN SIZE is WIDE NATIVE. Health bars, gauges and portraits stay where they are.
- **The launcher's Extensions tab is down to four switches:** PSP original (no extension at all), Enhanced saves (was Silent saves), Extra menus and Local multiplayer. Widescreen and Shaders are no longer switches: SCREEN SETTING's SCREEN SIZE (WIDE NATIVE) and FILTER choose them, as before. Cheats and Unlocks are part of Extra menus. A choice of Boot to the MODE MENU made in the launcher before isn't carried over: set it in EX. GAME.

### Technical
- FILTER: `shader_list.c` (the favourites, the catalogue `a3mx_catalogue.tsv`, the player's folder), `FilterEntry` / `filter_get` / `filter_find` (shader.h); `a3mx --filter-test LIST OUT` and `--dump-filtered`; `filterscreen.c`, `filterpreview.c` (Free Battle's ARCADE-MODE with its kind menu and select answered in code, player 1's fighter given to the computer; pads filtered by `filterpreview_pad`), `exsetting_other_arrows` (EX. SETTING's side arrows and SCORE RANKING's up / down arrows for other OPTION MODE screens), `pausefilter.c` (hooks 0x08834AC8; wraps 0x08834FF0 and 0x088889A0). `quitkey_task_wait` now runs with any extension (it asks quit_key and the preview).
- `ext_features.h`: each feature has `where` (`WHERE_LAUNCHER`, `WHERE_EX_GAME`, `WHERE_EX_DISPLAY`, `WHERE_BUILT_IN`, replacing `section` / `FEATURE_SECTIONS`) and an `a3mx.cfg` key; `rt_feature_setting`, `features_from_settings`, `features_setting_changed`, `features_spec`. The enum is in the new order; names are unchanged. `boot_to_menu` and `quit_key` need `menus`, as does `cheats_unlocks`.
- `--features`: new keyword `settings` (the EX. SETTING features as `a3mx.cfg` has them; a feature named in the list wins for this run). No `--features` is `default,settings`; the launcher passes `saves,menus,local_multiplayer,settings` (or `none`). A list without `settings`, as the tests pass, is exact as before. `--record` stores `features_spec()`, so a replay reads its own copy of `a3mx.cfg` the same way; `--custom-assets` wins over the setting.
- `a3mx.cfg` `[ex setting]`: `boot_to_mode_menu`, `mode_menu_shortcut`, `shared_entry_pool`, `mode_menu_icons`, `ism_presentation`, `scaled_endings`, `stage_extensions`.
- `exsetting_game_option_default` wraps 0x088B67B8 (GAME OPTION > DEFAULT): MODE SELECT (system data + 516) back to 1 after it. The launcher's Extensions tab points to OPTION MODE's menus instead of listing them.
- `exsetting.c`: pages `PG_GAME`, `PG_DISPLAY` first, the cheats' four after them with `cheats_unlocks`; titles per page; the text pool holds 256 strings. Launcher settings: `psp_original`, and `feature.*` only for the launcher's three.
- `a3mx.cfg` `[screen setting]`: `hud_messages` (`4:3` / `EDGES`, `rt_hud_edges`). `screensetting.c`: row `R_HUD` after FILTER (eight rows with FILTER, seven without; DEFAULT and EXIT one lower). `widescreen.c`: `widescreen_edge_shift` moves the 8-pool's kinds 2 / 3 (types 0 / 1: left / right) by the margin in the fight with it on; `widescreen_hud_text`, called around the two text passes (`selectscreen.c`'s hooks of 0x08812520 / 0x0880B098), moves Survival's timer text and puts the queue's x back after.
- `tools/librashader.py`: OpenGL-only build (`--no-default-features --features runtime-opengl`, static C runtime on Windows), `--out`, the published `prebuilt` file (pins.json) downloaded first; `--install-rust` into `.tools/rust`. `package_launcher.py --require-librashader` (tags). GitLab: manual `librashader:publish-*` jobs.
- `pausefilter.c` wraps 0x08834AC8, 0x08834FF0, 0x088889A0 and 0x088888E8 (the panel); `filterscreen_open_pause`. `shader_gl.c`: the picture goes in top row first; `put_back_state` after each filtered frame.
- Checked: built and run on Windows; parity pause_config, pause_config_original, pause_config_players, screen_setting, option_tour, option_tour_original, mode_tour, no_extensions, select_start_menu, quit_to_menu and difftest passed; FILTER, PREVIEW and the pause FILTER screen tried in the game (C:\_Notes screenshots).

## 0.166.1
### For players
- **WIDE NATIVE: the character select screen's "1P RYU" and "2P KEN" name rows reach both sides of the screen.** They used to stop before the right edge, so names popped in and out there.

### Technical
- `src/extensions/widescreen.c`: the name rows (kind 16 type 6, drawer 2; player 1's at y 220, player 2's at y 36) scroll and jump back by 64 units. They are no longer moved out as the other type 6 pieces (that pushed both rows left), and are drawn again 64 units each way (`widescreen_edge_copy`).
- Checked: parity arcade_fight, arcade_join_select, no_extensions passed; the WIDE NATIVE check wide_fight passed; the select screen with both players joined looked at by eye.

## 0.166.0
### For players
- **More of the game decompiled (82 functions, 38.60% of the program now):** special-move follow-ups and their effects, a mashed special and a mashed hold throw, the fighter's fall and knockdown recovery, the first super-combo starts, and three menu cursors (a three-item menu, a six-item menu and a grid). Nothing plays differently.

### Technical
- `src/core/object/`: `batch_moves244.c` - `batch_moves257.c`, `batch_menu251.c`, `batch_menu252.c`, `batch_menu256.c`, `batch_supers258.c` (new). docs/PSP_PROGRAM_MAP.md: a row for each batch.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each batch. 0x0886D5D0 did not run in any scenario, the knockdown recovery ran twice and each super start once or twice.

## 0.165.0
### For players
- **More of the game decompiled (1,595 functions, 37.88% of the program now):** the fighters' moves step by step (special-move starts and their follow-ups, the super gauge's gains, throws, dashes, jumps and landings, projectiles and effects), the round flow, the HUD, crouching, damage into vitality, the fighter animation step, the sound cue queue, the wireless (ad-hoc) VS link and the stage's start and load. Nothing plays differently.

### Technical
- `src/core/object/`: `batch_moves140.c` - `batch_moves243.c`, `batch_tiny33.c` - `batch_tiny109.c`, `batch_net113.c` - `batch_net126.c`, `batch_sound127.c` - `batch_sound134.c`, `batch_round*.c`, `batch_anim*.c`, `batch_crouch*.c`, `batch_hud*.c`, `batch_parts*.c`, `batch_starts*.c`, `batch_dmg129.c`, `batch_menu*.c`, `batch_rect*.c`, `batch_text*.c` (new); `src/core/stage/stage_load111.c`, `stage_start110.c` (new). docs/PSP_PROGRAM_MAP.md: a row for each batch.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each batch.

## 0.164.0
### For players
- **Edited fighter sprites are in the game:** repaint a picture in your assets folder (`characters/<nn>_<name>/fighter/sprites/pictures/`, from the art pack) or change a colour in its `metadata.json`, and the game uses it the next time it loads that fighter. Nothing to run. A picture that can't be used (another size, two palettes in one 32 x 32 cell) is left as it was, and the log says why.
- **More of the game decompiled (1,151 functions):** the character select, VS and menu screens (portraits, name plates, the arcade route's opponents, the CPU's picks), the pads' auto-repeat, the super gauge, how each character's moves step from one stage to the next, and many small pieces of the fighters' moves, effects and objects. Nothing plays differently.

### Technical
- `src/platform/asset_pac.c`: a fighter archive's picture list, tile set and palettes built from edited sprite PNGs and colours as the archive opens (docs/SPRITE_FORMAT.md, "Edited sprites"); `asset_sprite_picture`. Unedited files still give the disc's archive byte for byte. `tools/sprites.py`: `metadata.json` records `pictures_written`. `tests/asset_pac_test.c`: sprite PNGs read back for all 43 fighter archives; `sprite_edits`.
- `tests/scenarios/fighters_01_ryu_ehonda.txt` ... `fighters_19_ingrid_ryu.txt` (new, written by `tools/make_fighter_scenarios.py`): every character's special moves and super combos, two characters a Free Battle with PLAYER CONFIG's one-button moves, so the parity suite reaches each character's own code.
- `src/core/object/steps_fighters.c` (new): 286 step dispatchers; `batch_tiny1.c` - `batch_tiny32.c` (new): 725 small functions; `batch_select1.c` - `batch_select32.c` (new): 140 functions of the select, VS and menu screens.
- Checked: parity (memory hashes, lazy renderer) passed for all 89 scenarios after each batch, and each of the 1,151 new functions ran in at least one; asset_pac, assets_in_game, stage_strips.
## 0.163.1
### For players
- **Boot to the MODE MENU is off by default again:** the game opens on the title, as on the PSP. A launcher that already saved its settings keeps your choice; press Defaults on the Extensions tab to take the new one.
- **The fighters' sprites as pictures:** the art pack (launcher: Build art pack) now also writes every fighter's sprites as PNG, with their colours and animation frames, into your assets folder (`characters/<nn>_<name>/fighter/sprites/`). The game doesn't load edited sprites yet.
- **The art pack works without Pillow,** as on a PC whose only Python is the one the build downloads.

### Technical
- `docs/SPRITE_FORMAT.md` (new): pictures, LZ-packed tiles, palettes and animation frames of the fighter archives; `tools/sprites.py` (new): `verify` against a RAM snapshot's picture cache, `picture`, `extract`; run by `tools/art_pack.py` (`--no-sprites`, `--sprites-only`) and `tools/extract_assets.py --sprites`.
- `boot_to_menu` off by default (`ext_features.h`).
- `tests/stage_strips_test.py` and the art pack no longer need Pillow (`measure_stages.RgbPng`).
- Checked: `sprites.py verify` (52 cached pictures identical), assets_in_game, stage_strips (with Pillow hidden too), parity boot_to_menu and arcade_fight.

## 0.163.0
### For players
- **More of the game decompiled:** how sprites, text and shapes are handed to the 2D library to be drawn. Nothing plays differently.

### Technical
- `src/core/syslib/draw2d_draws.c` (new): 0x089E1950, 0x089E10D8, 0x089E1618; `src/core/syslib/draw2d.c`: 0x089E155C, 0x089E1234, 0x089E1464.
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, attract_mode, arcade_ending, super_finish, mode_tour, free_battle_team, boot_to_select, save_load, network_match, free_battle_dramatic, arcade_rival_dialogue, no_extensions, stage_objects_22_honda, stage_objects_31_guile, stage_objects_29_bison1, wide_fight, arcade_match and option_tour; two paths no scenario takes forced with pokes, identical to the original.

## 0.162.0
### For players
- **More of the game decompiled:** the rest of the sprite drawers (rows, pieces with their own palettes, scaled and turned pieces) and a fighter's extra picture. Nothing plays differently.

### Technical
- `src/core/object/sprite_drawers_more.c` (new): sprite drawers 4, 5, 7, 8 / 9, 10, 12 (0x0880C7D8, 0x0880C930, 0x0880CC08, 0x0880CCEC, 0x0880CE74, 0x0880D0F4) and 0x0880D68C.
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, arcade_ending, super_finish, attract_mode, mode_tour, free_battle_team, boot_to_select, save_load, network_match, free_battle_dramatic, arcade_rival_dialogue, no_extensions, stage_objects_22_honda, stage_objects_31_guile, stage_objects_29_bison1, wide_fight and arcade_match; drawers 4, 8 / 9 and 10, which no scenario uses, forced with pokes, identical to the original.

## 0.161.0
### For players
- **More of the game decompiled:** how sprites are unpacked into the picture cache and drawn from it. Nothing plays differently.

### Technical
- `src/core/object/sprite_cache.c` (new): 0x0880E150, 0x0880E9E0, 0x0880EE34, 0x0880EFB8, 0x088D2B64 (the tiles' LZ unpacker).
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, attract_mode, arcade_ending, super_finish, mode_tour, free_battle_team, boot_to_select, save_load, network_match, free_battle_dramatic, arcade_rival_dialogue, no_extensions, stage_objects_22_honda, stage_objects_31_guile, wide_fight and arcade_match; a full cache and the palette kinds no scenario uses forced with pokes, identical to the original.

## 0.160.1
### For players
- **Tests fixed:** two asset tests that had stopped reaching their fight. Nothing plays differently.

### Technical
- `assets_in_game` and `stage_strips` run with the parity tests' features (`TEST_FEATURES`): since 0.127.0 the game boots straight to the MODE MENU, so their inputs, which start from the title, ended in the attract mode's demo fights and the tests failed.

## 0.160.0
### For players
- **More of the game decompiled:** the fight HUD's health bars. Nothing plays differently.

### Technical
- `src/core/object/batch_steps31.c` (new): 0x0888F0EC.
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, arcade_match, network_match, free_battle_team, pause_config, free_battle_dramatic, free_battle_rdramatic, super_finish, arcade_rival_dialogue, stage_objects_01_ryu_1, quit_to_menu and wide_fight; three paths forced with pokes, identical to the original.

## 0.159.0
### For players
- **More of the game decompiled:** the setup of the menus' row objects. Nothing plays differently.

### Technical
- `src/core/object/batch_steps30.c` (new): 0x088CFCCC.
- Checked: parity (memory hashes, lazy renderer) passed for mode_tour, mode_menu, option_tour, boot_to_menu, save_load, select_choices, free_battle and arcade_fight; the kinds no scenario sets forced with pokes in mode_tour, identical to the original.

## 0.158.0
### For players
- **More of the game decompiled:** the fight HUD's pop-up cells. Nothing plays differently.

### Technical
- `src/core/object/batch_steps29.c` (new): 0x0888F9D4.
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, arcade_match, super_finish, network_match, free_battle, attract_mode, free_battle_team, arcade_rival_dialogue, boot_to_select, arcade_ending, no_extensions, free_battle_dramatic and wide_fight; one path forced with pokes in arcade_match, identical to the original.

## 0.157.0
### For players
- **More of the game decompiled:** the fight HUD's stun gauges. Nothing plays differently.

### Technical
- `src/core/object/batch_steps28.c` (new): 0x0888FF38.
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, super_finish, wide_fight, free_battle, arcade_match, network_match, attract_mode, free_battle_team, arcade_rival_dialogue, boot_to_select, arcade_ending, no_extensions and free_battle_dramatic; the full-gauge path forced with a poke in arcade_fight, identical to the original.

## 0.156.0
### For players
- **More of the game decompiled:** the fighters matched to a list of characters at a fight's start. Nothing plays differently.

### Technical
- `src/core/object/batch_steps27.c` (new): 0x088158A4.
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, arcade_match, free_battle_dramatic, free_battle_rdramatic, free_battle_team, network_match, attract_mode, boot_to_select, arcade_ending, super_finish, no_extensions and arcade_other_fighter.

## 0.155.0
### For players
- **More of the game decompiled:** the network menu's items (which show on the chosen row and run their option) are now readable code. Nothing plays differently.

### Technical
- `src/core/object/batch_steps26.c` (new): 0x088ED1C8.
- Checked: reached in network_match; parity (memory hashes, lazy renderer) passed for network_match, arcade_fight, attract_mode, boot_to_select, mode_tour, no_extensions, arcade_match, option_tour, arcade_ending and free_battle_team.

## 0.154.0
### For players
- **More of the game decompiled:** the pairs of fighters pushed apart by the fight's layout, and the first ranking row's start. Nothing plays differently.

### Technical
- `src/core/object/batch_steps25.c` (new): 0x088BD158 and 0x08873D5C.
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, attract_mode, free_battle_dramatic, free_battle_rdramatic, wide_walls, free_battle_team, arcade_match, network_match, super_finish, arcade_other_fighter, boot_to_select, arcade_ending, mode_tour, no_extensions and option_tour.

## 0.153.0
### For players
- **More of the game decompiled:** fighters pushing each other apart (at walls, in the air or half each) and a ranking row's start are now readable code. Nothing plays differently.

### Technical
- `src/core/object/batch_steps24.c` (new): 0x088BCDD8 and 0x08875FB8.
- Checked: parity (memory hashes, lazy renderer) passed for arcade_fight, attract_mode, wide_walls, wide_left_wall, wide_fight, free_battle_dramatic, free_battle_rdramatic, free_battle_team, arcade_match, network_match, super_finish, arcade_other_fighter, arcade_ending_full, arcade_rival_dialogue, free_battle, stage_objects_01_ryu_1, stage_objects_15_sakura, boot_to_select, arcade_ending, mode_tour, no_extensions and option_tour.

## 0.152.0
### For players
- **More of the game decompiled:** the score ranking's rows (place, name, score) are now built by readable code. Nothing plays differently.

### Technical
- `src/core/object/batch_steps23.c` (new): the first ready function of 201 - 400 instructions (0x088BD4A0).
- Checked: reached in attract_mode; parity (memory hashes, lazy renderer) passed for attract_mode, arcade_fight, network_match, arcade_match, boot_to_select, arcade_ending, mode_tour, free_battle_team, no_extensions, arcade_other_fighter, option_tour, super_finish, free_battle_dramatic and arcade_rival_dialogue.

## 0.151.0
### For players
- **More of the game decompiled:** 3 more functions: the ranking records written after the name entry, the fight's name plates and a name plate's start. Nothing plays differently.

### Technical
- `src/core/object/batch_steps22.c` (new): the last 3 ready functions of 101 - 200 instructions.
- Checked: all 3 reached in the parity runs; parity (memory hashes, lazy renderer) passed for arcade_match, network_match, arcade_fight, arcade_ending_full, free_battle_dramatic, free_battle_rdramatic, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, no_extensions, option_tour, arcade_rival_dialogue, super_finish, pause_config_original, arcade_join_select and free_battle.

## 0.150.0
### For players
- **More of the game decompiled:** 2 more functions: a round's results being scored (vital bonus, time, level and best combo) and a fighter's matchup flag. Nothing plays differently.

### Technical
- `src/core/object/batch_steps21.c` (new): 2 ready functions of 101 - 200 instructions.
- Checked: both reached in the parity runs; parity (memory hashes, lazy renderer) passed for arcade_fight, arcade_match, network_match, arcade_ending_full, free_battle_dramatic, free_battle_rdramatic, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, no_extensions, option_tour, arcade_rival_dialogue, super_finish, pause_config_original, arcade_join_select and free_battle.

## 0.149.0
### For players
- **More of the game decompiled:** 3 more functions: a network menu row's step, a critter wandering a stage and the select grid's cells. Nothing plays differently.

### Technical
- `src/core/object/batch_steps20.c` (new): 3 ready functions of 101 - 200 instructions.
- Checked: all 3 reached in the parity runs; parity (memory hashes, lazy renderer) passed for network_match, stage_objects_15_sakura, boot_to_select, stage_objects_34_hawk, stage_objects_31_guile, arcade_join_select, arcade_fight, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, no_extensions, option_tour, arcade_rival_dialogue, arcade_match, super_finish, free_battle_dramatic and pause_config_original.

## 0.148.0
### For players
- **More of the game decompiled:** 3 more functions: a text scroller's start, the fade for flagged fighters on unpausing and the network menu's status line. Nothing plays differently.

### Technical
- `src/core/object/batch_steps19.c` (new): 1 ready function of 9 - 100 instructions and 2 of 101 - 200.
- Checked: all 3 reached in the parity runs; parity (memory hashes, lazy renderer) passed for network_match, super_finish, arcade_fight, arcade_ending_full, free_battle_dramatic, arcade_match, pause_config, pause_config_original, pause_config_players, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, no_extensions, option_tour and arcade_rival_dialogue.

## 0.147.0
### For players
- **More of the game decompiled:** 4 more functions: a row object's step, the network matching for a thread, the pause menu's texts and a text scroller. Nothing plays differently.

### Technical
- `src/core/object/batch_steps18.c` (new): 2 ready functions of 9 - 100 instructions and 2 of 101 - 200.
- Checked: all 4 reached in the parity runs; parity (memory hashes, lazy renderer) passed for network_match, arcade_match, pause_config_original, arcade_ending_full, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, no_extensions, option_tour, super_finish, arcade_rival_dialogue, pause_config, pause_config_players and free_battle_dramatic.

## 0.146.0
### For players
- **More of the game decompiled:** 4 more functions: the camera's edges for three fighters, the hit checks between objects, the network matching's start and a banner's fade. Nothing plays differently.

### Technical
- `src/core/object/batch_steps17.c` (new): 1 ready function of 9 - 100 instructions and 3 of 101 - 200. `src/core/psp_os.h`: wrappers for sceNetAdhocMatchingInit, sceNetAdhocMatchingCreate and sceNetAdhocMatchingStart.
- Checked: all 4 reached in the parity runs; parity (memory hashes, lazy renderer) passed for arcade_fight, network_match, free_battle_rdramatic, arcade_ending_full, free_battle_dramatic, arcade_match, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, no_extensions, option_tour, super_finish, arcade_rival_dialogue, pause_config_original, arcade_join_select and stage_objects_31_guile.

## 0.145.0
### For players
- **More of the game decompiled:** 5 more functions, among them each fighter's pause check, the camera's edges for three fighters and the flocks flying over a stage. Nothing plays differently.

### Technical
- `src/core/object/batch_steps16.c` (new): the last 5 ready functions of 61 - 100 instructions.
- Checked: all 5 reached in the parity runs; parity (memory hashes, lazy renderer) passed for arcade_fight, network_match, stage_objects_31_guile, free_battle_dramatic, free_battle_rdramatic, arcade_match, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, no_extensions, option_tour, super_finish, arcade_rival_dialogue, pause_config_original, arcade_join_select, stage_objects_15_sakura and arcade_ending_full.

## 0.144.0
### For players
- **More of the game decompiled:** 8 more functions, among them pictures by slot, CPU levels for a fight, a CPU's character swap, fighters' colours kept apart and the network scan. Nothing plays differently.

### Technical
- `src/core/object/batch_steps15.c` (new): 4 ready functions of 9 - 60 instructions and 4 of 61 - 100. `src/core/psp_os.h`: a wrapper for sceNetAdhocctlGetScanInfo.
- Checked: the coverage pass maps all 8 to scenarios; parity (memory hashes, lazy renderer) passed for arcade_rival_dialogue, network_match, arcade_match, free_battle_dramatic, free_battle_rdramatic, pause_config, pause_config_original, pause_config_players, arcade_ending, arcade_fight, arcade_join_select, arcade_other_fighter, boot_to_select, attract_mode, mode_tour, free_battle_team, no_extensions, option_tour, super_finish and arcade_ending_full.

## 0.143.0
### For players
- **More of the game decompiled:** 7 more functions, among them the heap's allocation, a screen's banner, CPU levels for a versus fight, a round's end and the network thread's entry. Nothing plays differently.

### Technical
- `src/core/object/batch_steps14.c` (new): 1 ready function of 9 - 60 instructions and 6 of 61 - 100. `src/core/psp_os.h`: a wrapper for sceKernelExitThread.
- Checked: the coverage pass maps all 7 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, free_battle_dramatic, pause_config_players, arcade_ending_full, free_battle_rdramatic, arcade_join_select, arcade_rival_dialogue, arcade_match, super_finish, arcade_ending, arcade_fight, boot_to_select, attract_mode, mode_tour, free_battle_team, no_extensions, arcade_other_fighter, option_tour and pause_config.

## 0.142.0
### For players
- **More of the game decompiled:** 11 more functions, among them the gauge's digits, followers stepping their owner's records, round markers, and the network threads' start and end. Nothing plays differently.

### Technical
- `src/core/object/batch_steps13.c` (new): 3 ready functions of 9 - 60 instructions and 8 of 61 - 100. `src/core/psp_os.h`: wrappers for sceNetAdhocctlDelHandler, sceNetAdhocctlTerm, sceNetAdhocTerm and sceNetTerm.
- Checked: the coverage pass maps all 11 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, arcade_match, arcade_rival_dialogue, arcade_ending_full, super_finish, stage_objects_34_hawk, pause_config, pause_config_original, pause_config_players, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, no_extensions, arcade_other_fighter, free_battle_dramatic, free_battle_rows and option_tour.

## 0.141.0
### For players
- **More of the game decompiled:** 13 more functions, among them a fighter's reset when free or past its gauge, a CPU script's specials by ISM, two hit boxes overlapping, the gauge's digits, the fight frame's objects and the network thread's loop. Nothing plays differently.

### Technical
- `src/core/object/batch_steps12.c` (new): the 5 ready functions of 9 - 60 instructions and the first 8 of 61 - 100. `src/core/psp_os.h`: a wrapper for sceNetAdhocctlGetState.
- Checked: the coverage pass maps all 13 to scenarios; parity (memory hashes, lazy renderer) passed for arcade_rival_dialogue, arcade_match, free_battle_dramatic, network_match, stage_objects_15_sakura, quit_to_menu, arcade_ending_full, super_finish, stage_objects_31_guile, select_start_menu, pause_config, pause_config_original, pause_config_players, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter and no_extensions.

## 0.140.0
### For players
- **More of the game decompiled:** 21 more small functions, among them objects following a fighter, fighters' tables, CPU levels by the fight's layout, a fighter turning toward the nearest, the frame's run by screen, and the network session's members, thread and message box. Nothing plays differently.

### Technical
- `src/core/object/batch_steps11.c` (new): the last 3 ready functions of 9 - 40 instructions and the other 18 of 41 - 60.
- Checked: the coverage pass maps all 21 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, free_battle_rows, free_battle_dramatic, arcade_join_select, arcade_match, stage_objects_15_sakura, pause_config_original, super_finish, free_battle_rdramatic, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, option_tour, no_extensions, arcade_rival_dialogue, free_battle and select_start_menu.

## 0.139.0
### For players
- **More of the game decompiled:** 30 more small functions, among them objects queued by layer and following a fighter's picture, slides and timers, effects at a fighter's side, the check that lets a fighter start a move, and the network session's lists. Nothing plays differently.

### Technical
- `src/core/object/batch_steps10.c` (new): the last 4 ready functions of 9 - 40 instructions and 26 of 41 - 60.
- Checked: the coverage pass maps all 30 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, super_finish, arcade_match, free_battle_dramatic, arcade_rival_dialogue, free_battle_rows, stage_objects_31_guile, stage_objects_19_gen, arcade_join_select, select_start_menu, arcade_fight, boot_to_select, attract_mode, arcade_ending, pause_config_players, mode_tour, free_battle_team, arcade_other_fighter, option_tour, no_extensions and stage_objects_01_ryu_1.

## 0.138.0
### For players
- **Art pack: every stage layer whole.** The art pack (launcher: Build art pack, or `python tools/build.py --art-pack`) now has a `layers/` folder per stage: each of the stage's layers drawn out in full from your disc, one PNG per layer numbered as the game numbers them (`layer0` the back, `layer1` the fighters', `layer2`, `layer3` the floor band, Charlie's `layer4`), one PNG a frame for animated layers. Most are 1024 x 512, more than the camera ever shows, so whoever paints the Stage Extensions has the whole layer to trace from, not just screenshots at the walls.

### Technical
- `tools/stage_layers.py` (new): renders each stage's tile maps (stNN.pac entry 0) with its page 0xC textures, choosing the drawer per layer as core/stage/background.c and camera_frame.c do (16- or 32-pixel tiles, Balrog's and Guile's own maps, Guile's strips, Bison's pictures and animated layer 2), plus the floor band flat (floor.c: slot 0, height from the lean table 0x08A09268) and Charlie's floor picture; writes `layers.json` per stage. Standard library only; all 38 stages in about 11 s.
- `tools/art_pack.py`: writes `layers/` beside `reference/` and `paint/`. Docs: STAGE_EXTENSIONS.md, ROADMAP (art pack item done).
- Left out: Bison's sky ripple and the floor's perspective lean (drawn flat); stage objects (sprites) are not layers.

## 0.137.0
### For players
- **More of the game decompiled:** 18 more small functions, among them fade levels, the fighters' trails, objects scrolling with the camera, ending scenes moving the camera layers, and the network menu's head row and message panel. Nothing plays differently.

### Technical
- `src/core/object/batch_steps9.c` (new): the 12 functions of 9 - 40 instructions made ready by the earlier batches and the first 6 of 41 - 60.
- Checked: the coverage pass maps all 18 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, arcade_ending_full, stage_objects_19_gen, free_battle_dramatic, free_battle_rdramatic, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, option_tour, no_extensions, free_battle, arcade_rival_dialogue, arcade_match, super_finish, pause_config_original and free_battle_rows.

## 0.136.0
### For players
- **More of the game decompiled:** 23 more small functions, among them objects placed by the camera and sliding to a stop, the pause menu's values, the fade levels for a fight's layout, fighters' button strength, targets and trails, and the network menu's option texts. Nothing plays differently.

### Technical
- `src/core/object/batch_steps8.c` (new): the last 23 ready functions of 25 - 40 instructions. `src/core/psp_os.h`: a wrapper for sceKernelGetThreadId.
- Checked: the coverage pass maps all 23 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, pause_config_original, free_battle_dramatic, super_finish, arcade_match, free_battle_rows, arcade_ending_full, free_battle_rdramatic, stage_objects_19_gen, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, option_tour, no_extensions, free_battle and arcade_rival_dialogue.

## 0.135.0
### For players
- **More of the game decompiled:** 26 more small functions, among them objects stepping in time with an ending's scenes, set from their owner and shown by a level, box settings, fighters' script branches and a CPU's special opponents, and the network link's events, thread end and pairing. Nothing plays differently.

### Technical
- `src/core/object/batch_steps7.c` (new): 26 of the ready functions of 25 - 40 instructions. `src/core/psp_os.h`: wrappers for sceNetFreeThreadinfo, sceKernelWaitThreadEnd, sceKernelTerminateThread, sceKernelDeleteThread and sceNetAdhocMatchingSelectTarget.
- Checked: the coverage pass maps all 26 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, pause_config_players, arcade_match, arcade_ending_full, free_battle_rows, pause_config_original, arcade_rival_dialogue, stage_objects_34_hawk, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, option_tour, no_extensions, free_battle, super_finish and stage_objects_15_sakura.

## 0.134.0
### For players
- **More of the game decompiled:** 25 more small functions, among them objects stepping while the screen allows it and appearing at the intro's stages, the text records, a fighter's choice of target and the side ahead on rounds, and the network link's close and the network's error results. Nothing plays differently.

### Technical
- `src/core/object/batch_steps6.c` (new): 25 of the ready functions of 25 - 40 instructions. `src/core/psp_os.h`: wrappers for sceNetAdhocctlDisconnect and sceNetAdhocctlGetParameter.
- Checked: the coverage pass maps all 25 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, arcade_match, arcade_ending_full, stage_objects_15_sakura, pause_config_original, free_battle_dramatic, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, option_tour, no_extensions, free_battle, arcade_rival_dialogue, super_finish, stage_objects_19_gen and free_battle_rdramatic.

## 0.133.4
### For players
- **WIDE NATIVE, E. Honda's ending:** the floor past the dojo's right side is now E. Honda's own stage floor, so the ring's boards curve on as they do in a fight, instead of the dojo's last column of floor stretched out.

### Technical
- `extensions/scaled_endings_stages.c` `floor_texel`: from `floor_row` down, the strips take the stage's floor band as `core/stage/floor.c`'s stage_floor (0x0881C5A8) lays it out with no shake: page 0xC slot 0 of the stage's archive (the game's floor texture 0xA0) in four strips 256 pixels wide from the layer's x 128, strip i from texture row 64 i + 16 at y 208 to 64 i + 64 at y 256. Measured in a fight on E. Honda's stage (stage_objects_22_honda): band height 208 (0x092E5F78 + 130), layer 1's scroll. The 0.133.3 edge-column fill is gone. `tools/ending_stages.py`: SCENE_VIEW's third value now means this.
- Found: the dojo's ring floor isn't a repaint: it is E. Honda's stage floor (slot 0 holds the ring).
- Checked: Final Battle endings against 0.133.2 for E. Honda and the other stage-band endings (Ryu, Ken, Sagat, Sakura, Guy, Maki, Dan): only E. Honda's changes; the ring continues across the join by eye.

## 0.133.3
### For players
- **WIDE NATIVE, E. Honda's ending:** the dojo is no longer scaled. It is E. Honda's stage repainted, so past its right side his stage carries on (the shop and the sign beyond the post box, the floor's boards continuing), and the camera starts a little further right, so its pan ends on the dojo's own art with no black edge. His last picture over the dojo shows it the same way.

### Technical
- `tools/ending_stages.py`: `FORCED` bands given by hand where the 16-pixel block match can't tell (end18's dojo, layer 1 rows 0 - 15: st18's layers 0 / 2 (32) / 2 (16) / 1 at the same columns, its front layer flattened onto the back one, so only a third of its blocks match one layer); `SCENE_VIEW` per ending (wide, shift, floor_row) written into the table; up to 12 palettes a band (st18 has 9).
- `extensions/scaled_endings_stages.c`: `scaled_endings_stage_view` (a `wide` band in this layer 1 map, and its shift); strips placed with the shift; from `floor_row` down, the strips carry on the scene's own edge column (read from endNN_u.pac). `core/task/ending.c`: such a scene is drawn as it is (`scene_scaled` 0) with `tiles_ending_shift`; `core/stage/tiles.c` moves the layers' quads left by it, only in an ending's frame (`background.c` / `tiles.c` call `tiles_ending_quad` when it is set).
- Found: the dojo's map in memory is end18's (columns 18 - 51), not the first archive's layout guessed from the character list; the stage's floor (`core/stage/floor.c`) starts at row 16, below the scene.
- Checked: every character's Final Battle ending against 0.133.2 every 50 frames: only E. Honda's (9100 - 9950, 10250 - 10400) changes; no bare column through the dojo's pan. Parity: arcade_ending.

## 0.133.2
### For players
- **WIDE NATIVE endings, from the review of all of them:**
  - **Juni (Chun-Li's ending):** her picture over the last fight's stage now fills the screen as it does later in the ending. Scaled scenes now keep their top and lose their bottom under the text band (before, they were scaled about their middle, cutting heads at the top): Juni's legs go, T. Hawk is seen whole on the cliff.
  - **E. Honda's dojo:** no longer jumps to a smaller size as the camera pans, and no black edge at the left when it stops.
  - **Evil Ryu, Eagle, Balrog:** the character art and last pictures standing on the stage keep their size (Evil Ryu no longer grows while he slides in). So do the other last pictures that reach a 4:3 side but don't fill it: Adon, Blanka, R. Mika, Rose and Sodom.
  - **Dee Jay:** the blue burst beside his punch is gone (the black sides now reach the screen's edges: a square picture), and the green speed lines behind him reach the screen's sides.

### Technical
- `core/object/sprite_drawers.c`: an ending's scaled pictures about (192, `ENDING_TOP_Y` 8); `core/stage/tiles.c` mode 2 about (192, `SCENE_TOP`). Pictures over a scaled stage (`scaled_endings_oversize` 2) measured each frame (`measure_across`): grow when they cover 0 - 384, or as a kind 73 type 0 backdrop reaching a side that is under 288 across (Karin's truck) or beside a whole one growing (Evil Ryu's cave); else 1:1 (was: grow when reaching a side). Over a stage drawn as it is, a kind 73 type 0 backdrop (4) covering 0 - 384 but not already -48 - 432 is scaled (5). `mirrored_out`: Dee Jay's 112 - 272 backdrop on a scene with no layer shown, the frame's only scaled backdrop, drawn mirrored / plain out to 0 - 384.
- `core/task/ending.c` `scene_kept`: a scene scaled for bare columns (`scene_scaled` 2) stays scaled until a cut (kind or shown layers change, a layer jumps over 64, a gap in the ending's frames); a scene drawn as it is may still turn scaled. `scaled_endings_bare`: no layer shown.
- `extensions/widescreen.c` `widescreen_plain_adjust`: an ending's type 1 black side of any width under 384 at a 4:3 side reaches the 16:9 side (was 96 only).
- Checked: every character's Final Battle ending against 0.133.1 every 50 frames, with the new rules on the old middle anchor (only the endings above and the last pictures listed change), then by eye with the top anchor. 4:3 (arcade_ending_full hashes) and the scaled endings off unchanged. Parity: arcade_ending, wide_fight.

## 0.133.1
### For players
- **WIDE NATIVE, Ken's ending:** Charlie in his cockpit now fills the screen as he does in Chun-Li's ending (it is the same picture). In Ken's ending it stands at another place in the ending's map, with the clouds scrolling past behind it, so it was shown at the 4:3 size with the clouds carried on at the sides.

### Technical
- `core/task/ending.c` `scene_scaled`: in the endings' own map (ending kind 2), layer 1 not moving across (`held`: as the frame before, or just cut to) with no art past its 4:3 sides (`layer_wide` false) makes the scene scaled, whatever scrolls behind it. The other rules are as before.
- Checked: every character's Final Battle ending (ending_final) against 0.133.0 every 50 frames: only Ken's cockpit frames (6300 - 6700) change. Parity (lazy renderer): arcade_ending, arcade_ending_full, attract_mode, no_extensions; WIDE NATIVE check: wide_fight, wide_walls.

## 0.133.0
### For players
- **More of the game decompiled:** 35 more small functions, among them objects bouncing, sliding and starting their animations, the screen fades for one side, fighters' script branches on health, the CPU's random choices, and the network session's members, lock and error codes. Nothing plays differently.

### Technical
- `src/core/object/batch_steps5.c` (new): the last 15 ready functions of 17 - 24 instructions and the first 20 of 25 - 40. `src/core/psp_os.h`: wrappers for sceKernelWaitSema and sceKernelSignalSema.
- Checked: the coverage pass maps all 35 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, arcade_match, stage_objects_19_gen, free_battle_rows, arcade_ending_full, pause_config_original, super_finish, stage_objects_34_hawk, arcade_other_fighter, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, option_tour, no_extensions, free_battle, arcade_rival_dialogue and free_battle_rdramatic.

## 0.132.0
### For players
- **More of the game decompiled:** 56 more small functions, among them objects sliding, rising and counting down, the ending's next animation, fighters' script branches by ISM, and the network link's flags, group connect and matching end. Nothing plays differently.

### Technical
- `src/core/object/batch_steps4.c` (new): 54 of the 70 ready functions of 17 - 24 instructions. `src/core/object/steps.c`: 2 more step dispatchers (0x088884FC, 0x08961910). `src/core/psp_os.h`: wrappers for sceNetAdhocctlConnect and sceNetAdhocMatchingStop / Delete / Term.
- Checked: the coverage pass maps all 56 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, arcade_match, arcade_ending_full, super_finish, stage_objects_19_gen, pause_config_original, free_battle_rdramatic, stage_objects_15_sakura, arcade_rival_dialogue, stage_objects_34_hawk, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, option_tour, no_extensions and free_battle.

## 0.131.0
### For players
- **More of the game decompiled:** 44 more small functions, among them 16 step dispatchers, objects moving by their speeds and counting down, fighters' script starts, the network session's list and group scan, and this PSP's address and nickname. Nothing plays differently.

### Technical
- `src/core/object/batch_steps3.c` (new): the other 28 ready functions of 9 - 16 instructions (with 0x088DE8F0, left out of 0.126.0). `src/core/object/steps.c`: 16 more step dispatchers (0x088E2F48, 0x088EFF88, 0x088F5B18, 0x08905E14, 0x0895CD24, 0x0895CE40, 0x0895D8A0, 0x0895DAAC, 0x0895E42C, 0x089610B0, 0x08961154, 0x089615F8, 0x08961778, 0x089CF384, 0x089DA5DC, 0x089DDE90). `src/core/psp_os.h`: wrappers for sceNetGetLocalEtherAddr, sceUtilityGetSystemParamString and sceNetAdhocctlScan.
- Checked: the coverage pass maps all 44 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, arcade_ending_full, arcade_match, free_battle_rows, super_finish, pause_config_original, stage_objects_03_ken, stage_objects_19_gen, arcade_join_select, arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, option_tour, no_extensions, free_battle and arcade_rival_dialogue.

## 0.130.4
### For players
- **The ending watch scenarios go straight to the fight:** in `ending_arcade`, `ending_final`, `ending_rdramatic` and `ending_variable` the confirm presses no longer run on into the fight (they landed as a string of attacks before anyone met). From the moment the fight can be played both characters walk towards each other, then player 1 jabs; the first hit wins.
- **`--no-scaled-endings`** for `tools/watch_scenario.py`: the endings with black sides, as with Scaled endings off (the same as `--features ...,-scaled_endings`).

### Technical
- The fight's first playable frame (GAME + 2 = 2, + 4 = 3, + 6 = 3) measured per scenario with RYU: arcade 3788, rdramatic 2800, variable 2891, final 2905. Inputs from 60 frames before it to the end of the old walk / jab cycle are replaced: right and pad 2 left at it, right released 60 frames on, then every 60 frames square, square 18 later, right for 24. `ending_kumite` and `ending_dramatic` already walked in from before the fight and are unchanged.
- Checked: RYU and ZANGIEF in all four: the fight is won 60 - 70 frames after it can be played, the characters meeting first; Sagat's Final Battle ending with `-scaled_endings` (black sides).

## 0.130.3
### For players
- **WIDE NATIVE, Sakura's ending:** Ryu lying at the left edge is drawn whole.
- **Final Battle's watch scenario no longer shows a pre-fight dialogue the game never has.** `ending_final` forced the fight's number to 9 (Arcade's last fight), which made Final Battle start Arcade's M. Bison dialogue with both portraits left at the top. Final Battle in real play has no dialogue, so nothing in the game needed fixing; 0.130.2's change for those lines is taken back.

### Technical
- `core/object/sprite.c`: `INTO` 16 (was 32): Ryu's hand reaches 29 px into the picture in Sakura's ending; Cody's waiting partner 8.
- `extensions/widescreen.c`: `widescreen_text_shift` back as in 0.130.1.
- `tests/watch/ending_final.txt`: the `092E123C=9` poke removed (Chun-Li's two-fight Final Battle still reaches M. Bison and her ending without it).
- Checked: Sakura's Final Battle ending (Ryu at the left edge), Cody's (partner hidden until he walks in), Chun-Li's and Sakura's Final Battle without the poke (no dialogue, ending reached); Arcade's last fight forced to 9 before the map shows the opponent's portrait bottom-right, as the rival fight. Parity (lazy renderer): arcade_ending, arcade_ending_full, arcade_rival_dialogue, attract_mode, no_extensions; WIDE NATIVE check: wide_fight, wide_walls.

## 0.130.2
### For players
- **WIDE NATIVE endings: no pop-in when the camera pans.** A character carried into view by a pan (Ryu lying on the ground, Sagat behind M. Bison in Sagat's ending) is drawn whole as soon as it is on the screen, and stays whole when the pan stops at the old 4:3 edge. Someone waiting off the picture to walk in still stays hidden until they move.
- **Final Battle's pre-fight dialogue in WIDE NATIVE:** the lines at the bottom of the screen are now placed as Arcade's are. Final Battle shows both portraits at the top, so these lines weren't recognised as dialogue and stayed where the 4:3 screen had them.

### Technical
- `core/object/sprite.c`: an ending's sprite is "seen" once its anchor moves on the screen (walking, or with the camera: `DS_POS_X` after the anchor, so a pan counts though the sprite's own x stays) or its cells reach 32 px into the 4:3 picture; from then on it is drawn across the 16:9 screen for the rest of the scene (an entry resets when the sprite isn't drawn for 2 frames or its kind / type changes). Replaces 0.130.1's "still for 30 frames" test, which cut sprites carried in by a pan.
- `extensions/widescreen.c` `widescreen_text_shift`: with no dialogue portrait (kind 14 type 6) in a line's half of the screen, any portrait shown makes it dialogue.
- Checked: Sagat's Final Battle ending through the pan (frames 4560 - 5000); Cody's partner still hidden until he walks in; E. Honda's ending; Final Battle's dialogue (Sagat) beside Arcade's (arcade_rival_dialogue). Parity (lazy renderer): arcade_ending, arcade_ending_full, arcade_rival_dialogue, attract_mode, no_extensions; WIDE NATIVE check: wide_fight, wide_walls.

## 0.130.1
### For players
- **WIDE NATIVE endings: characters and scenery standing at the old 4:3 edge are drawn whole.** Sagat walking in behind M. Bison in his ending, E. Honda reaching in from the left, Ryu lying at the edge in Sakura's ending, and the temple and hill on the left of Ryu's sunset stage (Ryu's, Sagat's and Sakura's endings) were still cut at the old edge: they were placed just past it and stood still, so they were taken for someone waiting off-screen. Someone wholly off the picture still stays hidden until they move.

### Technical
- `core/object/sprite.c`: an ending's sprite placed outside 0 - 384 that hasn't moved for 30 frames is cut at 4:3 only if, as drawn last frame, its cells reached less than 32 pixels into the 4:3 picture (`INTO`: a cell's edge is often transparent: Cody's partner's reach 8). `sprite_grid.c` records the leftmost and rightmost x of a sprite's cells while it is drawn (`sprite_grid_extent_*`), before any cut. The temple and hill are an ending sprite (kind 79 type 18 at x -56), not part of the stage layers.
- `tools/ending_stages.py`: each of the stage's layers in a band now has its own offset (`StageSource` dx / dy), and plain blocks (4 colours or more) count, so a sky band can be matched; one more band (ending 16 on st16). The table is otherwise as before.
- `docs/TESTS.md`: `ending_final` as the quickest way to an ending.
- Checked: every character's Final Battle ending (ending_final) in WIDE NATIVE against 0.130.0, every 50 frames; 6 endings differ (Ryu, Sagat, Sakura, E. Honda, Cody, Charlie) and each was looked at. Parity (lazy renderer): arcade_ending, arcade_ending_full, attract_mode, no_extensions; WIDE NATIVE check: wide_fight, wide_walls.

## 0.130.0
### For players
- **WIDE NATIVE endings on Ryu's stage show the whole stage:** in Ryu's, Sagat's and Sakura's endings the sunset stage no longer stops at the old 4:3 edges (the black block bottom left, the flat orange on the right): the rocks, trees and cliffs carry on to the screen's sides, taken from Ryu's stage itself.

### Technical
- Decompiled 0x08819300 (`core/stage/background.c`, `draw_layer_16_tall`): the endings' layer 1, a 16-pixel layer from a map of 64 x 64 tiles scrolled by its own +18 / +98. Wrapped for the scaled endings (`scaled_endings_stage_layer`).
- The ending's own copy of a stage scene (endNN_u.pac's maps and textures) holds only the 24 columns of the 4:3 picture. `tools/ending_stages.py` compares every ending's layer bands with every stage's layers, 16 x 16 blocks as colours, and writes `src/extensions/scaled_endings_stages.h`: the band (checked by a crc32 of its map words), the stage, its offset and which of the stage's layers in which order make the ending's tiles (Ryu's: layer 2's 32-pixel tiles under layer 1). Kept only when they give back at least 60 % of the band's blocks: 7 bands (endings 00, 0B and 0D on st00; 07 and 27 on st07; 05 on st05; 28 on st21).
- `src/extensions/scaled_endings_stages.c`: after 0x08819300 draws, in a scene shown wide (tiles_ending_mode 0), a band of the table found in the layer's map gets 8 columns each side drawn from the stage's archive into a texture of our own (5551; the 4-bit textures in tools/data/palette_pairs.json's colours) and drawn at the layer's depth, placed by its scroll. `rt_archive_read` (platform/hle_io.c) reads a data/ archive whole as the game's own opens would (assets/ first). Only the drawing changes.
- Checked: Ryu's, Sagat's and Sakura's stage scenes drawn in WIDE NATIVE; every character's Arcade ending run and its log read: the fill is drawn for Ryu, Sagat, Sakura, Guy and Maki only (Guy's and Maki's columns fall off the screen). Parity (lazy renderer): arcade_ending, arcade_ending_full, attract_mode, no_extensions; WIDE NATIVE check: wide_fight, wide_walls.

## 0.129.0
### For players
- **WIDE NATIVE endings, fading out after a button press:** pressing a button during an ending no longer flashes the scene back to 4:3 with black sides while it fades; it fades as it was shown.
- **Characters walking in or out of an ending's scene are drawn whole:** Guile, M. Bison, Chun-Li, Charlie's plane and the rest are no longer cut off at the old 4:3 edge as they cross it. Someone waiting off-screen to walk in still stays out of sight until they move.
- **Character art over a stage background keeps its size:** the last portrait before THANK YOU FOR PLAYING and scenes such as Sagat and Ryu under the setting sun now scale only the background to fill the screen; the character is drawn at its own size, so heads and shoulders are no longer cut off. Art drawn right to the old 4:3 edges (Evil Ryu, Rose) still grows with the background, so its straight edge stays off-screen. The endings' own drawn scenes (close-ups, statues, bursts, Charlie in his cockpit) still fill the screen as one picture.

### Technical
- `core/task/ending.c`: 0x089DE390 (the draw-only step after a button press) loops over many frames in one call; `widescreen_ending_more()` (widescreen.c; stand-in in extensions_off.c) marks each of them as an ending's frame, so `widescreen_in_ending` stays true through the fade.
- `core/object/sprite.c` `ending_sides`: with the scaled endings on, an ending's sprites are clipped to the 16:9 screen, not the 4:3 picture; a sprite whose x is outside 0 - 384 and hasn't moved for 30 frames (`parked`, tracked by sprite address) is still clipped at 4:3.
- `extensions/scaled_endings.c` `scaled_endings_oversize`: pictures (kinds 73 / 77 / 78) grow with a scaled scene only in ending kind 2 (0x09358BE0 + 308: the endings' 24-tile map); over kinds 0 / 1 (a stage's layers) the picture is measured first (`sprite_grid_measure`: its cells' leftmost and rightmost x, nothing drawn) and kept at its size unless it reaches a 4:3 side (`sprite_ending_oversize` 2 -> 1 or 3, decided once for the sprite and what is linked to it).
- Checked: every character's Arcade ending (ending_arcade, 37 characters) drawn in WIDE NATIVE with the old and new builds every 50 frames, the differing frames listed and a sample of each character's looked at; the button-press fade (Guile, frame 11000). Parity (lazy renderer): arcade_ending, arcade_ending_full, attract_mode, no_extensions; WIDE NATIVE check: wide_fight, wide_walls.

## 0.128.2
### For players
- **The documents brought up to date with EX. SETTING's pages:** PLAYERS.md (every page and row, the unlocks and how the game earns them), SAVES.md (forced unlocks are never saved; `[cheats and unlocks]` and `[progress]` in a3mx.cfg; DELETE resets every page), BUILDING.md, KNOWN_ISSUES.md (N8: NETWORK with VIRTUAL PSPS off, worked round), ARCHITECTURE.md, LAYOUT.MD and ROADMAP.md.

### Technical
- Docs only; nothing in the program changed.

## 0.128.1
### For players
- **EX. SETTING's greyed rows (4P) in a new grey:** solid grey with a dark outline, and under the cursor a lighter grey with a dark red outline. No gradient. The cursor can now land on them; their values can't be changed.

### Technical
- `exsetting.c`: font 1 gets two colours of its own, 14 and 15, for good (the first time EX. SETTING opens): a ninth texture page (page table entry 0x3F2) and a ninth descriptor in a copy of the font list (0x08A05080), made from colour 10's glyphs (14: dark outline, grey inside; 15: colour 9's red outline, light grey inside). Colour k of font 1 is at rows 144 k + 32 to + 80 of the font's pages, so 14 and 15 fall in the ninth.
- Checked in WIDE NATIVE (page 3/5, a greyed row unselected and selected); parity for option_tour and attract_mode.

## 0.128.0
### For players
- **EX. SETTING has five pages with Cheats and Unlocks:** 1/5 the unlocks, 2/5 1P and 2P HEALTH / GUARD / SUPER, 3/5 3P's (4P shown greyed out: there is no fourth fighter yet), 4/5 World Tour and EDIT MODE, 5/5 PRIORITY and VIRTUAL PSPS.
- **The unlocks one by one** (page 1/5, all ON by default): SHIN AKUMA, FINAL M.BISON and EX BALROG (SELECT held when choosing them), SHIN AKUMA BATTLE (L + R on FINAL BATTLE), BATTLE VARIANTS (L + R on DRAMATIC, VARIABLE and R.DRAMATIC), EDIT MODE POINTS (9999) and ISM-PLUS (all 26). UNLOCK ALL is gone. A forced unlock is no longer written into your save: OFF goes back to what your save has really earned.
- **EDIT MODE EXP, X-ISM, A-ISM and V-ISM EXP** (page 4/5): MAX gives the character EDIT MODE is making full EXP and Lv 32 (that ISM's Lv 32, MASTER).
- **VIRTUAL PSPS OFF:** the MODE MENU's NETWORK tile is grey and can't be chosen (going in with the network stubbed crashed the game).
- Every row is kept in a3mx.cfg (`[cheats and unlocks]`: `shin_akuma`, `final_m_bison`, `ex_balrog`, `shin_akuma_battle`, `battle_variants`, `edit_mode_points`, `ism_plus`, `edit_exp` ...); `unlock_all` is no longer read.

### Technical
- The unlock bits found (docs/PSP_PROGRAM_MAP.md): the system data's +0x52 bits by mode cleared (0x0882AE20) and Arcade (0x089DE194), their readers (SELECT's extras, the MODE MENU's L + R variants, EDIT MODE's points at 0x088D43BC), +0x50 bits 0 - 2, the ISM-Pluses (+0x200, 0x0883B800). No character is hidden in MAX (the random box's pool has none).
- `cheats_unlocks.c`: the unlock rows force bits each frame from the moment the save is in; the bits the game earns are followed (hooks on 0x0882AE20 and 0x0883B800, a wrapper on 0x089DE194: the forced bits are off while they run), and `cheats_unlocks_unforce` puts the options piece back to the earned bits wherever it is saved (savestore.c's image, a3mx.dat / a3mx.cfg, and hle_sys.c's memory-stick save). A load takes the forced bits off until it is in. The one Arcade bit serves four rows: `src/platform/unlocks.h`'s `rt_unlock_blocked` (0 without the extensions) is asked by cursor.c, battle_select.c and mode_menu.c for the ones that are OFF and not earned.
- EDIT MODE (mode 14) edits the entry record 0x09358528 + 0x354 n: the EDIT MODE rows set its EXP and levels there (not its STATUS).
- `exsetting.c`: five pages; rows can be greyed (colour 8) and passed by the cursor; `exsetting_mode_menu` (from padicons_mode_menu, before 0x0888C5B0) greys texture page 0x30's NETWORK tile (176 x 31 at y 192; kept and put back when VIRTUAL PSPS is on again) and drops Cross / START on it.
- Checked: SELECT on Akuma gives Shin Akuma with SHIN AKUMA ON and Akuma with it OFF while FINAL M.BISON keeps the bit forced; with the defaults the memory has every bit and a3mx.cfg's `[progress]` keeps the earned 0000 / 00011B2F; all rows OFF leaves the memory as the save; EDIT MODE EXP and A-ISM EXP MAX set the record's EXP and Lv 32; NETWORK greyed, bright under the cursor, Cross and START do nothing; EX. SETTING's five pages in WIDE NATIVE. Parity (lazy renderer) for attract_mode, arcade_fight, option_tour, arcade_ending, mode_tour, save_load, select_choices, free_battle_rows and no_extensions.

## 0.127.2
### For players
- **WIDE NATIVE, M. Bison's stages, corrected:** the trees at the screen's sides now sway with the rest of the background at both walls, with no seam and no flicker. 0.121.1 fixed only the left side, and with the wrong picture.

### Technical
- `core/stage/tiles.c`: the animated 32-pixel layers (kinds 0xDA / 0xEE, stages 0x0A / 0x1E) keep each map row as one strip of pictures; a frame's window starts 24 columns on from the last's and its own picture is the window's columns 8 - 31 (0 - 7 are the previous frame's end, frame 0's empty; 32 on the next frame's start). In WIDE NATIVE their columns now wrap round within the frame's own picture (`anim_wrap` in draw_grid), on both sides; 0.121.1's frame-10 tiles for frame 0 are gone. NORMAL and WIDE draw as before.
- Checked: the map's tile words logged for every frame; stage_objects_29_bison1 drawn in WIDE NATIVE over twelve frames at each wall (fighters held at the right wall with --poke), the joins' colour step (16:9 x 39 at the left wall, x 442 at the right) no bigger than the art's own tile edges; parity passed for stage_objects_29_bison1, stage_objects_30_bison2 and wide_fight.

## 0.127.1
### For players
- **WORLD TOUR EXP MAX now maxes the character too:** Lv 32 and every STATUS value (ATTACK, SC ATTACK, DEFENSE, GAUGE, STAMINA) at its limit, at once; X-, A- and V-ISM EXP MAX put that ISM at Lv 32 (MASTER). Before, the EXP was full but the levels stayed at 1. SAVE the World Tour data to keep it.
- **LOAD DATA in World Tour and LOAD in ENTRY MODE:** the confirm sound is no longer cut short.

### Technical
- `cheats_unlocks.c`: the World Tour entry's levels (+4 the total, +5 / +6 / +7 X-, A-, V-ISM, level - 1, 31 = Lv 32) and its five STATUS values (+0x26 - +0x2E) set to their limits (+0x30 - +0x38), found by poking and looking at World Tour's status screen.
- `sysdata.c`: the save / load task's off-screen hold is paced in World Tour and ENTRY MODE (mode 3 / 4), and lasts 40 frames after the load (~9 frames): frames run at full speed had played the confirm sound faster than real time, and the audio queue dropped the rest.
- Checked: the status screen with WORLD TOUR EXP and A-ISM EXP MAX (Lv 32, A-ISM Lv 32 MASTER, STATUS 120 / 120 / 120 / 120 / 140); a World Tour SAVE then LOAD DATA still loads; parity for mode_tour, save_load and arcade_fight. The sound itself can't be heard here: please listen.

## 0.127.0
### For players
- **Cheats and Unlocks:** OPTION MODE > EX. SETTING now has pages. Page 1/3: 1P, 2P and 3P HEALTH (NORMAL, INFINITE, HALF, NONE: one hit knocks out), GUARD (NORMAL, INFINITE, HALF, NONE: the next guard crushes) and SUPER (NORMAL, INFINITE, LV1 - LV3, NONE), for each fighter slot, the computer's too, in every mode but network battles. Page 2/3: World Tour EXP and its X-, A- and V-ISM EXP at MAX, and UNLOCK ALL (what the launcher's *Everything unlocked* did, on by default). Page 3/3: the options EX. SETTING always had.
- **EX. SETTING's pages:** side arrows and the page number above the version, as on SCORE RANKING; L / R turn the page anywhere, left / right on DEFAULT and EXIT. DEFAULT puts back only the page you are on. A line or two under the rows says what the row under the cursor does. In NORMAL, WIDE and WIDE NATIVE. With the Cheats and Unlocks extension off, EX. SETTING is only its own page, 1/1.
- **COUCH CO-OP is now VIRTUAL PSPS:** NETWORK finds pads 2 and 3 (or the computer) as other PSPs, all on this PC.
- **The launcher's Extensions tab in three sections:** Core (Silent saves, Boot to the MODE MENU, MODE MENU icons, the F2 / SELECT + START key, Extra menus and settings), Display (Widescreen, I-ISM ranking and wipe, Scaled endings, Stage Extensions, Shaders) and Extra (Cheats and Unlocks, Local multiplayer, I-ISM for both sides).
- **I-ISM is now two extensions:** *I-ISM ranking and wipe* (`i_ism_display`: the I-ISM score ranking in the attract mode and the yellow I / gold logo wipe into the fight), now **off by default**, and *I-ISM for both sides* (`i_ism_select`: an entry character can be picked for the other side where a mode allows it), on by default.
- **Boot to the MODE MENU is now on by default.**
- The MODE MENU bar extension is now called *MODE MENU icons*.
- Not carried over (none needed before 1.0): your Extensions ticks for `hud`, `i_ism` and `unlocks`, and `couch_coop` in a3mx.cfg (now `virtual_psps`): check the tab and EX. SETTING once.

### Technical
- `ext_features.h`: `hud` renamed `mode_menu_icons`; `i_ism` split into `i_ism_display` and `i_ism_select`; `unlocks` replaced by `cheats_unlocks` (`FEAT_CHEATS_UNLOCKS`, on by default); the enum and table in the launcher's order, each feature with a `section` (`FEATURE_SECTIONS`: Core, Display, Extra), drawn as headings. Defaults: `boot_to_menu` on, `i_ism_display` off. Old names are refused.
- `src/extensions/i_ism.c` split into `i_ism_display.c` (wrappers `i_ism_display_*`) and `i_ism_select.c` (`i_ism_select_bselect_grid`); the wrapper names in `src/core` follow.
- `src/extensions/cheats_unlocks.c` (new): `cheats_unlocks_frame`, from `sysdata_frame`, while a round is on (GAME + 2 = 2, + 6 = 3: not the attract demos) and the mode isn't 1 or 12. Fighter offsets measured on the PSP program: health +0x70, full +0x72, super gauge +0x16E (0 - 144, levels of 48), guard gauge size +0x22C / damage +0x22D; World Tour EXP in the entry each side plays as (0x09358528 + 0x354 n: +8 the total, +0xC / +0x10 / +0x14 the ISMs'). Settings in a3mx.cfg's `[cheats and unlocks]` (settings.c); SAVE LOAD > DELETE resets them. `sysdata.c` holds the unlocks only with the feature and UNLOCK ALL on.
- `exsetting.c`: EX. SETTING as pages of rows (label, value, names, description); strings for the text queue kept in a pool of ours; the side arrows drawn into our texture page and shown by two objects like L2's 2; rows 14 apart from y 0x1C; the green bar placed on the row. `rt_couch_coop` renamed `rt_virtual_psps`.
- `--features` with an unknown name lists the names from the table; the features' description buffer is 256 bytes.
- Tests keep running what they ran before: `tests/parity.py` `TEST_FEATURES` = `default,-shaders,-boot_to_menu,i_ism_display` (also `tools/watch_scenario.py`'s default and `tests/gl_test.py`); `boot_to_menu.txt` adds `i_ism_display`; the stage measuring tools turn `boot_to_menu` off.
- Checked: parity (memory hashes, lazy renderer) for option_tour, attract_mode, free_battle_rows, arcade_fight and save_load; EX. SETTING's pages looked at in NORMAL, WIDE and WIDE NATIVE, and as 1/1; the cheats in arcade_fight (INFINITE health, LV2 super, HALF health, NONE guard and super all held) and World Tour EXP MAX in a World Tour fight.

## 0.126.0
### For players
- **More of the game decompiled:** 44 more small functions, among them 14 step dispatchers, objects moving by their speeds and counting down, the network session's list, checksum and flags, and a fighter's script start. Nothing plays differently.

### Technical
- **The batch tool's profile refreshed:** the list of translated functions the 69 scenarios reach (decomp-tools prof/union.txt, last made at 0.82.0) was made again with a counting build: 2,051 reached, 781 of them new to the list, so 307 functions of 9 - 400 instructions are ready instead of 12. The function count itself (14,881) was checked against the program: the functions cover all its code, with at most about 10 small ones merged into others.
- `src/core/object/batch_steps2.c` (new): 30 of the 87 ready functions of 9 - 16 instructions. `src/core/object/steps.c`: 14 more step dispatchers (0x08824F28, 0x08831B34, 0x08832C28, 0x08845530, 0x0884559C, 0x08874400, 0x0887E950, 0x0887F250, 0x0888A364, 0x0888A920, 0x088EB67C, 0x088EB6B0, 0x088EBEC4, 0x088EF988). Left out: 0x088DE8F0 (two system calls, sceNetGetLocalEtherAddr and sceUtilityGetSystemParamString, with no wrapper yet).
- Checked: the coverage pass maps all 44 to scenarios; parity (memory hashes, lazy renderer) passed for network_match, arcade_rival_dialogue, arcade_match, free_battle_rows, stage_objects_03_ken, arcade_ending_full, super_finish, free_battle_dramatic, stage_objects_15_sakura, pause_config_original, stage_objects_19_gen, attract_mode, arcade_fight and no_extensions.

## 0.125.0
### For players
- **More of the game decompiled:** 10 more functions, among them six characters' set-ups when a fight starts (their move tables, shadows and companion objects), another character's data unpacked, a score put into the attract mode's rankings, and a fighter's name panel. Nothing plays differently.

### Technical
- `src/core/object/batch_large6.c` (new): the eight made ready by 0.124.0 (0x08896160, 0x08891FA0, 0x088ED71C, 0x08929B8C, 0x08908F68, 0x0890DEC4, 0x0899A430, 0x08982ECC) and two of 166 - 168 instructions (0x08892D6C, 0x0896A6C4). Tables in docs/PSP_PROGRAM_MAP.md.
- Checked: the coverage pass maps all ten to scenarios (arcade_match, attract_mode and arcade_other_fighter run them all); parity (memory hashes, lazy renderer) passed for arcade_match, attract_mode, arcade_other_fighter, arcade_ending, free_battle_team, free_battle_dramatic, network_match, arcade_fight, arcade_rival_dialogue, arcade_ending_full, super_finish and no_extensions, and the paired Survival R.DRAMATIC run.

## 0.124.0
### For players
- **More of the game decompiled:** 10 more functions, among them how much damage a hit does (by character, level, combo, health and the hit's strength), a hit's effect and its score, a character's data unpacked when it is loaded, whether a button counts for a fighter (Training's guard settings included), a fighter's name and win count on screen, and screens that reset the fight as they start. Nothing plays differently.

### Technical
- `src/core/object/batch_large5.c` (new): the four made ready by 0.123.0 and 0x08857BD0 (0x08896190, 0x089DE3F4, 0x088B2FE8, 0x088BE118, 0x08857BD0), and five of 146 - 159 instructions (0x08872D20, 0x0886EB48, 0x08988FAC, 0x088758E8, 0x08892020). Tables in docs/PSP_PROGRAM_MAP.md.
- Checked: the coverage pass maps all ten to scenarios (arcade_ending and attract_mode run them all); parity (memory hashes, lazy renderer) passed for arcade_ending, attract_mode, arcade_fight, arcade_match, arcade_other_fighter, network_match, super_finish, free_battle_team, free_battle_dramatic, arcade_ending_full, arcade_rival_dialogue, no_extensions and stage_objects_13_sagat, and the paired Survival R.DRAMATIC run.

## 0.123.0
### For players
- **More of the game decompiled:** 12 more functions, among them the ending task itself, the fight's resets, when a fighter may throw and when one gets up early (a human by buttons or Training's setting, the computer by its level), the score a hit is worth, the score panel's digits and the entries' panel. Nothing plays differently.

### Technical
- `src/core/object/batch_large4.c` (new): the eight functions made ready by 0.122.0 (0x08821FC8, 0x08821F9C, 0x0885EB2C, 0x088B4D88, 0x08821FEC, 0x089DE0E8, 0x088CE274, 0x08862484) and four of 137 - 142 instructions (0x088586C8, 0x08887EE8, 0x08857810, 0x08866A84). Tables in docs/PSP_PROGRAM_MAP.md.
- Checked: the coverage pass maps all twelve to scenarios (arcade_ending, attract_mode and mode_tour run them all); parity (memory hashes, lazy renderer) passed for arcade_ending, attract_mode, mode_tour, arcade_match, arcade_fight, arcade_other_fighter, network_match, super_finish, arcade_rival_dialogue, arcade_ending_full, free_battle_team, free_battle_dramatic and no_extensions, and a paired Survival R.DRAMATIC run (6,000 frames, NORMAL).

## 0.122.0
### For players
- **More of the game decompiled:** 10 larger functions, among them how much a hit takes off and the spark it makes, a fighter's life at the start of a round in each mode (Survival's kinds, TEAM, network battles), the select screen's cursor set up for a player and the entry characters put into its grid, the entries' names and numbers, and a screen's set of objects. Nothing plays differently.

### Technical
- `src/core/object/batch_large3.c` (new): the ten smallest of the 31 ready functions of 61 - 400 instructions (`ready.py 61 400`, 93 - 136 instructions): 0x0885EB74, 0x088B1ED0, 0x08871AC4, 0x08865BEC, 0x08875DBC, 0x088CE33C, 0x088939DC, 0x088625C0, 0x08896DE8, 0x088CD7E4. Tables in docs/PSP_PROGRAM_MAP.md.
- Checked: the coverage pass maps all ten to scenarios (arcade_other_fighter, mode_tour and no_extensions run them all); parity (memory hashes, lazy renderer) passed for arcade_other_fighter, mode_tour, no_extensions, attract_mode, arcade_fight, arcade_join_select, network_match, free_battle_team, select_choices, arcade_ending, free_battle_dramatic, arcade_rival_dialogue, arcade_match and super_finish; also a Survival R.DRAMATIC run (6,000 frames, reference and decomp paired, NORMAL), where 0x08865BEC takes its Survival branch.

## 0.121.2
### For players
- **WIDE NATIVE, Survival's results after a round:** the four rows (TIME, the ISM's score, MAX COMBO, VITAL) now fly in to the screen's right edge, as the five-row panel of the other modes does, instead of stopping at the old 4:3 side. This is the panel of every Survival variation (R.DRAMATIC and R.DRAMATIC with lives included) and of Free Battle's TEAM.

### Technical
- `extensions/widescreen.c`: `panel_piece` takes the round-win panel's other pair of parts too. 0x08855BD8 picks them from 0x08A16DF8: kind 1 types 9 / 15 (five rows), or 8 / 7 (four rows) in mode 7 (Survival, all eight variations), mode 6 and mode 0x10 with BATTLE + 159 = 2 (Free Battle TEAM); the table has no other pair. Both stop at x 240, so the same shift (-48 at x -144 to +48 at x 240) applies.
- Checked: Survival R.DRAMATIC drawn in WIDE NATIVE through the panel (frames 4200 - 4330 of a headless run, opponents held at 1 health); found by logging the pool's kind 1 objects with their maker (removed). Parity passed for wide_fight, free_battle_team and arcade_fight.

## 0.121.1
### For players
- **WIDE NATIVE, M. Bison's stages:** the trees and the ground's dark band at the screen's left side no longer blink out for a moment every second or so near the left wall (M. Bison's first stage, as in Final Battle, and his second).

### Technical
- `core/stage/tiles.c`: the animated 32-pixel layers (kinds 0xDA / 0xEE, stages 0x0A / 0x1E: 11 frames 24 map words apart in each 0x110-word row) leave map columns 0 - 7 empty in frame 0, columns the 4:3 screen never reaches; WIDE NATIVE's two extra columns on the left did, for 6 frames in every 66. An empty extra tile there now comes from frame 10, the frame before. NORMAL and WIDE draw as before.
- Checked: frame 0 of both layers logged (columns 0 - 7 empty, the other ten frames full); stage_objects_29_bison1 drawn in WIDE NATIVE before and after; parity passed for stage_objects_29_bison1, stage_objects_30_bison2 and wide_fight.

## 0.121.0
### For players
- **More of the game decompiled:** 25 more functions, among them the CPU choosing a throw or an attack against its opponent, the start of the CPU's scripts, the fight's objects reset before each fight, the camera lines' starts, and particles and panels set up. Nothing plays differently.
- **I-ISM, checked:** player 2 can already pick an entry character on Arcade's select screen (after joining with Start) and play it; no change was needed.

### Technical
- `src/core/object/batch_mid12.c` (new): the 25 ready functions of 11 - 76 instructions (`ready.py 9 80`): 0x089CFFC4, 0x088B4C40, 0x089E0144, 0x088AAD0C, 0x088ADEF0, 0x0892EEE8, 0x08869A88, 0x0887E420, 0x08821F58, 0x0885EE74, 0x088B4F2C, 0x088790C4, 0x088BD180, 0x089DEC88, 0x088788D4, 0x0887B7FC, 0x089CF6A8, 0x089E0054, 0x089E00CC, 0x089E3400, 0x08877448, 0x088B40E0, 0x08822040, 0x088ABC3C, 0x088B5074. Tables in docs/PSP_PROGRAM_MAP.md.
- Checked: the coverage pass maps all 25 to scenarios (attract_mode, arcade_ending and arcade_other_fighter run them all); parity (memory hashes, lazy renderer) passed for attract_mode, arcade_other_fighter, arcade_ending, arcade_fight, boot_to_select, arcade_match, network_match, super_finish, free_battle, free_battle_team, mode_tour, arcade_join_select, no_extensions, option_tour, stage_objects_10_guy and free_battle_dramatic.

## 0.120.0
### For players
- **WIDE NATIVE, endings: the new Scaled endings extension** (on by default; launcher **Extensions** tab, `--features ...,-scaled_endings` to turn it off). A scene with its own art past the 4:3 sides (scrolling skies, stages) shows it; any other is drawn 1.25 times larger, layers and pictures together, as the super finish's backdrops are, so it fills the 16:9 screen. Profile pictures move to the screen's edges.
- **With Scaled endings off** the endings keep black sides: nothing of the scenes, nor anything waiting off the 4:3 screen, shows in the margins, and nothing moves.
- **No more mirrored endings:** the speed-line and vertical-line scenes are no longer carried on mirrored; they are scaled (or black-sided) like the rest.
- **WIDE NATIVE, the endings' lines:** before the credits they are laid out across the screen, centred, with longer lines; while the staff credits roll they move into the left margin, giving the credits more room.

### Technical
- `src/core/task/ending.c` (new): the ending's task and its layers decompiled: 0x089DE2C0 (the step), 0x089DE390 (the draw-only step), 0x089DE444 / 0x089DE4B4 (the layers' places), 0x089DE7C0 (timed fade-out, 0x0887C708, sound 0xB4), 0x0881A2C8 (the three layers by the ending's kind, 0x09358BE0 + 308: 0 a stage's, 1 16/32-pixel layers, 2 the 24-tile map 0x0881B7C8; maps from 0x08A07918).
- `extensions/widescreen.c`: an ending's frame is noted (0x089DE2C0 / 0x089DE390 wrapped, `widescreen_in_ending`); the staff credits are known by a text asked for through the text queue (0x0880A6CC, `core/text/queue.c`) above y 240.
- `extensions/scaled_endings.c` (new feature `scaled_endings`, needs `widescreen`). The scene decision is in `ending.c`'s 0x0881A2C8: scaled when a layer stands still on a multiple of 384 (its map's 4:3 pictures side by side), or when no tile layer has art past both 4:3 sides (each layer's columns counted first, `tiles_counting` in `tiles.c`); then the tile layers, the picture layers (`background.c`) and the sprites of kinds 73, 77 and 78 with what is linked to them (`sprite.c`, `sprite_drawers.c`) are drawn 1.25 times larger about (192, 72); profile pictures (kind 74, x 64 / 320) move 48 out. Off: `tiles_ending_quad` cuts every layer quad at the 4:3 sides.
- `core/object/sprite.c`: in an ending a sprite tree is cut at the 4:3 sides (`sprite_grid_clip_x`), a moved profile picture at the 16:9 edge on its side.
- `core/stage/tiles.c`: 0x0881B7C8's mirroring (0.99.22) removed; `scene_mirror` is only 0x0881AB28's kind 5 now (its columns round its 12).
- `core/object/text_boxes.c`: an ending's lines: while the credits roll 40 further left; otherwise joined, wrapped at 44 characters and centred on x 192, only the characters typed so far shown.
- Checked: parity arcade_ending, arcade_ending_full (the ending task and layers decompiled), arcade_fight, arcade_rival_dialogue, attract_mode, no_extensions and wide_fight; by eye (headless, every 20 frames) Akuma's, M. Bison's, Chun-Li's, Sakura's, Ryu's and Ken's arcade endings with Scaled endings on, Chun-Li's off.

## 0.119.1
### For players
- **The I-ISM ranking's plates:** the small plates behind the faces on the rows are I-ISM's yellow, where they were V-ISM's blue-purple. The faces keep their own colours (0.119.0 turned some of their purples gold too).

### Technical
- The plates are flat translucent boxes, not pictures: `object/batch_large2.c`'s 0x088BDBB8 (`setup_name_box`) colours them by the row's ISM (+92: 1 red E05000, 2 green 50E000, 3 blue 5050E0, at half alpha). It is wrapped (`i_ism_name_box`), and on the I-ISM ranking its colour becomes E0D020. The row palettes 56 - 63 are no longer recoloured.
- Checked: parity passed for attract_mode and no_extensions.

## 0.119.0
### For players
- **The I-ISM ranking:** the game keeps the entry characters' records (their own score table) but the attract mode never showed them. With the `i_ism` feature the rankings after the third demo now go X-ISM, A-ISM, V-ISM, then I-ISM: "I-ISM SCORE RANKING" in gold, the bars and band in I-ISM's yellow. `tests/watch/i_ism_ranking` jumps straight to it.

### Technical
- `src/core/object/ranking.c` (new): 0x088BC164 decompiled, the ranking screen's start: the table of the attract cycle (0x09358400) into 0x09525DE8, the background layer, the first place's portrait colours and the screen's five palettes by the kind's ISM (+14 % 3). The rankings: system data 0x08A05AA8, eight tables of 38 records of 0x14 bytes; 0 - 2 X / A / V scores, 3 - 5 their VS wins, 6 / 7 the entries' (the record writer 0x08892A98 sends an entry's run there).
- `extensions/i_ism.c`: the attract cycle (title.c's 0x0888B8D4 wrapped) goes 0, 1, 2, 6; while table 6 is shown its title's letter (picture 0x2C, V) becomes the unused Z (0x2B), whose cached cell (0x088112A8 wrapped, `sprite_grid.c`) gets an I copied from the "-I" cell of "-ISM"; the screen's palettes, and the rows' as they come in (14 - 19, 56 - 63), turned gold by hue.
- Checked: parity passed for attract_mode (the ranking start runs twice) and no_extensions; a 24,000-frame attract run with Dan's save reaches the I-ISM ranking fourth.
- Known: the small plates behind the faces on the rows stay V-ISM's blue-purple.

## 0.118.6
### For players
- **The I-ISM wipe after a win too:** the wipe from the win screen to the map is the same logo (the single object's type 0x0E); an entry who wins now gets the yellow I and the gold logo there as well, where it was A-ISM's green columns with a leftover gold logo.
- **Not in World Tour:** there an entry's ISM is the one chosen to level up, so the wipes keep that ISM's look, as the game has it.

### Technical
- `src/extensions/i_ism.c`: the fading shapes of types 0x0D and 0x0E; `wipe_is_entry` is false in mode 3 (World Tour).
- Checked: Arcade with Dan's entry 1, the second fight's wipe and the wipe after the win.

## 0.118.5
### For players
- **The other side can play an entry character (I-ISM):** in Free Battle (and the other modes on that select screen: Survival, Training ...), the box for player 2 or the computer can now go onto the entries' row and pick one. The game skipped those boxes for a side no player had joined. Part of the `i_ism` feature; a network battle keeps the game's own rule (each side has its own entries there).
- `tests/watch/i_ism_cpu_entry` shows it: the computer as your entry 1, I-ISM on the VS screen and the yellow I wipe. The watch tool brings in your save for every `i_ism_*` scenario.

### Technical
- `src/core/select/battle_select.c`: 0x088A6A10 (the grid's cursor) wrapped by `i_ism_bselect_grid`, which opens the grid's lock (0x08A2B3A9) on row 6, the entries', while the cursor moves and puts it back after.
- Checked: parity passed for free_battle, free_battle_rows, free_battle_team, free_battle_join_in and no_extensions; the pick and the wipe looked at with Dan's save.

## 0.118.4
### For players
- **The I-ISM wipe's I leaves a band at the top as at the bottom,** as X-ISM's X does: its top serif moved 8 down (the serifs keep their widths; the stem is 8 shorter).

### Technical
- `src/extensions/i_ism.c`: the I's quads (top band to 24, top serif 24 - 56).

## 0.118.3
### For players
- **The I-ISM logo's corner pixels in the outline's hue:** purple #943184 and pink #C64273 (Dan's picks from the World Tour map's NEXT STAGE bar), as X-ISM's are a darker orange and V-ISM's a darker cyan, where they were a muddy blend of the outline and the gold.

### Technical
- `src/extensions/i_ism.c`: GOLD entries 2 and 3.

## 0.118.2
### For players
- **The I-ISM logo's gradient as deep as the other ISMs':** X-ISM's, A-ISM's and V-ISM's run from nearly black to the wipe's colour, so the gold one now runs from a dark brown (#311800) through #C87B01 to the yellow (#F3E40C); the outline is magenta (#B53184, from the World Tour map's NEXT STAGE bar), a bright contrasting line as their orange, yellow-green and cyan are.

### Technical
- `src/extensions/i_ism.c`: the GOLD table.

## 0.118.1
### For players
- **The I-ISM logo's gold, as Dan's second mock-up:** the gradient now runs from #C87B01 to the wipe's own yellow (#F3E40C) in the middle, as the green logo's runs into the wipe's green (ALPHA's H matches the background); the letters' outline is a vibrant purple (#943184) instead of a dull maroon, and their corner pixels are halfway between the outline and the fill, as A-ISM's are. The wipe's yellow is #F3E40C.

### Technical
- `src/extensions/i_ism.c`: the GOLD table and I_YELLOW.

## 0.118.0
### For players
- **I-ISM has its own wipe into the fight (new `i_ism` feature, on by default):** between the VS screen and the fight, an entry character's columns now roll into a yellow I and the STREET FIGHTER ALPHA3 logo slides in gold, where the game gave it its ISM's wipe (an A-ISM entry got A-ISM's green). The I and its yellow were measured from Dan's WIDE NATIVE mock-up, and it works in NORMAL, WIDE and WIDE NATIVE. Off in the launcher's Extensions tab (I-ISM extras) or with `--features default,-i_ism`.
- **Watch scenarios with your own entries:** `--character ENTRY1` - `ENTRY6` picks an entry box on Arcade's select, and the watch tool then plays with a copy of your own save (also `--my-save`; your save isn't changed). `tests/watch/i_ism_wipe` shows the new wipe. `--features` passes the game's features (`-i_ism` shows the original).

### Technical
- `src/core/object/screen_steps.c`: 0x08885A44 decompiled, the logo's start (the single object's step, type 0xD): its six slots from 0x08A257B8, the wipe's shapes and the logo's palette (from 0x08A25826, into palette 0x1E) by the ISM of the fighter the wipe is for (fighter 3 with BATTLE + 56 = 3, fighter 2 with BATTLE + 48, else fighter 1; X-ISM -1, A-ISM 0, V-ISM 1). Wrapped by `extensions/i_ism.c`.
- `object/shapes.c`: the quad drawing split out as `shapes_draw` (the shapes' colours are 0xRRGGBB); 0x0880E434 and 0x0880DA78 (`batch_large.c`) are wrapped by `i_ism.c`, which draws A's three columns as the I while an entry's wipe is shown. An entry is told as the VS screen's ISM label tells it: its player (+337, 0 or 1) has one in use at 0x09358528 + 0x354 n.
- `src/platform/ext_features.*`: the `i_ism` feature (FEAT_I_ISM, functions `i_ism_*`).
- Checked: parity passed for attract_mode, arcade_match, free_battle_dramatic, arcade_fight, super_finish and no_extensions (the logo's start runs in the first five); the wipe looked at with Dan's save (entry 1, I-ISM Ryu) in NORMAL and WIDE NATIVE.

## 0.117.4
### For players
- **The ending scenarios work with any character:** with CHUNLI the opponent still fought back and the round timed out (your run). Now the opponents' computer control is off from before the fight, pad 2 walks them into player 1, and ROUNDS is set to 1, so a jab or two ends it. Final Battle handles the characters whose Final Battle is two fights (CHUNLI: the Dolls, then M. Bison).
- **Watch scenarios play the same on every machine:** the game reads the date, so two runs drifted apart within seconds and a scenario written here could go differently on yours. The watch tool now gives the game a fixed date.
- The super finishes are one round too.

### Technical
- `--date SECONDS` (`src/platform/main.c`, docs/BUILDING.md): the date at frame 0, then the game's own time since, as `--replay` does. `tools/watch_scenario.py` passes 1767225600 (2026-01-01).
- `tests/watch/ending_*.txt`: `config rounds=1`; the CPU flag (fighter + 0x175 = 0), health caps and controller slots (+ 2 = 1) from the fight-number poke on; `--p2 human` and pad 2 holding left through the fight; the fight's input cleared of the original scenario's moves (a jump in ending_arcade swapped the fighters once the character pick delayed it).
- Checked: all six endings headless to the MODE MENU with RYU, CHUNLI and GUILE; super_kind_7 with CHUNLI; two runs of one scenario a minute apart give the same pictures.

## 0.117.3
### For players
- **Character names without spaces or punctuation:** `--character` takes CHUNLI, RMIKA, FEILONG, EHONDA, MBISON, THAWK, DEEJAY, EVILRYU and so on (any case). docs/TESTS.md lists all 38.

### Technical
- `tools/watch_scenario.py`: the names in `GRIDS`, `SUPERS` and `CLOSE_IN` are written without spaces or punctuation; typed ones are still matched with them taken out.

## 0.117.2
### For players
- **The super finishes are watch scenarios of their own:** `tests/watch/super_kind_1` - `super_kind_8`, one per backdrop (slanted lines both ways, vertical lines, a second set of vertical lines, speed lines, splash, burst, swirl). `--super-kind`, `--super-from` and `--super-to` are gone.
- **`--character` works in them too:** the watch tool knows each character's super motion and throws it for whoever you pick, two super finishes a match. JUNI and ZANGIEF have none yet (a normal KO).
- **`--screen NORMAL|WIDE|NATIVE` replaces `--wide`,** so plain WIDE can be watched too. **`--list`** shows every scenario with a line on each.
- **Known issue added (WIDESCREEN.md):** the endings are not fixed for WIDE NATIVE yet; they are being checked by eye with the ending scenarios.

### Technical
- `tools/watch_scenario.py`: Free Battle's select grid (7 x 6, RYU at the top left; names read off the VS screen) beside Arcade's; a scenario's `select FRAME [GRID] [NAME]` line picks the grid; `supers FROM TO` adds player 1's super every 180 frames (`SUPERS`, found by trying QCF QCF / QCB QCB / HCB HCB / charge with punch and kick for each character; `CLOSE_IN` walks in first for the short ones). Scenarios are looked up in `tests/watch` first.
- `tests/parity.py` reads `select` as text and `supers`, both ignored by parity.
- The super scenarios keep player 2's health at most 1 and the backdrop's kind (BATTLE + 43) from 3650 to 5200, as a fight starts later for characters whose data loads longer.
- Checked: super_kind_7 with every character headless: a super finish for all but JUNI and ZANGIEF; the endings unchanged. No game code changed.

## 0.117.1
### For players
- **The ending scenarios no longer depend on winning a real fight:** the opponents' computer control is switched off for the last fight, so they stand still, and your character walks up and jabs. Before, the computer could still beat a weaker character in Kumite (on your machine, Sakura) and the ending never came.

### Technical
- `tests/watch/ending_*.txt`: each opponent's computer-controlled flag (fighter + 0x175) poked to 0 through the fight; in Dramatic, Reverse Dramatic and Variable their controller slot (+ 2) to 3 as well, since they share player 1's slot and would otherwise copy its buttons. The fight's input is now right for 24 frames and two squares, every 60 frames.
- Checked: all six played headless to the MODE MENU with RYU and with Sakura, Cammy, Zangief, Guile, Zangief and Chun-Li.

## 0.117.0
### For players
- **Watch any mode's ending:** `tests/watch/` has six scenarios that play a mode to its end in a few minutes, in a window: `ending_arcade`, `ending_kumite` (STAGE 100 and 100 WINS), `ending_dramatic`, `ending_rdramatic`, `ending_variable` and `ending_final`. The menus go by at full speed, the last fight is won with a hit or two, then the ending, the credits and GAME OVER. `--character NAME` picks who plays (`--character list` shows the names). Watch-only: not parity tests.
- **watch_scenario.py opens in a window by default;** `--fullscreen` for full screen (F11 or Alt+Enter switch while it plays).
- **docs/TESTS.md starts with a step-by-step guide:** building, a quick check, the whole suite, saving the results to a file on Windows, Linux and Mac, what a pass and a failure look like, and how watching a scenario differs from the tests (a real window and the GPU, not headless).

### Technical
- `--poke F-G:ADDR<=VALUE[/SIZE]` lowers a value to VALUE (signed) only while it is above, so a KO'd fighter isn't revived the way a plain poke would (`src/platform/main.c`, docs/BUILDING.md).
- Scenario files take `select F` (the frame of the character pick, for `--character`) and `watch F` (where watching starts at normal speed); `tests/parity.py` reads and ignores both.
- `tools/watch_scenario.py`: `--fullscreen`, `--character` (the select grid at 0x08A26F60 by name; moves the cursor before the pick and shifts later inputs, pokes and frames), scenarios looked up in `tests/scenarios` then `tests/watch`, the default skip from `watch`.
- The endings use BATTLE + 20 (0x092E123C: the fight number; 9 makes the current fight the final one in Arcade, Dramatic, Variable and Final Battle; Kumite's stage count from 0) and fighter 1 + 426 (0x092E404A, Kumite's wins). Survival has no ending (it ends on a score screen), so it has none.
- Checked: each ending played headless to the MODE MENU with RYU and with another character (Chun-Li, Zangief, Guile, Sakura, Cammy; Arcade with Zangief); parity is unchanged (no game code changed).

## 0.116.0
### For players
- **More of the game decompiled:** 7 more functions, among them the pairing of a fight's two fighters (who faces whom, each player's colour), the CPU's aggression nudged at random, a chain of four objects, the camera layers set from their tables, and panels by type. Nothing plays differently.

### Technical
- `src/core/object/batch_mid11.c` (new): 7 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x088CE18C, 0x088B3A84, 0x088B3258, 0x089DE52C, 0x089DDA68, 0x088BE69C, 0x0885CC1C. Tables in docs/PSP_PROGRAM_MAP.md.
- These became ready once 0.106.0 - 0.115.0 had decompiled their callees.
- Checked: the coverage pass maps all 7 to scenarios (attract_mode, arcade_ending and mode_tour run them all); parity passed for attract_mode, arcade_ending, mode_tour, arcade_other_fighter, free_battle_team, arcade_match, option_tour, network_match, free_battle_dramatic, super_finish and stage_objects_13_sagat

## 0.115.0
### For players
- **More of the game decompiled:** 10 more functions, among them a fighter put into a throw's hold, the continue checks between rounds, the special match for character 9, the demo screen's set-up, and panels lit by mode. Nothing plays differently.

### Technical
- `src/core/object/batch_mid10.c` (new): 10 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x08817950, 0x0883436C, 0x0883311C, 0x0882659C, 0x0886ABB4, 0x08879EB4, 0x08889968, 0x08889200, 0x088B4014, 0x0889B90C. Tables in docs/PSP_PROGRAM_MAP.md.
- These became ready once 0.106.0 - 0.114.0 had decompiled their callees.
- Checked: the coverage pass maps all 10 to scenarios (arcade_ending, attract_mode and option_tour_original run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, option_tour_original, mode_tour, arcade_other_fighter, free_battle_team, arcade_match, option_tour, network_match, free_battle_dramatic, super_finish and stage_objects_13_sagat.

## 0.114.0
### For players
- **More of the game decompiled:** 8 more functions, among them a fighter's damage scaled by the move and its state, the reward count's shapes, the intro's owner by stage, and option panels by mode. Nothing plays differently.

### Technical
- `src/core/object/batch_mid9.c` (new): 8 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x089CD29C, 0x088B4B84, 0x08847CF8, 0x08855BD8, 0x088CF7A4, 0x089E0178, 0x08857F8C, 0x08871D60. Tables in docs/PSP_PROGRAM_MAP.md.
- These became ready once 0.106.0 - 0.113.0 had decompiled their callees.
- Checked: the coverage pass maps all 8 to scenarios (arcade_ending, attract_mode and mode_tour run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, arcade_other_fighter, free_battle_team, arcade_match, option_tour, network_match, free_battle_dramatic, super_finish and stage_objects_13_sagat.

## 0.113.0
### For players
- **More of the game decompiled:** 12 more functions, among them a record's timed lines, a fighter's input recorded for its team, an effect that follows a fighter's frame, counters of a screen's pieces, and particles and pieces set up. Nothing plays differently.

### Technical
- `src/core/object/batch_mid8.c` (new): 12 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x088B03C0, 0x088B0590, 0x088B0840, 0x0892ED04, 0x089CD714, 0x088B4C74, 0x088B0F28, 0x088BC944, 0x088ABD4C, 0x089DE8A4, 0x089130D4, 0x08863600. Tables in docs/PSP_PROGRAM_MAP.md.
- These became ready once 0.106.0 - 0.112.0 had decompiled their callees; div's lo / hi kept (0x088BC944).
- Checked: the coverage pass maps all 12 to scenarios (attract_mode and arcade_ending run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, arcade_other_fighter, free_battle_team, arcade_match, option_tour, network_match, free_battle_dramatic, super_finish and stage_objects_13_sagat.

## 0.112.0
### For players
- **More of the game decompiled:** 16 more functions, among them the second list of objects run each frame, the CPU's first script picked at random, a fighter's pad byte for its team, and particles and panels set up. Nothing plays differently.

### Technical
- `src/core/object/batch_mid7.c` (new): 16 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x08846B58, 0x089D32D4, 0x088764A8, 0x088B4618, 0x088B47B8, 0x088B3E84, 0x088726EC, 0x088377A8, 0x088B0AA8, 0x088B0DE4, 0x088B2544, 0x088B4174, 0x088EAD20, 0x0888AE14, 0x0887BC44, 0x0890EC3C. Tables in docs/PSP_PROGRAM_MAP.md.
- These became ready once 0.106.0 - 0.111.0 had decompiled their callees.
- Checked: the coverage pass maps all 16 to scenarios (attract_mode, arcade_ending and mode_tour run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, arcade_other_fighter, free_battle_team, arcade_match, option_tour, network_match, free_battle_dramatic, super_finish and stage_objects_13_sagat.

## 0.111.0
### For players
- **More of the game decompiled:** 19 more functions, among them the game's random numbers, the fighters' routine tables for a fight, the score for a hit, the CPU's script commands that set its state, a choice on the select screen, and objects' colours from the palette. Nothing plays differently.

### Technical
- `src/core/object/batch_mid6.c` (new): 19 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x08820BE0, 0x088288F0, 0x088782C8, 0x088783B0, 0x08871CA4, 0x088734B4, 0x08887D54, 0x088A44B8, 0x088AA2BC, 0x088BCFC0, 0x088569F0, 0x08892438, 0x088B544C, 0x0896A424, 0x089DE194, 0x089DEA64, 0x0880D3B0, 0x088AA184, 0x08821AA8. Tables in docs/PSP_PROGRAM_MAP.md.
- 0x08820BE0 is the Mersenne twister's tempering (the twist 0x08820A68 was already decompiled), one of the busiest functions left (~38,000 calls in the profile).
- Checked: the coverage pass maps all 19 to scenarios (attract_mode, arcade_ending, arcade_other_fighter and free_battle_team run them all); since 0x08820BE0 runs nearly everywhere, parity ran wider: arcade_fight, boot_to_select, attract_mode, arcade_ending, arcade_other_fighter, free_battle_team, mode_tour, arcade_match, option_tour, network_match, free_battle_dramatic, super_finish and stage_objects_13_sagat all passed.

## 0.110.0
### For players
- **More of the game decompiled:** 19 more functions, among them the run of the first object list, objects made from a description, a fighter's input copied to its team mates, three press counters at once, a file loaded and waited for, and screen objects' set-ups. Nothing plays differently.

### Technical
- `src/core/object/batch_mid5.c` (new): 19 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x08878B88, 0x088728B0, 0x08869AC8, 0x088BC6A4, 0x089E3364, 0x08809934, 0x08821384, 0x08846BBC, 0x0887E7AC, 0x088B14D8, 0x088B4230, 0x088B4DD4, 0x08837854, 0x0884A0B4, 0x088814A0, 0x088BD99C, 0x089D9C04, 0x088230F4, 0x088B0D08. Tables in docs/PSP_PROGRAM_MAP.md.
- 0x089E3364's switch read from its table at 0x08A01DE8; mult's lo / hi kept (0x08821384).
- Checked: the coverage pass maps all 19 to scenarios (arcade_ending, attract_mode, mode_tour and arcade_other_fighter run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, arcade_other_fighter, free_battle_team, arcade_match and option_tour.

## 0.109.0
### For players
- **More of the game decompiled:** 23 more functions, among them the stage picked at random for a fight, a fighter's first state, a throw's range check, numbers drawn as pictures, and screen panels and their companions. Nothing plays differently.

### Technical
- `src/core/object/batch_mid4.c` (new): 23 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x088AAC80, 0x088ABB18, 0x088B5AA0, 0x088BCA0C, 0x088576EC, 0x088BCB9C, 0x08855CB0, 0x0885777C, 0x0888AB48, 0x0888ABDC, 0x088AA398, 0x088AAD44, 0x088B1078, 0x088B2204, 0x088B2298, 0x088BC868, 0x088BD1D4, 0x088BE4E0, 0x0892B31C, 0x088CF598, 0x08871E40, 0x0887B9EC, 0x088BE178. Tables in docs/PSP_PROGRAM_MAP.md.
- 0x088576EC keeps div / divu's lo / hi as the original leaves them.
- Checked: the coverage pass maps all 23 to scenarios (attract_mode, arcade_ending and mode_tour run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, arcade_match and option_tour, with 0.107.0 - 0.109.0 built and checked together (each batch's functions are independent of the later ones).

## 0.108.0
### For players
- **More of the game decompiled:** 25 more functions, among them the CPU's script commands that test its opponent, the fighters' press counters, the intro's pieces coming in, the particle field's start, and screen panels flashing. Nothing plays differently.

### Technical
- `src/core/object/batch_mid3.c` (new): 25 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x08877B58, 0x088781C4, 0x08878F40, 0x088793A8, 0x08834558, 0x08834430, 0x08855470, 0x08856C60, 0x088572E4, 0x088AADD8, 0x088CFB7C, 0x089CF0A4, 0x08863748, 0x088637CC, 0x088CE97C, 0x08855774, 0x0887D738, 0x0889C04C, 0x088AB150, 0x088AC210, 0x088B5334, 0x088BD268, 0x088CEA34, 0x088CF880, 0x088D06B0. Tables in docs/PSP_PROGRAM_MAP.md.
- mult's lo / hi kept for the side record (0x088D06B0).
- Checked: the coverage pass maps all 25 to scenarios (attract_mode, arcade_ending and mode_tour run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, arcade_match and option_tour, with 0.107.0 - 0.109.0 built and checked together (each batch's functions are independent of the later ones).

## 0.107.0
### For players
- **More of the game decompiled:** 34 more functions, among them the reset of objects and tables before a fight, the CPU script's opening for a fighter, fighters kept on screen by their routine, the VS screen's lists, and screen objects' places, counters, shapes and texts. Nothing plays differently.

### Technical
- `src/core/object/batch_mid2.c` (new): 34 more of the ready functions of 25 - 42 instructions (`ready.py 25 60`): 0x088B4F70, 0x088BBFA0, 0x088BDB2C, 0x08822144, 0x088369C8, 0x0883A6E0, 0x088558C0, 0x08856DA4, 0x08857CFC, 0x08881644, 0x088B0C94, 0x088BC070, 0x088BC740, 0x088CED2C, 0x088CFBFC, 0x088D0738, 0x089DEBE8, 0x0880D5B4, 0x088557FC, 0x08878D30, 0x0887B418, 0x0885F050, 0x0887D7F8, 0x0892EE70, 0x089DE978, 0x0887BBC8, 0x088A377C, 0x088AB0A4, 0x088B265C, 0x088B4498, 0x088B54FC, 0x088BCCF4, 0x088CEE04, 0x089D3174. Tables in docs/PSP_PROGRAM_MAP.md.
- mult's lo / hi kept for the side records (0x088D0738).
- Checked: the coverage pass maps all 34 to scenarios (attract_mode, arcade_ending, mode_tour and free_battle_team run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle_team, arcade_other_fighter, arcade_match and option_tour, with 0.107.0 - 0.109.0 built and checked together (each batch's functions are independent of the later ones).

## 0.106.0
### For players
- **More of the game decompiled:** 40 more functions, among them the CPU's script commands that test its level, fighters' input records and press counters, the reset of the two side records when a fight starts, and many screen objects' counters, trails and set-ups. Nothing plays differently.

### Technical
- `src/core/object/batch_mid.c` (new): 40 of the ready functions of 25 - 28 instructions (`ready.py 25 60`): 0x08848050, 0x08856AA0, 0x08878ACC, 0x08887CBC, 0x088B4514, 0x088CF908, 0x088D42F0, 0x08998214, 0x089D99E8, 0x089DFC40, 0x089E044C, 0x088237DC, 0x08837950, 0x088B08F8, 0x088B3040, 0x088B30A8, 0x088BBDFC, 0x088BC4B8, 0x088BCC8C, 0x088BD8B0, 0x088CF73C, 0x089DDB68, 0x08847FE4, 0x0886B468, 0x088768F0, 0x088A2660, 0x088AA9BC, 0x088B4FD4, 0x088BC7FC, 0x088CE120, 0x0882BD04, 0x088344E8, 0x088636D8, 0x08869B70, 0x08877FBC, 0x088815D4, 0x088A904C, 0x088AE240, 0x088B29C0, 0x088B4EBC. Tables in docs/PSP_PROGRAM_MAP.md.
- 0x089E044C's switch read from its table at 0x08A01D70 (0 and 15, 2 and 10, the rest); mult's and divu's lo / hi kept (0x08848050, 0x088B4EBC).
- 0x088B4514 (the trail) first failed attract_mode at frame 5894: a branch's delay slot sets the register the empty-slot mark then uses (the slot two on, not +72's). Found by bisecting with `--reference-only`.
- Checked: the coverage pass maps all 40 to scenarios (attract_mode, arcade_ending, mode_tour, arcade_other_fighter and free_battle_team run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, arcade_other_fighter, free_battle_team, arcade_match and option_tour.

## 0.105.0
### For players
- **More of the game decompiled:** 18 more functions, among them drawing the four fighters, how much damage a guard takes off and when a fighter guards, a fighter's reset for each round, name entry, and the fighters' labels before a fight. Nothing plays differently.

### Technical
- `src/core/object/batch_large2.c` (new): the 6 small functions that became ready after 0.104.0 (0x088B0960, 0x088B48C4, 0x088BC044, 0x0887684C, 0x0880BA48, 0x088813EC) and 12 of the larger ready ones (0x088B5578, 0x088AED5C, 0x088BDBB8, 0x0887DD64, 0x0885ECE8, 0x088AE5A8, 0x0889229C, 0x088980F4, 0x08871ED0, 0x0886731C, 0x08897F34, 0x088B56E4). Left for later: 0x088386B0 (recursive, a dozen registers) and 0x0880E9E0 (allocates sprite cells and waits a frame when none are free).
- 0x088AED5C's switch read from its table at 0x089FF750 (types 0 - 3 and 8, 4 - 6 and 9, 7).
- Checked: the coverage pass maps all 18 to scenarios (attract_mode and arcade_ending run them all); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, arcade_other_fighter, arcade_match, free_battle and stage_objects_10_guy.

## 0.104.0
### For players
- **More of the game decompiled:** 20 larger functions, among them drawing every object with its parts (one of the busiest functions in the game), hit boxes meeting, the fighters pushed apart, a fighter's walk, and the attract mode's and menus' set-ups. Nothing plays differently.

### Technical
- `src/core/object/batch_large.c` (new): 20 of the ready functions of 61 - 100 instructions (`ready.py 61 400`): 0x0880BA94 (an object drawn with its parts, ~217,000 calls in the profile), 0x0880DA78 (the fading shape, translated beside `shapes.c` until now), 0x08821600, 0x08822D2C, 0x08856B38, 0x088627D0, 0x08862FF0, 0x08863E1C, 0x08873728, 0x08873BF0, 0x088AF9DC, 0x088B2A5C, 0x088B42D0, 0x088B520C, 0x088BD334, 0x088BE210, 0x088CF388, 0x088D0354, 0x089DFA54, 0x089DFED4. Tables in docs/PSP_PROGRAM_MAP.md.
- 0x089DFED4's first object takes the caller's s0 as its + 88, as the original does.
- Checked: the coverage pass maps all 20 to scenarios (attract_mode, arcade_ending, mode_tour and arcade_other_fighter run them all; 0x0880BA94 runs in every one of the 67 scenarios the pass covers, all but the three `wide_*` ones); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, arcade_other_fighter, arcade_match, free_battle_team, option_tour, save_load and stage_objects_05_akuma_2.

## 0.103.0
### For players
- **More of the game decompiled:** 41 more of its functions are now hand-written C, among them the CPU's script frame, a fighter's routine by human or CPU, steps through the screens' tables, and objects' places, bounces and counters. Nothing plays differently.

### Technical
- `src/core/object/batch_steps.c` (new): 41 functions of 11 - 24 instructions, all the ready ones (every callee decompiled) in the wider profile: the step tables 0x08A16DA8, 0x08A16F14, 0x08A24B5C, 0x08A36F24 / 6F40 (with the bottom text), 0x08A3AEF8 / AFC0 (or the object freed), 0x08AB76D8 / 76BC (then the object lists and the frame's end) and 0x08AB7A28; fighters' 0x088773E8, 0x0885EACC, 0x0887A2A4, 0x0887A0B8, 0x08876894, 0x08987118, 0x088BE788; and 26 objects' and records' steps. Tables in docs/PSP_PROGRAM_MAP.md.
- Registers a callee could read are set as the original leaves them (the arguments, and a1 - a3 / t0 at calls through tables); s0 / s1 as the original sets them around calls; mult's lo / hi kept (0x088CEABC).
- Checked: a coverage pass over every scenario (decomp report, renderer lazy) maps each of the 41 to the scenarios that run it (all reached; attract_mode, arcade_ending and mode_tour between them run all 41); parity passed for arcade_fight, boot_to_select, attract_mode, arcade_ending, mode_tour, free_battle, arcade_other_fighter and select_choices.

## 0.102.5
### Release summary
- **More of the game is decompiled:** 13.1% of it is now hand-written C, up from 6.3% in v0.65.1 (1,758 of 14,881 functions), each one checked frame by frame against the original.
- **WIDE NATIVE widescreen is built in and on by default:** the game's own 16:9 mode, now part of the decompiled code (no patch downloaded). Menus, select and VS screens, fights and their HUD, the attract mode and endings fill the wide screen, and the fights play exactly as in 4:3. Stage Extensions and an art pack for painting the stages' edges are there to try (experimental).
- **A new launcher layout:** tabs across the top with small pictures, an About tab, and an Inputs tab where each of four players gets the keyboard, a controller or both (player 1 on the keyboard to start, so input mappers only get what you choose). **Configure** sets every key and button, and **Test** lights up each button as you press it.
- **Smoother on the GPU:** the renderer sends its draws in batches, about seven times fewer calls a frame in a fight.
- **Reporting a problem** from the launcher fills in an issue on GitLab, GitHub or Gitea, with your logs gathered in one zip.
- **Smaller additions:** SELECT + START goes back to the MODE MENU; EX. SETTING's PRIORITY rows say PLAYER or COM; a simpler Build / Run tab.

### For players
- **Docs:** the README points to **Report a bug** on the launcher's About tab; DISPLAY.md lists SCREEN SIZE (default WIDE NATIVE); WIDESCREEN.md says WIDE NATIVE is the default.

### Technical
- `tools/release_notes.py`: a release's own section can have a `### Release summary`; then the release notes are that summary and a link to CHANGELOG.md, instead of every version's bullets since the last release (this release gathers 88 versions since v0.65.1). Without one, unchanged.
- Release check: the full test suite (77 tests) passed on the maintainer's PC on 0.101.0 (2026-11-20); 0.102.x changed only the launcher and docs. The launcher screenshots retaken on Windows (5b6e494); `tools/screenshots.py --check` passes.

## 0.102.4
### For players
- **Launcher, Inputs > Configure:** **Close** now sits below a line with space above it, away from the **Default All** / **Unset All** buttons, so Unset All isn't pressed by mistake.

### Technical
- `configure_window()`: a gap (`em * 1.2` and the item spacing) with a `Separator` between the Default / Unset All row and Close; the window's height and the table's footer allow for it.

## 0.102.3
### For players
- **Launcher, Inputs > Configure:** the table no longer jumps while you test. The pad icon used to be taller than a row, so a row grew while its button was held and everything under it moved; and the hint beside **Test** wrapped to a second line during a test, moving the whole table. Both now keep their size.
- No more red "MESSAGE FROM DEAR IMGUI" box on the Circle row: the key **X** and the unset **X** beside it no longer clash.

### Technical
- `configure_window()`: the icon column is a fixed `Dummy` the height of a row, the icon painted into it with `AddImage` (whole multiples of its pixels, no taller than a row), never laid out; the Test hint is one line in both states. The unset button is `X##unset` and each binding button `<label>###bind`, so a key or button named like another control has its own ID (Dear ImGui's ID-conflict warning, `ConfigDebugHighlightIdConflicts`).
- Checked: a scratch build faking held buttons on every other row; the table's rows identical to the idle picture, pixel for pixel. Built on Linux, no warnings.

## 0.102.2
### For players
- **Launcher, Inputs > Configure:** two headings, **Test input** (with **Test**) and **Configuration** (the buttons). During a test the player's icon lights in a column of its own, the same place on every row, beside the button's name (now right-aligned); the key or controller button that is pressing it turns orange, its cell too.
- **Default All** and **Unset All** under each column: keys under Keyboard, controller buttons under Controller. (Default keys / Default buttons are gone.)
- **Dependencies, Consent:** a new heading at the bottom says what you have agreed to (or that nothing is agreed yet, and which button at the top does it), and holds the FILTER shaders and librashader buttons, each its own agreement. The agree button stays at the top.
- **The console** is in a frame of its own with a **Console** heading, like the tabs' page. The bar between them is thicker and orange (brighter while you drag it).
- **About:** "A3MX - Launcher" in bold; the line "A decompilation of the PSP game..." is gone. Hover over the A3MX picture to see the version at a glance.
- **Hover text everywhere:** every button, link, box and tab now says in a line what it does (the tabs, Open / Browse on Paths, the downloads' and librashader's windows, the report window, the extra options, Close both / Cancel, and the rest).

### Technical
- `launcher.cpp` `configure_window()`: four columns (icon, name right-aligned, Keyboard, Controller); `TableSetBgColor(CellBg)` and the button in `ImGuiCol_CheckMark` (with `DisabledAlpha` 1 so it shows while the cells are disabled during the test) for the side that is down (`button_down` bit 1 keys, 2 controller); the column positions are kept from the first row so the Default All / Unset All pairs line up under them; Close on its own row. Sized for the two headings and the extra row.
- `bold`: a bold system font (segoeuib.ttf, Arial Bold, DejaVuSans-Bold, LiberationSans-Bold), else the title drawn twice a pixel apart. `TAB_TIPS` for the tabs; tooltips added to ~30 controls (`SetItemTooltip`, shown on hover and while disabled). Dear ImGui draws its own controls, so screen readers can't read them: the hover text is for people, not assistive software.
- `deps_tab`: the FILTER extras and the consent line moved under `SeparatorText("Consent")`, shown on every check.
- The console: `BeginChild("console", Borders)` with `SeparatorText("Console")` around the log; the split bar 9 px, drawn 3 px in `CheckMark` at 60 % (100 % on hover or drag).
- Checked: the launcher built on Linux with no warnings; Configure, About, Dependencies (Consent, with a taller window) and the console looked at in screenshots. The orange key highlight needs a real key press: not seen here.

## 0.102.1
### For players
- **Launcher, Inputs > Configure:** while **Test** runs, the keys are only the player's: the arrows, Enter, Space and Esc no longer move around, press buttons or close the window (stop the test with the mouse). The window now opens near the top and tall enough to show every button without scrolling.
- **Launcher, a tidier top:** the version has moved from the top right to the **About** tab, so the picture and tabs sit closer together. Each page's grey title is gone; Dependencies, Inputs, Extensions and Build / Run each start with a heading instead, and Build / Run's **Game** section is now called **Run**.
- **About:** "A3MX - Launcher" with the version under it; **Report a bug** and **Request a feature** are links, each on its own line (the bug icon is gone).
- **Inputs:** the text under Current now says what the numbers are: the players the game will have, as the MODE MENU shows them, a controller counting only if it is still connected when the game starts.

### Technical
- `launcher.cpp`: while `ctl_test`, the event loop keeps key-down and text events from ImGui (key-ups still go, so no key stays held); Esc doesn't close Configure during a test. `configure_window()` sized from the rows (`CB_COUNT` + header, Test, the bottom buttons), placed `em * 0.75` from the top, clamped to the launcher's height. `header()` without the version line; the page's title and separator removed from `frame()`; `SeparatorText` at the top of `deps_tab`, `inputs_tab`, `extensions_tab`, `run_tab`. `draw_bug` and `bug_dark` removed (icons.cpp / .h).
- Checked: the launcher built on Linux (no warnings); every tab and Configure looked at (light and dark). The screenshots are still to be retaken on Windows.

## 0.102.0
### For players
- **Launcher, tabs across the top:** the tabs now run along the top beside the A3MX picture, each with a small pixel picture over its name (a folder for Paths, chain links for Dependencies, a controller for Inputs, a tick for Extensions, a disc for Build / Run, an i for About). The chosen tab's picture and underline are orange. The version is in the top right corner.
- **About is a tab** (was a button and a window): the project's pages, the **bug** icon and **Report a bug**, **Request a feature** and the licences are all there.
- **Inputs, Configure:** a player's keys and controller buttons, **Default keys** / **Default buttons** and **Test** are now in their own window, opened with **Configure** under **Controller**. It can be resized; its size is kept until the launcher closes, not saved.

### Technical
- `launcher.cpp`: `sidebar()` replaced by `header()` (picture, tabs as `Selectable`s with the picture and name drawn over them, version top right; the picture narrows when the tabs need the room); `T_ABOUT` / `--tab about`; `about_window()` became `about_tab()`, `report_window()` is called from `frame()`; `--show about` now opens the tab. `configure_window()`: a `BeginPopupModal` with `ImGuiWindowFlags_NoSavedSettings` and `ImGuiCond_FirstUseEver` size (kept for the session only); Esc closes it unless a key is being waited for; closing stops Test. `--show configure` (with `--tab inputs`) opens it for screenshots.
- `icons.cpp`: `draw_tab_icon` (six 13-pixel pictures, whole-pixel squares), `tab_icon_pixel`.
- Screenshots: `launcher-inputs-configure` and `launcher-about` added to `tools/data/screenshots.json` (linked from BUILDING.md); `docs/images/a3mx_sm.png` (README's) listed as artwork. The launcher's screenshots are to be retaken on Windows (`python tools/screenshots.py`): until then `--check` reports them out of date and the two new ones missing.
- Docs: BUILDING.md (the launcher's parts, the About row), INPUTS.md (Configure), REPORTING_ISSUES.md (the bug is on the About tab).
- Checked: the launcher built on Linux (clang, SDL3 3.4.16 without X11 / Wayland), every tab and the Configure window looked at in screenshots, light and dark. Not built or run on Windows here.

## 0.101.0
### For players
- **GPU renderer:** the game's draws are now sent to the graphics card in batches. In a fight the PSP's ~750 draws a frame go out as about 100, so far less time goes on the driver's overhead for each one. The picture is unchanged.
- The bug report's `last_run.txt` (and `--perf-log`) now say how many draws a frame the game made and how many the GPU renderer sent them in.

### Technical
- `platform/ge_gl.c`: a draw's triangles join the open batch while its render target, scissor, texture and sampling, shader settings, blending and colour mask (`DrawState`) match the batch's; otherwise the batch is drawn first (one `glDrawArrays`). The batch is also drawn before a texture upload or delete (`upload_rows`, `big_free`), presenting, `ge_gl_read`, `ge_gl_finish` and the frame's end. With one batch open, render-to-texture always sees every earlier draw. Per-draw uniform and state calls are gone with it.
- `platform/perf.c`: `perf_count_draws`; CSV columns `draws`, `draw_calls`; `draws=` / `draw_calls=` in `last_run.txt`; the summary line adds "N draws in M draw calls a frame".
- **The GPU renderer has a test (concern C15):** `tests/gl_test.py` runs a scenario with the software renderer and the GPU renderer at scales 1 and 2 (headless EGL, llvmpipe is enough) in NORMAL or WIDE NATIVE. Every frame's memory and fighters must match the software run's, and every 30th frame's picture must match it within a tolerance (4 x 4 averages, 32 a channel, at most 0.75% of squares; measured worst 0.05% at scale 1, 0.39% at scale 2). ctest `gl_renderer_normal` and `gl_renderer_wide` (label `gl`, `arcade_fight`, ~6 min each on 2 cores) exist only in a build with `-DA3MX_EGL=ON`.
- Checked: `tools/compare_gl_frames.py` old against new, `arcade_fight` every 4th frame: all 1,500 identical, game state the same. `arcade_fight` in a fight (llvmpipe, scale 1): 758 draws in 104 calls a frame; the render part's CPU time 7.3 → 2.7 ms (llvmpipe's own drawing moves to the present, so its frame totals say nothing about a real GPU). `gl_renderer_normal`, `gl_renderer_wide` pass; `attract_mode` in WIDE NATIVE at scale 2 too (12,000 frames, worst 0.07%).
- **WIDE NATIVE's margins through OpenGL** (`ge_soft.c` `wide_margins`, unchecked until now): the same as the software renderer's in `arcade_fight` (VS screen, wipe, ROUND band, fight) and the whole attract sequence. The ROUND band reaches the left edge with both.

## 0.100.3
### For players
- **WIDE NATIVE, score ranking:** on the A-ISM (green) and V-ISM (blue) rankings the see-through box behind each fighter's face now moves with the face, as on the X-ISM ranking since 0.100.2.

### Technical
- `extensions/widescreen.c` `widescreen_plain_adjust`: the box behind a ranking row's profile is a plain rectangle 96 wide of type 1 (X-ISM), 2 (A-ISM) or 3 (V-ISM); 0.100.2 matched only type 1.
- Checked: parity (memory hashes, renderer lazy) attract_mode; by eye: A-ISM list and first place (frames 11100, 11300), V-ISM (16800, 17000), 4:3 against WIDE NATIVE.

## 0.100.2
### For players
- **WIDE NATIVE, score ranking (attract mode):** on each score bar the place ("1st", "20th") and the fighter's profile now sit at the bar's ends, as far from them as on the 4:3 screen; the score moves a little right so the gaps between place, name, score and profile come out nearly even.

### Technical
- `extensions/widescreen.c`: `RANK_SHIFT` { -48, 0, 12, 48 } px (place, name, score, profile). The text sprite (kind 35 type 10, first place 11; drawer 6) and its shadow (kind 34 type 4) move by piece, grouped by the piece's x (place <= -112, name < -40, score) through the new `widescreen_piece_shift` (`core/object/sprite_drawers.c` `draw_pieces_from`). The profile: the face (kind 35 type 1, `widescreen_edge_shift`), the name under it (kind 34 type 5, linked, the new `widescreen_linked_shift`, added to the parent's in `core/object/sprite.c`) and the translucent box behind (plain rectangle type 1, 96 wide, `widescreen_plain_adjust`). Stand-ins in `platform/extensions_off.c`.
- Measured (screen px, 4:3 → WIDE NATIVE): bar end to place 10 → 10; place / name / score / profile gaps 14 / 47 / 23 → 62 / 59 / 59 (first place), 14 / 50 / 14 → 62 / 62 / 50 (other rows).
- Checked: parity (memory hashes, renderer lazy) attract_mode; wide_fight WIDE NATIVE off / on; by eye: the ranking's list and first place, slide-in and slide-out (frames 4400 - 5600).

## 0.100.1
### For players
- **Inputs:** the launcher's Inputs tab now saves to `configs/inputs.cfg` (was `controllers.cfg`). An old `controllers.cfg` is no longer read: set your players up again in the Inputs tab (a new setup starts with player 1 on the keyboard and players 2 to 4 on None). You can delete the old file.

### Technical
- `controllers.cfg` renamed `inputs.cfg` in the launcher (`controls_path`, the bug report's zip, the Paths tab text), the game (`host_sdl.c` `byod_load`), `platform/controls.h` and the docs (INPUTS.md, BUILDING.md, REPORTING_ISSUES.md). No fallback to the old name (no compatibility shims before 1.0). The launcher's summary line says "inputs default" when there is no file.
- Checked: g++ syntax check of `launcher.cpp`; `host_sdl.c` not compiled here (a rename of a string only). Parity unaffected: the tests read no inputs file (`--save-dir`).

## 0.100.0
The WIDE NATIVE presentation work of 0.99.x is finished. From here the minor version goes up until the decompilation is complete.

### For players
- **Launcher, Inputs tab (was Controllers):** a new setup now has **player 1 on the keyboard and players 2 to 4 set to None**. No controller arrangement is assumed any more, so input mappers and overlays (reWASD, Steam Input) only get what you set up yourself (issue #20). An existing `controllers.cfg` keeps what it says.
- **Current** (was "Now:") is at the top of the tab with the larger bubbles; under the new **Configuration** heading the chosen player's **Pad icon** comes first, small, with no text beside it. A player set to None shows a greyed-out **0** bubble.
- Changing a player to Controller or Keyboard/Controller gives it the usual buttons to start from.
- The unset button is now an orange **X** in white, like the radio buttons.
- **Default keys** no longer says two players can't share a key: they can, and nothing stops it.

### Technical
- `platform/controls.h` `controls_defaults`: player 1 `CT_KEYBOARD` (usual keys, usual pad buttons kept for later), players 2 - 4 `CT_NONE`; the game's no-file log line in `host_sdl.c` to match. Runs with `--save-dir` (the tests) read no file and are unchanged.
- `platform/padicon_art.h`: a light grey bubble with a 0, `PADICON_NONE` (index 4), drawn only by the launcher; the game's pad icons still use 0 - 3.
- `launcher.cpp`: tab renamed Inputs (`--tab inputs`; `--tab controllers` removed); `bubble[5]`; the control type combo fills `CONTROL_DEFAULT_PAD` for a controller type with no buttons; the unset button styled from `ImGuiCol_CheckMark`.
- Renamed to match the tab, with nothing kept under the old names: `T_INPUTS` / `inputs_tab`, docs/CONTROLLERS.md → docs/INPUTS.md, the screenshot `launcher-controllers` → `launcher-inputs` (docs/images/launcher-inputs.png); BUILDING.md updated.
- Checked: g++ syntax check of `launcher.cpp`; the bubbles drawn from `padicon_art.h` by eye. Not run here: a launcher build, the screenshot retake (`python tools/screenshots.py launcher-inputs`), parity (no game logic changed).

## 0.99.37
### For players
- **WIDE NATIVE, GUILE's stage:** no more pale, broken column at the left edge as the train's strips go by: the train carries on to the screen's left edge. (The black block at the bottom left, below the floor, is still there: left for later.)

### Technical
- `stage/tiles.c` + `stage/background.c`: GUILE's strips layer (0x0881B268 kind 0x90, three 16-column strips picked by the table 0x08A08BDD) starts 3 tiles further left in WIDE NATIVE; left of the first strip's column 0 those tiles were read from the words before the strip (garbage). They now come from the end of the strip before it in the table (`stage_strip_before`, set by 0x0881C354 while it draws).
- Not changed: GUILE's floor (kind 0xC0) has no tiles left of the 4:3 picture in its bottom rows (black, hidden by the super bar's over-long end until 0.99.35); the maintainer will come back to it.
- Checked: parity (memory hashes, renderer lazy) stage_objects_31_guile, arcade_fight, attract_mode; wide_fight and wide_left_wall WIDE NATIVE off / on; by eye over GUILE's fight (frames 4700 - 5600).

## 0.99.36
### For players
- **WIDE NATIVE, rival dialogue:** the lines before a rival or final fight are centred as in WIDE (each line's middle where WIDE shows it), instead of being pushed out toward their speaker's portrait.

### Technical
- `object/text_boxes.c` (already decompiled): in a fight's dialogue each line's shift is worked out from its own length: its middle at 1.25 times its place in the 4:3 picture, as WIDE draws it (`line_shift`); the 64-unit push toward the portrait (`widescreen_text_shift`) is now only the test for "a dialogue line".
- Checked: parity (memory hashes, renderer lazy) arcade_rival_dialogue, attract_mode; wide_fight WIDE NATIVE off / on; by eye against WIDE, frames 3800 - 4250 of arcade_rival_dialogue, both halves of the screen.

## 0.99.35
### For players
- **WIDE NATIVE, fights:** the super / ISM bars at the bottom no longer stick out past the line of the health bars: their ends, longer than the 4:3 screen and hidden by its sides there, are cut off at the 4:3 sides, so the HUD lines up as on the 4:3 screen.
- **OPTION MODE > SCREEN SETTING:** DEFAULT now sets SCREEN SIZE to WIDE NATIVE (as a new save starts).

### Technical
- Decompiled the fight's HUD: 0x0880DC08, 0x0880DC88, 0x0880DE2C, 0x0880DF98, 0x0880DFC8 (the parts 0x0880DB78 calls), 0x0880E038 (an element as a picture) and 0x08810B74 (an element as a shaded rectangle) into `object/hud.c`. Parity holds in arcade_fight (also with the software renderer, pictures included), arcade_rival_dialogue, attract_mode, option_tour, option_tour_original, screen_setting.
- WIDE NATIVE: the HUD's pictures are cut at the 4:3 sides by a new x clip in `object/sprite_grid.c` (`sprite_grid_clip_x`, texels cut with them); its shaded rectangles in `hud.c`, their corner colours mixed at the cut.
- `extensions/screensetting.c`: DEFAULT also calls `widescreen_set(2)`.
- Checked: wide_fight WIDE NATIVE off / on; by eye: the fight HUD in WIDE NATIVE (frames 4200, 4500), SCREEN SETTING's DEFAULT from NORMAL.

## 0.99.34
### For players
- **WIDE NATIVE, map screen:** where the beam to the next country runs off the side of the screen (England, Italy, Hong Kong, Thailand and others in those directions), only its moving noise carries on to the edge, at its own size. Before, the end of the beam was a blown-up copy that showed parts of the wings' picture enlarged.

### Technical
- `object/sprite_drawers.c` `wide_beam`: no scaled copies. For a beam picture (kind 19 type 2, anchor 3; pictures 44, 46, 50, 52 and their flips) whose far end is already past the 4:3 side (16 - 32 px into a margin), the rest of the margin gets a picture made on the stack: cells of the far-end column (inner ones, attribute bit 0x20 clear, not the two rows nearest the wing side), one column further out and one row more on the side it widens to.
- `object/sprite_grid.c` `sprite_grid_wedge`: those cells drawn in 2-px slices cut to the wedge (the level of the point and the slanted edge, 0.513 screen px a px, measured on the pictures; 44 / 50 between them, 46 / 52 beyond the slanted one), texels 1:1.
- Checked: parity (memory hashes, renderer lazy) wide_fight (WIDE NATIVE off / on), arcade_fight, attract_mode; by eye: pictures 42 - 52 forced at the map's point (a test-only override, not kept), both sides.

## 0.99.33
### For players
- **WIDE NATIVE, attract mode:** on the score ranking's first place, the see-through box behind the portrait reaches under the coloured panels at the RANKING columns again, as on the 4:3 screen, instead of stopping short with a black gap at each side.

### Technical
- `widescreen_plain_adjust`: the score ranking (GAME + 0 = 4), the plain rectangle of type 0, 288 wide (translucent white, x 54 - 342): 48 out each side. The coloured panels are part of the RANKING column sprites (kind 35 types 3, 4), moved 48 out since 0.99.24, and covered the box's ends on the 4:3 screen.
- Checked: parity (memory hashes, renderer lazy) attract_mode; wide_fight WIDE NATIVE off / on; by eye: the first place 5360 - 5680.

## 0.99.32
### For players
- **WIDE NATIVE, attract mode:** on the score ranking, the score bars are longer at both ends (in their own end colours, the stepped gradient as drawn), so the ladder meets the RANKING columns at the screen's sides as it does on the 4:3 screen, for every ISM colour. The ALPHA letter tiles before the title have no black side columns once they have come in: the grid carries on round to both edges.

### Technical
- `object/sprite_grid.c` `sprite_grid_bar_ends`: the first cell (left cap) moved left, the last (right cap) right, the gaps filled with the second cell's first texel column and the next-to-last cell's last, stretched. Set by drawer 3 (`object/sprite_drawers.c`) from `widescreen_bar_ends` (GAME + 0 = 4, kind 35 type 9: 48).
- Drawer 1: `widescreen_column_copies` (GAME + 0 = 5, kind 125 type 9, ten columns of letter tiles): once the leftmost column is within two spacings of the left side, the last two columns are drawn again before the first and the first two after the last, at the spacing of the end they join. The first attract cycle's scattered tiles are unchanged (pixel-identical).
- Stand-ins for both in `platform/extensions_off.c`.
- Checked: parity (memory hashes, renderer lazy) attract_mode, arcade_fight; wide_fight WIDE NATIVE off / on; by eye: the ranking in X-, A- and V-ISM colours, the ALPHA tiles 11558 - 11576.

## 0.99.31
### For players
- **WIDE NATIVE, attract mode:** the scene that goes from Ryu under the clouds up to M. Bison fills the screen: the clouds, the red behind M. Bison, M. Bison and the eagle above him are drawn larger (1.25 times, as Akuma's screens are), instead of the black sides 0.99.29 put back. Ryu stays his own size.

### Technical
- `stage/tiles.c`: tiles of a grid with `scene_oversize` are drawn 1.25 times over-sized about (192, 120), edges on whole pixels (`oversize()`), for the attract mode's kind 5 backdrop at v scroll under 768 (frames 1580 - 1607, 7403 - 7430, 13117 - 13144, 18891 - 18918 of attract_mode) and the 16-pixel layer of kind 3 (the clouds' and M. Bison's; the attract mode has kind 3 only there). Ryu's close-up (kind 4) is left alone. `stage_scene_oversized()`: either was drawn this frame or the last.
- `object/sprite_grid.c` 0x08811BCC: while `stage_scene_oversized()`, the list's first picture (the eagle) is drawn with the same scale; Ryu's hair and headband, the list's other pictures, are not.
- Reviewed by the maintainer on a branch first. Checked: parity (memory hashes, renderer lazy) attract_mode; wide_fight WIDE NATIVE off / on; by eye: the scene in all four attract cycles, the flames before M. Bison and the screen after the scene.

## 0.99.30
### For players
- **WIDE NATIVE, attract mode:** on the black screens with the scrolling names (CHUN-LI, CHARLIE, DHALSIM, ZANGIEF) and the fighters' shadows, the names and shadows now reach the left edge of the screen. Before, the left strip was black or showed broken lines.

### Technical
- `object/screen.c` (the extra text layer, the mask layer's picture): in WIDE NATIVE its main quad is drawn to x 432 (texels 0 - 431) in two halves. Across the whole 4:3 picture, the renderer's margin fill (`platform/ge_soft.c` `wide_margins_rect`) stretched its first texel column over the left margin, covering the margin's own quad (texels 464 - 511, 0.99.25) but for lines where that column was a hole; it also ran past the screen's right edge.
- Checked: parity (memory hashes, renderer lazy) attract_mode, arcade_fight; wide_fight WIDE NATIVE off / on; by eye: the name-row screens 1640 - 1710 and 1850 - 1940, and the mask layer in memory against the screen.

## 0.99.29
### For players
- **WIDE NATIVE, attract mode:** the QSound screen's background stays at full width while it fades in and out. Akuma's screens fill the screen: the blue swirl behind his back and the burst behind the red kanji are drawn larger, as the super finish's swirl and burst are. The scene that goes from Ryu under the clouds up to M. Bison is back to black sides (filling them showed the wrong parts of the picture); the flames before M. Bison still fill the screen.
- **OPTION MODE:** leaving with Circle no longer swaps the menu for the game's old five buttons as it fades out; it fades out as it looked.

### Technical
- `widescreen_edge_cells`: the QSound screen (kind 122) for GAME + 2 = 6 - 8 (fading in, shown, fading out), not just 7.
- `stage/tiles.c`: kind 5's wrap (`scene_mirror` 2) only for a layer standing on a whole band (v scroll, +98, a multiple of 256, not scrolling: moved 0 or 64+ since the frame before). The flames step between bands (1792, 2048, 2304); the Ryu / M. Bison scene scrolls through them (315, 207, 137).
- `object/sprite_drawers.c` drawer 0: a sprite `widescreen_oversize` names (attract, kind 54 types 6, 8, 9: Akuma's burst and swirl) is drawn whole 1.25 times over-sized about (192, 112), as `super_backdrop.c` does (stand-in in `platform/extensions_off.c`).
- `extensions/exsetting.c`: Circle on the option menu moves OPTION MODE to state 2 (the fade out) and the menu's frame stops running, so `exsetting_frame` tore down our pictures, the sixth button and the lay-out while the buttons were still fading out. It now keeps them while OPT + 0 = 2 and the buttons are there.
- Checked: parity (memory hashes, renderer lazy) attract_mode, option_tour, option_tour_original, save_load, screen_setting, arcade_fight; wide_fight WIDE NATIVE off / on; by eye: QSound fades, Akuma's screens (two attract cycles), the flames (three), the Ryu / M. Bison scene, the ALPHA tiles before the title, OPTION MODE's Circle fade.

## 0.99.28
### For players
- **WIDE NATIVE, character profile:** the red square 0.99.27 added left of the text box is gone (it stayed put while the frame slid in and out). The dark blue that filled the frame's corner left of the text box is gone too, so the box now starts at the frame's red curve with the background showing beside it.

### Technical
- Removes 0.99.27's red patch (`fill_profile_socket` in `object/sprite_drawers.c`): it was drawn at a fixed screen position, not with the sliding frame.
- The navy in the socket was not the frame's texture: the box behind the text (kind 0 plain rectangle, type 1, 304 wide), widened 48 each side, spans the whole 4:3 picture, so the renderer's margin fill (`platform/ge_soft.c` `wide_margins_rect`) carried it on to x 0. `object/draw_kinds.c` now draws it in two halves when `widescreen_plain_halves` (`extensions/widescreen.c`; stand-in in `platform/extensions_off.c`) says so; neither half spans the picture, so neither is carried on.
- Checked: wide_fight (WIDE NATIVE off / on, fighters identical in all 6000 frames); the profile screen by eye in slide-in, steady and slide-out frames, and no seam where the halves meet.

## 0.99.27
### For players
- **WIDE NATIVE, character profile:** the left column is back to its full length; instead the text box no longer touches it, with the frame's red between them.

### Technical
- Reverts 0.99.26's column cut (`sprite_grid_clip_bottom` and `widescreen_edge_row` 4 removed). `object/sprite_drawers.c` paints only the socket's end between the column and the box (x -16 - 0, rows 183 - 201) red after the widened frame (kind 113 type 1).
- Checked: wide_fight parity and WIDE NATIVE off / on (fighters identical); the profile screen by eye.

## 0.99.26
### For players
- **WIDE NATIVE, character profile:** the left column no longer runs down beside the text box; the box sits inside the frame, with the frame's red at its left as on the right.

### Technical
- `object/sprite_grid.c`: `sprite_grid_clip_bottom` cuts cells (and their texels) below a 2D-library row; `object/sprite_drawers.c` sets it to 183 for the profile screen's left column (kind 113 type 3, drawer 6; `widescreen_edge_row` 4) and paints the frame's socket (x -48 - 0, rows 183 - 201) red after the widened frame (kind 113 type 1).
- Checked: wide_fight parity and WIDE NATIVE off / on (fighters identical); the profile screen by eye.

## 0.99.25
### For players
- **WIDE NATIVE, attract mode:** the scrolling name rows (CHUN-LI, CHARLIE, DHALSIM ...) run to the screen's edges, and the fighters' outlines slide in from the edges instead of being cut at the old 4:3 sides. The name banners above and below the blue close-ups (DEE JAY, EAGLE ...) no longer leave a gap at the left. The flames before M. Bison's entrance fill the screen.

### Technical
- Decompiled sprite drawer 14 (0x0880D468) and the mask layer's cell writer 0x08811FF4 (`object/mask_layer.c`): parity holds in attract_mode (both run there) and the other scenarios.
- WIDE NATIVE: the cell writer takes cells from x -64 to 447 and puts texels left of the 4:3 picture at the end of their row (texels 464 - 511); `object/screen.c`'s text layer draws those in the left margin.
- `object/sprite_drawers.c`: `widescreen_edge_row` 3, `wide_row_wrap` (the last piece's picture before the first, the first's after the last), for the coloured panels behind the name rows (kind 126 type 5, drawer 6); row 1 for the blue screens' name banners (kind 50 type 7).
- `stage/tiles.c` 0x0881AB28: kind 5 (title and attract backdrops, a 16-tile map) at scroll 0 takes the columns past the 4:3 sides round within its 12 (`scene_mirror` 2). `widescreen_edge_copy`: the flame sprites at the ends (kind 52 types 2, 3) drawn again a screen's width over.
- Checked: parity for attract_mode, arcade_match, arcade_ending_full; WIDE NATIVE off / on fighters identical for attract_mode and arcade_ending_full; the screens by eye.

## 0.99.24
### For players
- **WIDE NATIVE, attract mode:**
  - The score ranking's RANKING columns sit at the screen's edges.
  - The green and red speed-line backgrounds behind the fighters' close-ups fill the screen.
  - On the red ones, the STREET FIGHTER ALPHA 3 strip starts at the screen's edge and repeats, and the rows of the fighter's name leave no gap.
  - The earth band behind TRIUMPH / OR / DIE shows its own sky and horizon again (0.99.23 had mirrored it into a V).
  - The faces band behind GO FOR BROKE / FACE TO FACE shows half of another fighter's portrait at each side instead of a mirror image.

### Technical
- `extensions/widescreen.c`: `widescreen_edge_shift` for the ranking (GAME + 0 = 4, kind 35 types 3 / 4) and the red screens' strip (kind 48 type 3, -48 px); `widescreen_edge_copy` for that strip (again at +432 px, its picture being 480 wide) and the faces band (kind 54 type 3 with a 24-column picture, at ±384 px; new `picture_cols`); `widescreen_edge_cells` 16 for the green (kind 127 type 6) and red (kind 54 type 5) backgrounds, no longer for kind 54 type 3; `widescreen_edge_row` 1 for the name rows (kind 48 type 4, drawer 1).
- `object/sprite_grid.c` mode 4: a side the picture already covers to the screen's edge is left alone (the earth band, x -64 - 448).
- Checked: attract_mode parity; WIDE NATIVE off / on fighters identical for attract_mode and super_finish; each screen by eye.

## 0.99.23
### For players
- **Stage Extensions stay on after the KO:** the stage's edges are still drawn at the end of a round, on the win screen and on the continue screen, and in the attract mode's demo fights.
- **WIDE NATIVE: the GAME OVER after finishing Arcade Mode** (with TRY AGAIN) no longer has white bars at the sides; its band runs to the edges like the other GAME OVER.
- **WIDE NATIVE, attract mode:** the QSound screen's background fills the screen, and the banners behind TRIUMPH, BORN, GO, FACE ... and the bands that light up behind the words below run to the edges.

### Technical
- `extensions/stagestrips.c`: one gate, `stage_shown()`, for the strips and the foreground pieces: a stage set up and either the attract demo (GAME + 0 / + 2 / + 4 = 3 / 2 / 1, no fight step there) or the fight step within 2 frames with GAME + 2 / + 4 = 2 / 3 - 4 or GAME + 2 = 3 (win and continue screens). The select, map, profile and VS screens stay out (C29); `stage_strips` passes.
- `extensions/widescreen.c` `widescreen_edge_cells`: GAME OVER's band also at GAME + 0 = 3, + 2 = 0 (the end of an ending); new answer 16 (side cells mirrored, `sprite_drawers.c` → `sprite_grid.c` mode 4) for the QSound screen (GAME + 0 / + 2 = 1 / 7, kind 122) and the attract word screens (GAME + 0 = 2, kind 51 types 0 - 2, kind 54 type 3).
- `object/sprite_grid.c` mode 4, mirroring: side cells alternate mirrored / as they are until the 48-pixel margin is covered (three 16-pixel cells on the QSound screen; two 32-pixel cells as before).
- Checked: parity for attract_mode and arcade_match; WIDE NATIVE off / on fighters identical for attract_mode, arcade_match and super_finish; `stage_strips`; the strips after the KO, on the win and continue screens and in the demo, GAME OVER after the ending, the QSound and word screens by eye.

## 0.99.22
### For players
- **WIDE NATIVE: the super finish's backdrops fill the screen unbroken.** The slanted lines, splash, burst and swirl are drawn slightly larger, centred, so their lines and rings carry on to the screen's sides with no seams or pulled pixels. The vertical lines' second kind now carries on the same way as the first.
- **WIDE NATIVE: the endings' speed-line and vertical-line backgrounds carry on into the sides** instead of showing a strip of the other background, and a scene narrowed to a panel keeps black sides out to the screen's edges.
- **WIDE NATIVE: the ROUND banner's glow fades away on the left** as it does after the D on the right.
- **WIDE NATIVE: the portraits in the dialogue before a rival fight sit right at the screen's edges.**

### Technical
- `object/super_backdrop.c` (0x0880C208): kinds 3 - 5 use `sprite_grid.c` mode 4 (mirrored side cells; kind 4 was taking the edge's colour); the rest are drawn with `sprite_grid_scale` 1.25 about (192, 112) and the new `sprite_grid_scale_all` (the whole scaled cell, not only its margin parts). 32-pixel cells become 40 on whole pixels. Mode 4's strips 1 and 2 are now unused by it.
- `object/sprite_grid.c` mode 2 (ROUND): the left margin gets picture x 300 - 304 (the glow's dimmer step; past 304 is the hole for the 1's bar) drawn 16 wide, then the strip.
- `stage/tiles.c` 0x0881B7C8: with the scroll on 0 or 384 and standing still (or just cut to), the extra columns mirror the 12 columns on screen (`scene_mirror`, `scene_flip` toggling a tile's flip). A scrolling scene still wraps.
- `extensions/widescreen.c`: `dialogue_units()` (64 instead of 48) for the dialogue's portraits and lines; `widescreen_plain_adjust`: on screen 1 (the endings) a plain rectangle of type 1, 96 wide, at the 4:3 side is widened to the 16:9 side.
- Checked: parity for super_finish, arcade_rival_dialogue, arcade_ending_full; WIDE NATIVE off / on fighters identical for all three; every backdrop kind, ROUND, the dialogue and the ending scenes by eye.

## 0.99.21
### For players
- **WIDE FORCED is now called WIDE NATIVE,** in SCREEN SETTING, the settings file and the docs.
- **A new save starts in WIDE NATIVE.** With no `a3mx.cfg` yet, SCREEN SIZE is WIDE NATIVE; an existing save keeps what it has, and `screen_size=WIDE FORCED` in an older `a3mx.cfg` still reads as WIDE NATIVE.

### Technical
- Renamed everywhere but past CHANGELOG entries (code comments, `screensetting.c`'s value name, same length so the green bar is unchanged; `settings.c`, `widescreen.c`'s log, the features list, the launcher, tests, tools, docs).
- `extensions/settings.c`: no `a3mx.cfg` at load sets SCREEN SIZE to WIDE NATIVE (pending until the options block exists); `screen_size` also accepts `WIDE FORCED`.
- `tests/parity.py`, `tools/watch_scenario.py`: `screen_lines()` writes `screen_size=NORMAL` for narrow runs (WIDE NATIVE for `wide`) unless the scenario sets it, so the scenarios still start as before.
- Checked: a run with no save starts WIDE NATIVE and writes it; an old `WIDE FORCED` cfg loads as WIDE NATIVE; screen_setting and save_load parity.

## 0.99.20
### For players
- **Testers: the super finish test is quicker to watch.** `python tools/watch_scenario.py super_finish --wide --super-kind N` now plays a two-player Free Battle and reaches the super in a few seconds.

### Technical
- `super_finish` redone in Free Battle with 2P PRIORITY PLAYER: pad 2 joins on the select screen and confirms its rows, so both fighters are players and stand still; player 2's health set to 1 once the fight starts, then player 1's Shinku Hadoken. The finish is at frames 3855 - 3970 (was 4395 - 4515), and the CPU can no longer parry it.
- `tools/watch_scenario.py`: `--super-kind` forces frames 3830 - 3990 and skips to 3700 by default.
- Checked: super_finish parity and WIDE FORCED off / on (fighters identical); all seven backdrops by eye.

## 0.99.19
### For players
- **`--fast-until N`:** runs the game as fast as it can up to frame N, then at its own speed, to watch a late part of a scripted run without waiting.

### Technical
- `platform/main.c`: `--fast-until N` (as `--fast`, then the wall clock from frame N on; the pacing resyncs as on any switch).
- `tools/watch_scenario.py` (since ad1b601): `--skip-to F` passes it; with `--super-kind` it skips to 80 frames before the forced backdrop (4300 in `super_finish`, where the CPU's health is already 1), so each backdrop is on screen after a few seconds.
- `docs/TESTS.md`: "Watching a scenario".

## 0.99.18
### For players
- **WIDE FORCED: the super finish's slanted lines carry on in the same direction into the sides,** instead of turning back on themselves.
- **WIDE FORCED: the splash backdrop takes its background colour to the sides** like the burst and swirl, with no pattern carried on.

### Technical
- `object/sprite_grid.c` mode 4, `sprite_grid_wide_strip` 2: the side cell drawn again a cell out and two, moved 16 up or down a cell along the lines' slope (`sprite_grid_wide_dy`), over a margins-only pass of the edge's colour (`sprite_grid_margins_only`) for the band left open; `object/super_backdrop.c`: kinds 1 (rising, -16) and 2 (falling, +16) use it, kind 6 the edge's colour.
- Checked: super_finish parity and WIDE FORCED off / on (fighters identical); all seven backdrops by eye.

## 0.99.17
### For players
- **WIDE FORCED: the super finish's burst and swirl backdrops carry their colour out to the screen's sides,** instead of repeating a piece of the pattern there. The speed lines, zig-zags, vertical lines and splash keep their pattern carried on, mirrored.

### Technical
- `object/super_backdrop.c` / `sprite_grid.c`: for kinds 0, 7, 9, 10 (picture 39, the burst) and 8 (51, the swirl) mode 4 stretches the edge cell's texel column two in from the edge (`sprite_grid_wide_strip`) instead of mirroring the cell.
- Checked: super_finish parity and WIDE FORCED off / on (fighters identical); every backdrop kind by eye (BATTLE + 43 poked to 1, 2, 3, 5, 6, 7, 8 in a test run).

## 0.99.16
### For players
- **WIDE FORCED: WIN, PERFECT and the results panel fly across the whole screen and stop at its edges.** WIN and PERFECT (with WIN's band) come in from the right side and stop at the left edge; the COMPLETE / MAX COMBO / VITAL / TIME VITAL / SCORE panel comes in from the left and stops at the right edge, its bars reaching it.

### Technical
- `extensions/widescreen.c`: at the end of a round won (fight step 3), WIN (kind 0 type 2) and PERFECT (kind 1 type 12) are moved by an amount that follows their place (-48 at their stop, x 112, 0 at the middle, +48 at x 384), the panel (kind 1 types 9, 15) likewise (-48 at x -144, +48 at its stop, x 240); WIN's band and the panel's bars (plain rectangles of the third list, types 1 and 2 - 6) move with them.
- Checked: arcade_match parity; wide_fight and arcade_match with WIDE FORCED off and on (fighters identical); the round's end by eye.

## 0.99.15
### For players
- **WIDE FORCED: the dialogue before a rival or final fight uses the whole screen.** Both portraits sit at the screen's edges, and each line moves with its speaker's portrait.
- **WIDE FORCED: the character select's bottom STREET FIGHTER ALPHA3 ticker no longer pops in** at the left side.
- **WIDE FORCED: a KO by a super combo shows the green speed lines right across the screen.**

### Technical
- Decompiled: 0x0880C1AC / 0x088108D8, the text pass's three text boxes (the dialogue's lines; new `object/text_boxes.c`), and 0x0880C208, the super finish's backdrop (new `object/super_backdrop.c`).
- `extensions/widescreen.c`: the dialogue portraits (kind 14 type 6, fight step 3) move away from the middle, `widescreen_text_shift` moves a text box with the portrait in its half; the select screen's bottom ticker (kind 16 type 5, y 24, scrolling left, period 480) is drawn again at ±480.
- `object/sprite_grid.c`: mode 4, cells at the 4:3 picture's sides mirrored out then repeated (the backdrop is two 6 × 7 pictures of 32-pixel cells).
- New scenarios `arcade_rival_dialogue` (the first fight's number held at 8 from before the map, so it is met as the rival fight) and `super_finish` (a KO by Ryu's Shinku Hadoken).
- Checked: arcade_fight, arcade_match, arcade_rival_dialogue and super_finish parity (the three new functions ran); wide_fight and both new scenarios with WIDE FORCED off and on (fighters identical); each screen by eye.

## 0.99.14
### For players
- **WIDE FORCED: the profile screen's name plate box moves out with the header,** instead of a dark blue box being left behind where it was.
- **WIDE FORCED: the box behind the profile text reaches the ends of the text box.**
- **WIDE FORCED: the profile screen's side columns are layered as in WIDE:** the right one is no longer cut short at the top.

### Technical
- `object/draw_kinds.c` / `extensions/widescreen.c`: `widescreen_plain_widen` became `widescreen_plain_adjust` (left and right moves for a plain rectangle of the third object list): on the profile screen the name plate's box (type 0, 112 wide) moves 48 left and the translucent box behind the text (type 1, 304 wide) widens 48 each side; picked by size, as the map screen (the same step) has a full-width bar of type 0.
- `object/sprite_grid.c`: in the widened drawing, a picture narrower than the 4:3 picture moves whole with the half its middle is in; the side columns' row clip (0.99.13) dropped, now that the columns sit at the edges clear of the plate and the box.
- Checked: arcade_fight and arcade_match parity, wide_fight (fighters identical); the profile and map screens by eye.

## 0.99.13
### For players
- **WIDE FORCED: the continue screen's countdown bar no longer flickers at the left side.**
- **WIDE FORCED: the profile screen before the map reaches the screen's sides.** The header with the name plate and the text box at the bottom stretch out to the edges (the text stays centred, the portrait where it was), and the scrolling side columns sit at the edges.
- **WIDE FORCED: the win screen's side columns sit at the screen's edges,** with the band under the quote reaching them.

### Technical
- Decompiled: sprite drawers 3 (0x0880C70C, one picture by the sprite's +84) and 6 (0x0880CAA8, pieces from the sprite's +156), in `object/sprite_drawers.c`.
- `object/sprite_grid.c`: the continue bar's left side (mode 3) is drawn for each row's first drawn cell and for bars starting at the left edge (its frames are 23 or 24 cells, so the width test dropped it every few frames); a widened pass (`sprite_grid_half`: left half 48 left, right half 48 right, the middle cell's first texel column stretched between) for the profile screen's header and text box; a row clip (`sprite_grid_clip_top` / `_bottom`) keeps its side columns between the two.
- `extensions/widescreen.c`: the profile screen's columns (kind 113 types 3, 4) and the win screen's (kind 18 types 4, 6) move away from the middle; `widescreen_widen`, `widescreen_clip` and `widescreen_plain_widen` (the win screen's band, a plain rectangle in `object/draw_kinds.c`); stand-ins in `extensions_off.c`.
- Checked: arcade_fight and arcade_match parity (both new drawers ran), wide_fight and wide_walls (fighters identical); the continue bar frame by frame, the profile and win screens by eye.

## 0.99.12
### For players
- **WIDE FORCED: the ROUND banner's glow tapers away on the left** as it does on the right after the D, instead of stopping short.
- **WIDE FORCED: FIGHT's translucent box has no notches in the sides.** The sides now repeat a clean part of the box instead of the edge of the T.
- **WIDE FORCED: the NEXT STAGE ladder sits at the screen's edge,** with the next opponent's name: on the right when player 1 started the game, on the left for player 2.
- **WIDE FORCED: the map's beam carries on to the screen's sides** along its own edges, instead of being cut off where its picture ends.
- **WIDE FORCED: the GAME OVER band runs right across the screen,** with no white squares at the sides.
- **WIDE FORCED: the continue screen's countdown bar reaches the left side,** with the numbers before it shown there too (down to 0.0).

### Technical
- `object/sprite_grid.c`: the band continuation reworked. The right side (and the left, for FIGHT's box and the GAME OVER band) is one strip of a single texel column from the row's last cell; the ROUND band's left side mirrors its glow after the D (picture x 284 - 304); the continue bar fills the left side only. Only pictures at least 384 wide are continued. A scaled pass (`sprite_grid_scale`) draws a picture's cells scaled about a point, cut to the margins.
- `object/sprite_drawers.c`: the continue count (kind 13 type 3) gets the numbers before its first, from its digit pictures (572 + d, 582 + d); the map's beam (kind 19 type 2 on anchor 3) is drawn three times scaled (2.6, 1.9, 1.4) about its place behind itself, in the margins only.
- `extensions/widescreen.c`: the map screen's ladder (kind 19 types 4 - 6) moves away from the middle like the portrait; GAME OVER (GAME + 2 = 4, kind 13 types 4 - 6) and the continue screen (GAME + 2 = 3) are picked; `widescreen_beam` added (stand-in in `extensions_off.c`).
- Checked: arcade_fight and arcade_match parity; wide_fight and wide_walls (fighters identical); ROUND, FIGHT, the map with each player side, GAME OVER and the continue countdown by eye.

## 0.99.11
### For players
- **WIDE FORCED: the A, X and V before the fight keep their shape.** The ISM letter that wipes in after the VS screen was stretched out to the screen's sides (too wide, the wrong angle); it is drawn as on the 4:3 screen now, with its colour filling the sides.
- **WIDE FORCED: FIGHT's translucent box runs right across the screen** as it flies in and settles, instead of stopping at the old 4:3 edges.

### Technical
- `object/shapes.c` (0x0880E434): no longer moves corners at the 4:3 edge out by 48 (0.99.8), which changed the slopes; a quad whose edge lies on or past the 4:3 picture's side gets a rectangle in its colour from that edge to the screen's side, as tall as the edge.
- `object/sprite_grid.c`: the band continuation repeats each row's last cell to the right and its first position's left, so a band that has moved off centre (FIGHT's after-image trails it) gets no overlapping copies. `widescreen_edge_cells` now says which pieces: the ROUND banner's solid ones, FIGHT's half-alpha after-image.
- Checked: arcade_fight parity, wide_fight (fighters identical); the A by eye, and the X and V with their shapes swapped in for a test run; ROUND and FIGHT frame by frame.

## 0.99.10
### For players
- **WIDE FORCED: EDIT MODE's green background and WORLD TOUR's blue background behind the map reach the screen's sides,** shaded like the rest instead of a flat dark strip (EDIT MODE) or nothing (WORLD TOUR).

### Technical
- `platform/ge_soft.c` `wide_margins`: a rectangle across the 4:3 picture whose edge is shaded top to bottom gets its margin pieces as shaded strips with the edge's top and bottom colours, instead of one sprite in the bottom colour. Renderer only, both the software and OpenGL paths (OpenGL not checked here).
- Checked: mode_tour parity; EDIT MODE's status screen and the WORLD TOUR map by eye, against the build before.

## 0.99.9
### For players
- **WIDE FORCED: the ROUND banner's dark band runs right across the screen,** instead of stopping at the old 4:3 edges.
- **WIDE FORCED: the FIGHT FIGHT rows and the scrolling KNOCK OUT row reach the screen's sides.** The KNOCK OUT row used to stop short of the right edge.

### Technical
- Decompiled: three sprite drawers, 0x0880C4C8 (one picture), 0x0880C598 (a set of pieces from 0x092E3E98) and 0x0880CF60 (a set of pieces at one place, half-alpha after-images), new `object/sprite_drawers.c`.
- WIDE FORCED: `widescreen_edge_cells` (the ROUND banner, kind 0 type 0): the band's right-end cells are drawn again out into both margins (`sprite_grid.c`; the left end has the R in it). `widescreen_edge_row` (FIGHT FIGHT kind 1 type 4, KNOCK OUT kind 0 type 3): a row of one piece at even steps gets one more piece past an end that has reached the 4:3 edge, so nothing is added ahead of a row still sliding in. FIGHT itself and its after-image are left as they are. Only the drawing changes.
- `platform/extensions_off.c`: stand-ins for `widescreen_edge_shift` / `_copy` (since 0.99.4) and the two new ones, so a build without the extensions links.
- Checked: arcade_fight and arcade_match parity (all three drawers ran), wide_fight and wide_walls (fighters identical); ROUND, FIGHT, KO, PERFECT and ROUND 2 by eye.

## 0.99.8
### For players
- **WIDE FORCED: the green wipe from the VS screen into the fight covers the whole screen,** and the green shapes that fade into the stage reach the sides too.
- **WIDE FORCED: no stray "F" over the VS screen.** The word FIGHTER waits just past the old 4:3 edge to slide in; it is no longer drawn there.

### Technical
- Decompiled: 0x0880E434, the flat-colour shapes of the wipes (new `object/shapes.c`), and 0x0880D848 / 0x0880D8C8 / 0x0880D988, the single object at 0x092E5100 and its six slots, which carries the logo between the VS screen and the fight (new `object/single_draw.c`).
- WIDE FORCED: a shape corner on or past the 4:3 edge goes 48 further out; a slot's picture waiting at x 384 or more is not drawn until it moves in. Only the drawing changes.
- Checked: arcade_fight, attract_mode and arcade_match parity (all four functions ran), wide_fight (fighters identical), the wipe by eye.

## 0.99.7
### For players
- **WIDE FORCED: the map screen's portrait is right when player 2 starts.** With PLAYER SIDE 2P (Arcade or Dramatic Battle), the portrait sits at the right edge instead of being pulled left over the banner.

### Technical
- `extensions/widescreen.c`: the map screen's portrait tree (kind 19 type 7) moves away from the middle like the others, rather than always left.
- Checked: wide_fight (fighters identical); the select, ISM, profile and map screens with `player_side=2P` by eye.

## 0.99.6
### For players
- **WIDE FORCED: the character select's chosen MODE and the ISM select move out with the rest.** The highlighted MODE box, the ISM column's chosen panel and its big letter, and the name under the portrait now sit at the edge with the boxes beside them.

### Technical
- `extensions/widescreen.c`: on the select screen, select task type 6 (the chosen MODE / ISM panel and the name strip, with its linked parts) and the ISM panel's parts (object kind 33) move away from the middle by the margin too.
- Checked: wide_fight (fighters identical); MODE, ISM and SPEED select by eye.

## 0.99.5
### For players
- **WIDE FORCED: the character select's name ticker no longer pops in.** The scrolling "1P RYU" strip at the top now runs right across the screen, instead of each word appearing whole in the right margin.

### Technical
- The ticker (select task kind 16 type 5, the top one) is one picture that scrolls and jumps back by 320 when it has gone that far, too short for the 16:9 sides. In WIDE FORCED it is drawn one period further each way as well (`widescreen_edge_copy` in `extensions/widescreen.c`, now up to two extra drawings per sprite tree in `object/sprite.c`).
- Checked: wide_fight (fighters identical) and the ticker frame by frame by eye.

## 0.99.4
### For players
- **WIDE FORCED: portraits sit at the screen's edges.** On the character select screen the portrait, the small character and the MODE / SPEED boxes move out to the edge; on the VS screen each portrait moves to its edge (whichever side started, and Dramatic Battle's two as well) and the blue name bars reach the edges; on the map screen (NEXT STAGE) the portrait moves to the left edge to match.

### Technical
- `object/sprite.c`: the sprite drawer asks `widescreen_edge_shift` (in `extensions/widescreen.c`) for each sprite tree it draws, and moves the tree's drawing by that much (a linked sprite takes its parent's); `widescreen_edge_copy` asks for a second drawing moved out. Only the drawing moves: game memory keeps the 4:3 places.
- Which sprites: the select tasks (object kind 16) of types 2 - 4 on the select screen; on the VS screen (kind 14, battle screen step 2) the portraits (type 0) moved, the name bars (type 2) drawn again moved out; on the map screen (kind 19, step 1) the portrait's tree (type 7, with the scrolling banner text). Each moves away from the middle by the 48-pixel margin.
- Checked: wide_fight (fighters identical), arcade_fight and select_choices parity, and by eye the select, map and VS screens in Arcade and the VS screen in Dramatic Battle.

## 0.99.3
### For players
- **WIDE FORCED: the MODE MENU, OPTION MODE and FREE BATTLE MODE menus fill the screen.** The tiled ALPHA-logo background now continues into the left margin, and the menus' title bars reach both sides.

### Technical
- `object/draw_kinds.c` (kind 2, a set of parts): with `rt_widescreen`, an object whose parts repeat across (the same image again one width on: the menus' 256 x 256 logo tiles from x 0 to 768) but stop short of the 16:9 sides gets more copies of its end columns until they reach x -48 / 432. The scrolling bands already reached and are left alone.
- `platform/ge_soft.c`: a full-width draw now gets its margin piece on each side it stops short of, even if the other side already reaches the screen's edge (the menus' title bars ran from the 4:3 edge to past the right of the screen).
- Checked: wide_fight (fighters identical), mode_menu and option_tour parity, and the three menus by eye.

## 0.99.2
### For players
- **WIDE FORCED: screens drawn across the whole 4:3 picture now reach the sides.** The title screen's light blue now fills the screen, and full-screen fills, fades and flashes cover the margins too. Banners, wipes, the VS screen's bars and the menus' backdrops are drawn in pieces and are still to do.

### Technical
- `platform/ge_soft.c` (both renderers): with `rt_widescreen`, a single sprite or quad spanning exactly the 4:3 picture (x 48 - 432 of the 480-wide screen) is followed by a piece in each margin repeating its edge texel column (or flat colour). Nothing in game memory changes, so the WIDE FORCED fighter check is unaffected. Checked by eye on the attract sequence and Arcade's first fight (software renderer; the OpenGL path draws the same pieces through `ge_gl_draw`, not checked here).

## 0.99.1
### For players
- **WIDE FORCED is now entirely the project's own code: Rickow's 16:9 patch is no longer downloaded.** Extracting your disc fetches nothing for it any more, and removes the old download from `work/`. WIDE FORCED looks and plays as before.
- **WIDE FORCED: the endings' backgrounds continue properly into the left margin.** Where they used to show a strip of the row above (Ryu's ending), the extra columns now wrap round within their row, as the fight backgrounds have since 0.97.0.

### Technical
- Dropped: the patch's pin and download (`tools/data/pins.json`, `extract_assets.py`, `downloads.py`, the launcher's dependency list), `work/boot.widescreen.json` and the translator's switched overlay (`psp_analyze.py` / `psp_recomp.py`: no more `rt_widescreen` in the generated code, no `rt_widescreen_available`), `tools/data/widescreen_more.json`, and `--no-widescreen` (`build.py`, `extract_assets.py`, the launcher).
- The WIDE scenarios (`wide_fight`, `wide_walls`, `wide_left_wall`) are now a WIDE FORCED check: with a `wide` line, `tests/parity.py` plays the scenario twice with the decompiled code, WIDE FORCED off and on, and the four fighters must be the same in every frame (`--hash-log` writes their hash as a fourth column). What WIDE FORCED draws is checked by eye.
- `stage/tiles.c`: 0x0881B7C8's extra left columns wrap round within the row (seen in Ryu's ending).
- Checked: all 75 tests (ctest), and the WIDE FORCED check on network_match and arcade_ending_full as well.
- Docs: WIDESCREEN.md rewritten for the native WIDE FORCED; TESTS.md, BUILDING.md, PSP_PROGRAM_MAP.md, ROADMAP.md, DEPENDENCIES.md and ACKNOWLEDGMENTS.md updated.

## 0.99.0
### For players
- Nothing changes in play. All of the 16:9 patch's work is now the project's own code, a step towards dropping the patch download.

### Technical
- Native now, each choosing its width with `rt_widescreen` as the patch does: the third tile drawer 0x0881B7C8 (`stage/tiles.c`, used only by the endings); the screen's setup, extra text layer and pillarbox (0x0880B928, 0x0880F160, 0x0880F390, new `object/screen.c`); the 32-pixel paletted sprite cells 0x08811BCC (`sprite_grid.c`, the last of the four cell drawers); the network menus' eleven rows (new `network/menu.c`); the network screens' panels and message boxes, and two states of Cammy's CPU routine that pass the screen's width on (new `network/screens.c`).
- New scenarios `network_match` (NETWORK > VS MODE against the virtual peer, through the menus and a whole match) and `arcade_ending_full` (Ryu's ending, not skipped). Checked with them, arcade_fight, wide_fight, wide_walls, wide_left_wall, attract_mode (WIDE FORCED off and on), mode_tour, free_battle and free_battle_team.
- Not reached by a scenario yet, though native: 0x088D6D3C, three network menu rows and the two Cammy states.

## 0.98.0
### For players
- **WIDE FORCED: stage props that used to appear from nowhere are now always there.** To save sprites, the arcade moves some props between two places (Dan's crow between a perch and the sign, and props on Ken, Akuma, Adon, Sagat, Sakura, Zangief, E. Ryu, Mika, S. Akuma and Karin 2's stages), timing the move just off the 4:3 screen. On the wider screen you could see it happen. Each now has a twin, so both places show their prop while in view.

### Technical
- New `extensions/widescreen_twins.c` around the eleven "swap at the line" kinds (`stage/objects.c`, now `SFA_FUNC_WRAPPED`): in WIDE FORCED a copy of the object in memory of its own takes the other look, steps its animation when the object's would, and is queued for drawing after it. Checked with wide_fight and arcade_fight (NORMAL byte for byte as before), and on eleven stages by eye.
- To come back to: on Akuma's, E. Ryu's and S. Akuma's stages the orange Stage Extension placeholders don't meet the black strips in the last background layer (maybe that black is the layer's own art).

## 0.97.0
### For players
- **WIDE FORCED: objects at the screen's edges no longer pop in.** Stage props and other objects were only drawn once they were near the old 4:3 picture, so they appeared suddenly in the extra 48 pixels at each side (the people in the background on Guy's stage). They are now drawn as soon as they reach the wider view.
- **WIDE FORCED: no more misplaced art at the left edge of the tile backgrounds.** The leftmost columns could show a strip of the background one row out of place (the panel behind Sakura in the attract sequence, and the far background at the left wall on Ryu's, Akuma's, Sagat's, Dhalsim's, Balrog's, Cammy's, Karin's and Hawk's stages). They now continue the right row.

### Technical
- `object/frame.c`: 0x08821424 and 0x088214E8 (an object drawn when on the screen, and with its own margin) take in 48 more pixels each side with `rt_widescreen`; five words in `widescreen_more.json` do the same for the reference run.
- `stage/tiles.c`: the patch starts each row 2 (3) tiles further left by moving the map pointer back, reading the row above when the first map column was smaller; it now wraps round within the row. The patch's jumps in 0x0881AB28 / 0x0881B268 go to added code of the project's own (`caves` in `widescreen_more.json`, at 0x08800100: translated only, never in game memory); `psp_analyze.py` takes added code and patch-word overrides, each checked.
- New scenario `wide_left_wall` (Ryu's stage, camera at its left limit). Checked with wide_fight, wide_walls, wide_left_wall and arcade_fight.
- Found, not fixed yet: Dan's crate post is a "swap at the line" object (kind 31) that changes props just off the 4:3 screen, so the change shows in 16:9 (eleven kinds do this); the MODE MENU's left side is the menu's own objects, not tiles (WIDESCREEN.md).

## 0.96.1
### For players
- **The art pack is marked experimental** (Build art pack (experimental), under advanced settings). It gives screenshots of each stage at its walls, whole and one layer at a time, not each stage layer whole as its own picture yet. That is on the roadmap.

## 0.96.0
### For players
- **A simpler Build / Run tab.** The launcher now opens with only the settings most players need: full screen, logging, renderer, resolution and GPU, and Run builds Release and starts the game. **Show advanced settings** (off every time the launcher opens) brings back the presets, the build's own choices (Extract the disc again, Build art pack, the tests, Run after building) and the extra game options.
- **Record Output and Play Output** (advanced presets), for chasing problems. Record Output records the whole session (every button on every pad, the starting settings and save) into your logs folder's `recordings/`, and can also log every read and write of the game memory you choose (addresses or ranges, in an **Edit...** window; forgotten when the launcher closes). Play Output plays a recording back on any PC with the same disc, from the recording's own copy of the settings and save, and says whether it matched the recording all the way or from which frame it didn't.

### Technical
- New `src/platform/record.c`: `--record FILE` / `--replay FILE` (any build). Each frame's `host_poll` pads, the pads plugged in (`host_pad_connected`, which a replay answers) and F2; `a3mx.cfg` / `a3mx.dat` as they started; features, `--p2` / `--p3`, frame timing; the date (`sceKernelLibcTime` / `gettimeofday` give the recorded start plus virtual time while recording or replaying); a memory hash every 60 frames, compared by the replay. A replay writes the recording's files to `<recording>-replay/` and stops at its last frame.
- `--watch` repeatable (up to 16 ranges), `--watch-log FILE`; the hits go to `watch.log` in the logs folder with their frame. Builds without watchpoints now warn when given `--watch` options.
- New `watch` preset (`build-watch/`, `A3MX_WATCH`, no tests); `build.py --preset watch`. Record Output and Play Output build it.

## 0.95.0
### For players
- **WIDE FORCED: fighters are drawn in full at the left wall.** Body parts that went past the old 4:3 edge, such as Blanka's shoulder and back or Zangief's back when walking back into the wall, were cut off and flickered there. They are now drawn into the extra 48 pixels on the left. The walls don't move: only what is drawn changes, so every move and its timing stay as they were.

### Technical
- The cause: the sprite cell drawers that 0x0880E150 chooses from skip a cell starting left of minus its width. The 16:9 patch widens that limit to -96 in 0x08811BCC only, and a fighter's parts go through the other three as well (found with `--watch-pc` on each drawer's left test).
- New `src/core/object/sprite_grid.c`: 0x08810D84 and 0x088112A8 (16- and 32-pixel cells from the picture cache) and 0x088117D0 (16-pixel cells, each with its own palette), with the left limit at -96 while `rt_widescreen` is set.
- New `tools/data/widescreen_more.json`: the project's own words on top of the patch's overlay, merged by `tools/recomp/psp_analyze.py` (which stops if a word it replaces isn't the one listed), so the reference run matches the decompiled code with WIDE FORCED on. The first three are the same left limit in those drawers. CMake retranslates when it changes; no new extraction needed.
- New scenario `wide_walls`: Free Battle in WIDE FORCED, Blanka against Blanka, player 1 at the left wall and then walking right. Checked with difftest, wide_fight, wide_walls, arcade_fight and arcade_other_fighter.

## 0.94.0
### For players
- **Art pack for painting the Stage Extensions.** The launcher's new **Build the art pack** option (in Build) renders every stage at its walls from your own disc and puts the pictures together with all the placeholders to paint (the layer strips and the foreground objects' pieces), one folder per stage with a README, in `art-pack/` and a zip you can hand to an artist. It's made from your disc's art, so it's for you and your artist, not for publishing.

### Technical
- New `tools/art_pack.py` (`reference/` from `dump_stage_references.py`, `paint/` copied from `assets/extensions/stages/`); `tools/build.py --art-pack` runs it after building; the launcher's one-go checkbox passes it. Pillow is installed with pip if missing. `art-pack/` added to .gitignore.

## 0.93.0
### For players
- **More of the game decompiled: the select, map, profile and VS screens' backdrops** (the stage's layers shown behind those menus) now run as hand-written C. With this, every part of the stage code the game runs is native.
- **Reference pictures for painting the stage extensions:** `python tools/dump_stage_references.py` writes, from your own disc, what each stage looks like at both walls in WIDE FORCED (whole, and each layer on its own with transparency) into `assets/us/stages/<stage>/widescreen_reference/`. They stay in your assets folder (git ignores it) and are never committed.

### Technical
- `background.c`: 0x0881A040 (select screens), 0x08819144 (VS), 0x0881CFD0 (a 160 × 32 picture). `setup.c`: 0x0881CBDC (map), 0x0881CD20 (profile). Checked with arcade_match, boot_to_select, free_battle, select_choices and mode_tour (all five run in them).
- New `tools/dump_stage_references.py` (the runs of `measure_stage_layers.py`): 4 frames per stage and each layer alone.
- Left translated in the stage area: 0x0881A2C8 / 0x0881B7C8, which no scenario reaches.

## 0.92.0
### For players
- **Stage Extensions (WIDE FORCED): placeholders for the objects in front of the fighters.** Ryu's straw, Adon's leaves, Sodom's crossing object, Guy's, Sagat's and Rolento's pieces along the bottom, Dan's, Cody's, Guile's and Hawk's foreground objects are sprites, not layers, so the layer strips couldn't extend them. Each now has a yellow placeholder at each side, pinned to the object so it moves with it, and drawn in front of the fighters like the object. These are placeholders only: an artist paints them (STAGE_EXTENSIONS.md says how).

### Technical
- `src/extensions/stagestrips.c`: `stagestrips_object` around the sprite drawer 0x0880C308 (`object/sprite.c`, now `SFA_FUNC_WRAPPED`) draws a foreground stage object's pieces (`widescreen_object_<kind>_<type>_<side>.png`, placed by `widescreen.json`) right after it, from its position as the sprite drawer works it out, at its depth; packed into the strips' texture below the strips. `A3MX_OBJ_MEASURE` hides an object in chosen frames and logs every foreground object's position, for the new `tools/measure_stage_objects.py`, which wrote the 42 pieces.

## 0.91.0
### For players
- **Stage Extensions (WIDE FORCED): the strips stay joined to their layers.** Each strip now moves exactly with the art it extends. Before, most strips followed a slightly different scroll value than the art and slid against it by up to about 10 pixels as the camera left the wall. Ryu's and Chun-Li's stages, whose top rows move separately, get the two parts of each strip placed separately. Checked on every stage with the camera at the wall and 16, 32 and 52 pixels away.
- **More of the game decompiled: the camera and the stages' own animation.** The camera's per-frame update (every layer following the fighters, the floor's perspective, and the stage-specific movement on Gen's, Vega's, Guile's, Karin's, Chun-Li's, Zangief's, Rolento's and Bison's stages), each stage's setup, and the palette and tile animators it creates (flickering lights, Ken's crowd, Balrog's casino, Honda's bath and the rest) now run as hand-written C. Nothing changes in play.

### Technical
- `src/extensions/stagestrips.c`: strips are placed by the scroll the layer's drawer actually uses (0x0881B268's record: column + part-tile, unwrapped near +18; BISON's pictures: the travel / half of +8 less +16), and a split layer (kinds 0xA0 / 0xA4) draws its strip rows per band, the top band at `"layer1_<side>_top"`. In measuring mode the extension logs that scroll each frame; `measure_stage_layers.py` uses it instead of +18. Re-measured (227 placeholders, unchanged images).
- New `src/core/stage/camera_frame.c` (14 functions): 0x0881D1A8 and its layers 0x0881D244 / 0x0881D960 / 0x0881DC6C, the lean 0x0881D348, placing 0x0881ECA4, following 0x0881E1B4 / 0x0881E0D8, and the stage-specific 0x0881D4D8, 0x0881D588, 0x0881D5F4, 0x0881D6EC, 0x0881D768, 0x0881D8A8.
- New `src/core/stage/animators.c` (17 functions): the map animators 0x08819A68 / 0x08819C2C / 0x08819C74 and the palette animators 0x0881F1FC, 0x0881EEF4 ... 0x0881F5D4, 0x0881EBA8.
- New `src/core/stage/setup.c` (29 functions): 0x08819A20 and the 23 stages' setups (table 0x08A08A14), 0x08819984, the fighters' palettes by layout 0x0881F6A0 / 0x0881F794, the select / VS backdrop palettes 0x0881CE4C / 0x0881CEF4.
- **Build: `-fno-strict-aliasing`** for every C file (not MSVC). Decompiled code reads and writes the same game memory through pointers of different sizes (a 16.16 word and its whole-pixel halfword); the compiler was free to reorder those, and SODOM's crossing object (0.89.0) read its x before the store that moved it, one frame late at the stage's edge. It only showed in a build whose optimisation happened to reorder (the new stage scenario run for 0.91.0).
- Left translated in the stage area: 0x0881CBDC, 0x0881CD20, 0x0881CFD0, 0x08819144, 0x0881A040 (the select / VS screens' backdrops; no fight reaches them) and 0x0881A2C8 / 0x0881B7C8 (no scenario reaches them).

## 0.90.0
### For players
- **More of the game decompiled: the stage backgrounds.** The routine that draws a stage's scrolling layers each frame, every layer drawer it picks from (including Ryu's and Chun-Li's lagging top rows, Guile's strips and Bison's mountains and rippling sky) and the floor band along the bottom of most stages (with Charlie's and Bison's own) now run as hand-written C. Together with 0.89.0's objects, everything a stage draws in a fight is native. Nothing changes in play.
- **Stage Extensions (WIDE FORCED): no gaps at the edges.** Every layer of every stage now has a placeholder strip at both walls where its art stops short of the edge (227 placeholders, up from 158), each continuing its own layer in whole rows and reaching 8 columns under that layer's art and 8 past the screen's edge, so there is a small overlap instead of a gap at any camera position. Bison's sky and mountains have strips for the first time (they were drawn by routines the extension couldn't join). Placeholders only: nobody has painted them yet.

### Technical
- New `src/core/stage/background.c`: the master 0x08819CFC (layer 1, the stage's own routine, layer 0, layer 2 by layer 1's +123 bits, the drawer chosen by the layer's kind), the 16-pixel record builders 0x0881A8E0, 0x0881BD28 (kinds 0xA0 / 0xA4 split into two calls of 0x0881B268) and 0x0881C354, and the picture layers 0x08819498 / 0x0881C0C8. New `src/core/stage/floor.c`: the floor band 0x0881C5A8 and CHARLIE's 0x088196DC and BISON's 0x0881C82C. All 34 `stage_objects_*` scenarios pass.
- `stagestrips.c` joins the two picture drawers (`SFA_FUNC_WRAPPED`, `stagestrips_picture`) and takes strips 48 - 64 wide.
- `tools/measure_stage_layers.py`: placeholders are 64 × 288 (`OVERLAP` 8 under the art, `OUTER` 8 past the edge), filled in whole rows grown by 2 (`VPAD`): every row where the layer's art runs into the edge (`continued()`), plus every row of an unexplained gap (`attribute()`, as before). Re-measured all 38 stages.
- Measured what is drawn in front of the fighters (STAGES.md): no layer or floor band (depths 5, 9, 13; the fighters 16). The 2D library sends each frame's draws by depth 0 - 23 in submission order (0x089E4408), so only stage objects in sprite layer 0 at depth 16, queued after the fighters, are in front: RYU's straw, ADON, SODOM, GUY, SAGAT, DAN, ROLENTO, CODY, GUILE and HAWK have some.

## 0.89.0
### For players
- **More of the game decompiled: every stage's objects.** The animated and moving pieces of the stages that are not their scrolling layers (Ryu's straw, Ken's and Chun-Li's crowds, Guile's helicopter, Bison's storm and falling leaves, Balrog's casino, Fei Long's crowd, Honda's figure and the rest: 34 stages) now run as hand-written C. Nothing changes in play.
- **Balrog's stage:** its animated background tiles no longer write to the wrong place in memory (a slip in the tile drawer decompiled in 0.49.0, only reached on that stage).

### Technical
- New `src/core/stage/objects.c` (92 functions): the maker 0x0884AE40, which reads each stage's list of 16-byte records (table 0x08A143D8: kind, type, layer, camera, x, y...) into pool-5 objects, and the routines of every kind the stages use (table 0x08A101F0), most of them one of four shapes (*follow*, *plain*, *pause at the line*, *swap at the line*) with their own tables and values, the rest of their own (GUILE, BISON, BALROG, FEI LONG, HONDA, KARIN, SODOM...), with their helpers. Also `object_move` 0x08821044 (`object/motion.c`) and an empty function 0x0884D0B4.
- `src/core/stage/tiles.c`: 0x0881B268's animation for kind 0x85 keeps its countdown and frame in layer 0's record (0x092E8800 + 60 / + 131) as the original does; since 0.49.0 it used 0x092F8800. Found by the new BALROG scenario.
- `tools/stage_objects.py`: lists every stage's object records (`--stage`, `--markdown`, `--json`). STAGES.md has a section on stage objects; PSP_PROGRAM_MAP.md the record format and the kinds.
- 34 new parity scenarios `stage_objects_01_ryu_1` ... `stage_objects_34_hawk`: a Free Battle on each stage into 600 frames of the fight.
- `--reference-only` takes up to 4096 addresses (it silently used only the first 64, so bisecting with a long list gave wrong answers).

## 0.88.2
### For players
- **Stage Extensions' placeholders re-measured:** the coloured edge strips are now on the plane each gap really continues (on RYU 1 the sky's strip is the sky layer's, for one). The edges they cover are the same; a strip painted from now on joins the right layer. If you have painted one, it is kept as it is.

### Technical
- `tools/measure_stage_layers.py` turns the `stage_extensions` feature on for its runs (`--features default,stage_extensions`). Since 0.60.0 made it a feature, off by default, the measuring hook never ran, so a re-measure found nothing and would have removed every unpainted placeholder. A run where no layer was measured now stops before writing anything.
- Re-measured all 38 stages (158 placeholders, none painted). The layers' depths are now read in the fight itself (0.88.1's gate): before, they were read on the screens before the fight, which use the same layers for their own backdrops, and STAGE_EXTENSIONS.md said layer 2 was always the farthest and layer 0 the nearest. It depends on the stage (RYU 1: 0 sky, 2 castle, 1 floor; ADON: 2, 1, 0). Table and text updated.
- `src/platform/main.c`: "extensions: off" was logged on every run without `--filter` (its `else` belonged to the wrong `if`).

## 0.88.1
### For players
- **Stage Extensions: no more coloured strips on the select, map, profile and VS screens.** With WIDE FORCED and Stage Extensions on, the next stage's edge strips (the coloured placeholders) were drawn in the middle of the character select screen, Arcade's world map, the fighter's profile and the VS screen. They now appear only in the fight itself.

### Technical
- `src/extensions/stagestrips.c`: the fight gate also needs the battle task at its fight screen (GAME + 2 = 2, GAME + 4 = 3). The select screen (GAME + 2 = 1) and the map, profile and VS screens (2 / 1 - 2) run inside the same per-frame fight step (0x08823674) and draw their backdrops with the stage's camera layers, so the timestamp alone passed (CONCERNS C29, first half). Checked in Arcade, Free Battle and Training.
- `stage_strips` test: frames from the select screen's STAGE row up to the fight must be the same with and without the strips (0.88.0 fails it: 98 of 126 frames differ).

## 0.88.0
- **More of the game decompiled:** 45 more small functions are hand-written C (`object/small_steps.c`): screen objects that move until a mark, count down, then fade out or move on, the step tables run by GAME's state and by the objects' own fields, text from two of the game's lists, which fighter a layout picks, an opponent's score by a count, and a fighter's CPU script read or started again. Nothing changes in play.

## 0.87.0
- **More of the game decompiled:** 45 more small functions are hand-written C (`object/small_steps.c`): counters and waits that move objects' steps on, speeds and places copied or moved, the step tables run by the director, the game's step and BATTLE's, pad checks, a number turned into decimal digits for drawing, a flag bit set in a record, a free slot taken from a list of eight, and a few of a fighter's settings at a round's start. Nothing changes in play.

## 0.86.0
- **EX. SETTING: 1P / 2P / 3P PRIORITY, PLAYER or COM:** the rows that were 1P / 2P / 3P JOIN-IN, HUMAN or CPU, are renamed for what they decide: whether a fighter nobody started with goes to the player on that pad first (PLAYER) or to the computer (COM, the game's own word). Nothing else changes: joining with Start works as before, whatever the rows say. `a3mx.cfg` now writes `p1_priority=PLAYER` / `COM`; files from earlier versions, with `p1_join_in=HUMAN` / `CPU`, are still read.

## 0.85.0
- **SELECT + START: back to the MODE MENU:** player 1 holding SELECT and pressing START goes straight back to the MODE MENU without saving, as F2 does, so a pad alone can get back quickly. That START doesn't also open the pause menu. Part of the "F2 / SELECT + START: back to the MODE MENU" extension (quit_key), on by default.
- **Boot to the MODE MENU (new extension, off by default):** with "Boot to the MODE MENU" ticked in the launcher's Extensions tab (`--features default,boot_to_menu`), the game opens straight on the MODE MENU with your settings and save loaded. The boot screens and the load run off screen at full speed, so nothing is shown until the menu: no NOW LOADING, title screen, logos, story, attract demos or PRESS START. If the save can't be loaded, the game's own question is shown, then the MODE MENU. Only at boot: left alone, the MODE MENU still goes back to the title as before.
- **Launcher:** the Extensions tab's names no longer overlap a long title, and only Stage Extensions is marked experimental. Its screenshot needs retaking.

## 0.84.0
- **More of the game decompiled:** 40 more functions are hand-written C, most of them small steps that many objects of the menus and screens share (counters, swaps, objects made beside others, waits on the game's state), from the wider set of modes now profiled. They also include GAME's and World Tour's records being cleared, a fighter's edges for the camera, a few of a fighter's script steps and a network session flag. Nothing changes in play.

## 0.83.0
- **Report a problem on GitLab, GitHub or Gitea:** the launcher's bug button (and **About > Report a bug**) now opens a **Report** window. Choose the project's home on GitLab or either of its mirrors, GitHub or Gitea (issues on all three are read and handled); the launcher remembers the choice. **Open the form** opens a new issue there, filled in as before (on GitHub, in the bug form's fields), and now also makes **`a3mx-report.zip`** in your logs folder and opens the folder, so attaching your logs is one drag: `a3mx.log`, `last_run.txt`, `launcher.log` (this session and the one before), `launcher.ini` and `controllers.cfg`. Your home folder's path is written as `~` in the form and the zip. The window warns when Logging is OFF (the log would be empty), with a button to set it to INFO, and when the game is still running. **Request a feature** goes to the site you chose too. About lists the mirrors.
- **Issue forms on every site:** GitHub (`.github/ISSUE_TEMPLATE/`: bug and feature forms, and links to the other two sites), Gitea (`.gitea/ISSUE_TEMPLATE/`) and GitLab (`.gitlab/issue_templates/`). README, CONTRIBUTING, BUILDING and REPORTING_ISSUES say where the project and its mirrors are, and that issues can be opened on any of them. `.recomp.json` lists the Gitea mirror and the mirrors' report links.
- New `src/launcher/report.cpp`: the three sites' addresses, the report's Markdown, the home folder made private, and a small .zip writer (stored, no compression). `--show report` opens the window, for screenshots.

## 0.82.1
- **Player 2 joining Arcade on the select screen is no longer played by the computer (issue #17):** with 2P JOIN-IN on HUMAN, pad 2 already plays the opponent before it presses Start; pressing Start on the select screen then put the computer flag back on that fighter, so the computer played player 2's character for the whole fight. The fighter now stays player 2's. The same applies in every mode where a pad that JOIN-IN gave a fighter then joins with Start. New scenario `arcade_join_select`.
- **Free Battle keeps its computer opponent with 2P JOIN-IN on HUMAN (issue #17):** JOIN-IN no longer takes over a box a pad can join with Start on the select screen (every Free Battle box, and the partner in Survival Dramatic and Variable). Those stay the computer's until a pad presses Start, so with a second pad plugged in you can still play Free Battle against the computer, and pad 2 joins by pressing Start as before. JOIN-IN still lets a pad take over fighters it can't otherwise reach (World Tour, R.Dramatic Battle, Arcade's opponents, Survival's opponents). New scenario `free_battle_join_in`.

## 0.82.0
- **More of the game decompiled:** 7 more functions are hand-written C. They include where each part of a sprite goes once it is scaled and turned (run tens of thousands of times a fight), the camera following the fighters across the stage, damage lessened by the number of hits in a row, the pad effects of a hit, a reward and score for a count, a value kept within a limit by the level and the round, and fourteen objects made by the layout. Nothing changes in play.

## 0.81.0
- **More of the game decompiled:** 10 more functions are hand-written C. They include which side has lost all its fighters, the fighters' starting places, the round's stage pick in modes that change it, score for a team, a search through a fighter's move slots, markers on two gauges, and more objects of the screens around a fight (one travelling to the stage's place, sliding panels by side). Nothing changes in play.

## 0.80.0
- **More of the game decompiled:** 9 more functions are hand-written C. They include how long both fighters are held when a hit lands, a human fighter's punch or kick starting an attack, a CPU script starting an attack routine, score from a record, a value set by which two characters meet, and more objects of the screens around a fight (the round's pictures, a row of nine by a character's width, records lit for the mode, the director's start). Nothing changes in play.

## 0.79.1
- **A Gitea CI workflow:** `.gitea/workflows/ci.yml` runs the same pins check and Linux build/test as the GitLab and GitHub pipelines, for the project's Gitea mirrors. No change for players.

## 0.79.0
- **More of the game decompiled:** 9 more functions are hand-written C. They include adding to a player's score (kept to 9,999,999, shared with a partner in the team modes and counted into World Tour's total), a fighter's held-direction history, a CPU fighter's state read from its script, offsets unpacked from a character's data, two object pools and the fight's tables cleared, and more objects of the screens around a fight. Nothing changes in play.

## 0.78.0
- **More of the game decompiled:** 10 more functions are hand-written C. They include the game's random numbers being made anew (the Mersenne Twister's twist), a value picked at random from a table of 41 with a few left out, the camera layer following the fighters' height, whether a CPU fighter may take its chance on its opponent, and more objects of the screens around a fight (nineteen made at once, a bobbing record, scrolling layers hidden by the screen's state). Nothing changes in play.

## 0.77.0
- **More of the game decompiled:** 11 more functions are hand-written C. They include how much damage a hit does (through the ISM, the CPU's level and the hit's kind), a fighter's walking speeds by the direction it holds, the character's own values loaded at the start, how a CPU fighter picks a script by what its opponent is doing, and rows of pictures laid out by a character's width on the screens around a fight. Nothing changes in play.

## 0.76.0
- **More of the game decompiled:** 19 more functions are hand-written C. They include the last part of every fight frame, damage adjusted by both fighters' values, a gauge a fighter fills when hit, a count whose highest is kept for the fighters, each fighter noting which side its opponent is on, the small objects' and the queues' resets, an object drawn with a margin of its own, and more objects of the screens around a fight and of the intro. Nothing changes in play.

## 0.75.0
- **More of the game decompiled:** 25 more functions are hand-written C. They include how a CPU fighter's script starts again from the beginning, a value adjusted by one of the game's settings, the chance some CPU characters take by their level, a fighter's jittered copies, the director's step by its count, and more objects of the screens around a fight: lines of text in the stage's colour, objects following a fighter's picture, and rows of objects that arrive and report in. Nothing changes in play.

## 0.74.0
- **More of the game decompiled:** 56 more functions are hand-written C. They include the 2D library's texture lists and palettes, the game's zeroed memory allocation, the save files' names and the settings handed to the PSP's save dialogue, the network session's small checks and its start-up from scratch (still never reached offline), a fighter starting a move when an attack button is pressed, and more objects of the screens around a fight. Nothing changes in play.

## 0.73.0
- **More of the game decompiled:** 21 more functions are hand-written C: the CPU's first frame (picking its script and running the first command), a human fighter's last button press being kept, two more branches in the CPU's scripts, a thrown object swinging as it falls, and more objects of the screens around a fight and of the intro. Nothing changes in play.

## 0.72.1
- **Player 1 is Keyboard/Controller by default (issue #15):** with no `controllers.cfg` yet, player 1 now has the usual keys and the first controller plugged in, sharing one slot, and players 2 to 4 are Automatic. With no controller plugged in, player 1 just has the keys. Settings you've already saved are kept.
- **Any controller:** a Controller or Keyboard/Controller player can choose **Any (the first free one)** in the launcher's Controllers tab: the first controller no other player has chosen, with that player's buttons. If your keyboard also shows up as a controller, choose your pad for player 1 instead.

## 0.72.0
- **More of the game decompiled:** 27 more functions are hand-written C: how the CPU steps through its scripts, a fighter's move state being cleared, the button just pressed read as strength and punch or kick, objects drawn only while they are on the screen, sixteen records reset, and more of the screens' director and the objects of the screens and the intro. Nothing changes in play.

## 0.71.0
- **More of the game decompiled:** 36 more functions are hand-written C: the branches in the CPU's scripts (at random, by what the opponent is doing, by a count), a fighter being kept on the screen at the edges, the speeds a fighter is given from the game's tables, the screens' director emptying the object pools, and more objects of the screens around a fight and of the intro. Nothing changes in play.

## 0.70.0
- **More of the game decompiled:** 44 more functions are hand-written C: the emptying of the five object pools, the queues beside the drawing ring, a record's name, more of how the CPU waits and reads its scripts, and thirty-five more objects of the screens and the fight's intro (following another object, sliding and scrolling, rows of objects made one by one, animations picked at random). Nothing changes in play.

## 0.69.0
- **More of the game decompiled:** 40 more functions are hand-written C: how the CPU picks, restarts and reads its scripts, clearing the network record and its small steps, more of the routines that direct a sequence of screens, and the objects of the versus screen (arriving at their places, lighting up for the side that is choosing, their rows). Nothing changes in play.

## 0.68.0
- **More of the game decompiled:** 58 more functions are hand-written C: the seeding of the game's random numbers, the record that directs a sequence of screens, damage adjusted by ISM and by the hit, which way a fighter falls when hit, a fighter's ISM data, sliding panels and list rows, and more of the intro's and the screens' objects. Nothing changes in play.

## 0.67.0
- **More of the game decompiled:** 71 more functions are hand-written C, taking the total past a thousand: the objects of a fight's intro (the pieces that slide in before "FIGHT"), the calls into each character's own routines, more of the fighters' script commands, the walking speed, and more steps of the screens' objects. Nothing changes in play.

## 0.66.0
- **More of the game decompiled:** 72 more functions are hand-written C: the object pools (making and freeing objects), what is cleared before a screen or a fight, the camera's and the trails' routines by who is fighting whom, the stage's own routine, and thirty-nine steps of the objects on the screens around a fight (waiting on their fighter, moving to their place, starting animations). Nothing changes in play.

## 0.65.2
- **macOS: the launcher finds its folder again:** opened from the unzipped download, macOS ran it from a temporary copy elsewhere (App Translocation), so it found no folder to build in and said nothing was needed. It now asks macOS where it really is. If it still can't find its folder, the Dependencies tab and the console say what to do instead of "nothing is needed".
- **Releases hold only the full downloads:** the launcher on its own (`a3mx-launcher-...`) is no longer added to a release or the nightly on GitHub, since it can't build anything without the folder around it. Download `a3mx-<version>-<system>.zip`.

## 0.65.1
- **Linux: missing libraries named before the build (issue #2):** the build and the launcher's Dependencies tab now check for pkg-config and the window (X11 or Wayland) and sound (ALSA, PulseAudio or PipeWire) development libraries, and say which are missing with the line that installs them, instead of stopping in SDL's configure with "SDL could not find X11 or Wayland development libraries".
- **Files dated in the future no longer break the build (issue #2):** files unpacked on a PC whose clock or time zone is behind the one that made them are dated now before CMake runs, so Ninja no longer finds the build out of date every time. Your ISOs, `assets/` and `saves/` are never touched.

## 0.65.0
- **More of the game decompiled:** 46 more functions are hand-written C: a fighter's input each frame (turned to face its opponent, with what was just pressed and released), the routine that runs a fighter's script, pushing the opponent back, the wall jump check, small adjustments made when a hit lands, more of the steps objects share, two more object lists, and the camera's choice of routine by which fighters it follows. Nothing changes in play.

## 0.64.0
- **More of the game decompiled:** 25 more functions are hand-written C: how an object is queued for drawing and drawn, the step of its animation, the background layers following the camera, the span two fighters cover, making an object from a pool, the fade's dimming of colours, the fighters' trail each frame, the round clock's digits, and more of a fighter's frame (its distance from the opponent, how pressed it is, the punch-and-kick checks). Nothing changes in play.

## 0.63.0
- **More of the game decompiled:** 22 more functions are hand-written C: the steps objects' routines share (moving by a speed towards a target, falling to the floor, scrolling round, waiting on a timer, following their owner, taking the stage's colour) and five small helpers. Nothing changes in play.

## 0.62.0
- **More of the game decompiled:** 58 more functions are hand-written C: 38 more step dispatchers (most of them an object's whole frame: its step, then its animation and drawing), the camera's sideways steps, the start of an object's animation, the trail a fighter leaves, falling stage objects wrapping round the screen, and thirteen small steps and questions of a fighter's frame. Nothing changes in play.
- **New test scenario:** `arcade_other_fighter` plays an Arcade fight as E. HONDA against DAN, so the tests cover fighter and stage code that RYU's first fight doesn't.

## 0.61.0
- **More of the game decompiled:** 322 more functions are hand-written C: 268 step dispatchers (the small functions that run an object's, fighter's or screen's current step), the text queue every screen draws its text through, the draw depth table, what a fighter's player is holding, the questions the game asks about the network state, and 40 functions the game calls that do nothing. Nothing changes in play: every one is checked against the original by the tests.
- **Overall progress bar:** the progress box in [README.md](./README.md) and [docs/ROADMAP.md](docs/ROADMAP.md) now starts with one overall bar and percentage (the share of the program's instructions that is decompiled), above the functions, instructions and by-area bars.

## 0.60.0
- **New Launcher:** One launcher replaces create-launcher and the old launcher: a sidebar with Paths, Dependencies, Controllers, Extensions and Build / Run tabs, and the console at the bottom of every tab (also kept in `logs/launcher.log`), see [docs/BUILDING.md](docs/BUILDING.md).
- **Bring your own device (BYOD):** The Controllers tab maps keyboard keys and a controller to each of 4 players outside the game, with a Test button. Player 1 has the keyboard by default; until you change something the game still assigns devices automatically, see [docs/INPUTS.md](docs/INPUTS.md).
- **Extensions individually switchable:** Silent saves, Everything unlocked, Extra menus, Local multiplayer, MODE MENU bar, F2 quit key, Widescreen, Stage Extensions (was Custom Assets) and Shaders each have their own switch (`--features`). All off is the PSP game as it was. The last run's features are written to `logs/last_run.txt`.
- **Shader support:** New FILTER option in SCREEN SETTING using librashader: five CRTs (Curved, Lottes, Royale, Guest, Light), four scanline styles (Light, Strong, OSSC, Dark), xBRZ and ScaleFX. Saved in `a3mx.cfg`. Needs the shaders (a button on the Dependencies tab) and the librashader library (in each release's download, or built from the Dependencies tab), see [docs/DISPLAY.md](docs/DISPLAY.md).

## 0.55.0
- **Initial decompilation:** Some menus and drawers are fully decompiled, see progress on [README.md](./README.md).
- **Basic keyboard / pad Support:** Player 1 keyboard support OR Player 1, Player 2 and Player 3 pad support.
- **In-Game Pad Config:** Support for config for 4 pads, with L1 and L2 reinstated. Thes can also can be configured during battle also. Pad numbers will be shown on the top left corner in Mode Mode, for more info see [docs/PLAYER_CONFIG.md](docs/PLAYER_CONFIG.md).
- **WIDE FORCED mode:** Mode added temporarily using Rickow's 16:9 patch PSP (when decompile completes of these drawers, will move to own implementation).
- **Local Versus:** Local versus modes leveraging simulated network architecture within a single process, where input pads determine player routing.
- **2 and 3 Player support:** In mode that accept inputs, players can play on the same screen without the need to use network mode, for more info see [README.md](./README.md)/
- **Variable Battle 2 Player support:** Tagging will now work for two players (same side).
- **Unlocked Content:** Everything is unlocked right from the start, including all modes and I-ISM for edit mode. Hidden extras (all unlocked): hold L + R while confirming Dramatic Battle, Variable Battle, R.Dramatic Battle or Final Battle on the MODE MENU for its alternative version; hold SELECT while choosing Akuma (Shin Akuma), M. Bison (Final Bison) or Balrog's second slot.
- **EX. SETTING:** New option menu for managing some new settings.
- **Override CPU:** Allow you override the default behaviour of Player 1, Player 2 or Player 3, e.g. enabling Player 2 to HUMAN in World Tour Mode would override the CPU (see EX. SETTING).
- **Updated Save Feature:** Extended saving system to store new settings (works silently with no nag screens).
- **Import / Export Save for PSP:** Allows you import or export your save to PSP (untested).
- **Updated screen s
- **Log Events:** Launcher now has log events and frame capture for debugging to monitor hitches, pinned dependancies and better first run experience, revised also for MAC.
- **New Screen Settings:** Selection of VSYNC and FRAME TIMING: AUTO, ORIGINAL (59.94HZ), SMOOTH (60.00HZ). (Note: VRR or manual refresh rate needs to be set for ORIGINAL), A badge will appear in MODE MENU to tell you what mode is enabled, changing to Windowed may also change this setting).
- **Support for high refresh rate monitors:** 120HZ, 240HZ, 480HZ (240HZ and 480HZ untested)
- **Custom Assets (Experimental):** When Custom Assets enabled with WIDE FORCED, placer holder assets will be displayed. (This is an experimental feature currently), for more info see [assets/LAYOUT.md](../assets/LAYOUT.md) and [docs/STAGE_EXTENSIONS.md](docs/STAGE_EXTENSIONS.md)/
- **Frame Timings:** Option to select ORIGINAL PSP frame times or SMOOTH for modern displays. Note: this is highly depedennt on your screen setup, if you are getting hitches see [docs/DISPLAY.md](docs/DISPLAY.md) before logging issues.