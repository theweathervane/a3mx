# PSP program map (Street Fighter Alpha 3 MAX, ULUS-10062 v1.00)

Everything here was measured with the tools in `tools/`; re-run `tools/extract_assets.py` to reproduce it.

## The disc

| File | Notes |
|---|---|
| `PSP_GAME/SYSDIR/BOOT.BIN` | **Unencrypted** relocatable program (ELF type 0xFFA0). SHA-1 `3fd0abf7cc65742233e1b7787997fa3e20152d98`. Used as the source; no decryption needed. |
| `PSP_GAME/SYSDIR/EBOOT.BIN` | Encrypted `~PSP` copy of the same program. Not needed. |
| `PSP_GAME/USRDIR/usa/module/*.prx` | Sony's encrypted libraries (ATRAC3+, SAS, MPEG, font, codecs). Replaced by native code (HLE); never loaded. |
| `PSP_GAME/USRDIR/usa/data/*.pac` | 313 game data archives (format still to be decoded). Names show the layout: `pl00`–`pl29` (42 fighter slots, plus `pl29r`), `st*` stages, `op*`/`end*`/`win*`/`bd*` per-character intros, endings, win screens and bios, `rk*`, `select_u`, `title_u`, `world_u`/`wr_scr` (World Tour), `netd_u`/`nets_u` (wireless), `msel_u` (mode select), `opt_u`, `memory_u`. |
| `PSP_GAME/USRDIR/usa/bgm/p0000.at3`… | 51 ATRAC3+ music tracks. |
| `PSP_GAME/USRDIR/dummy.bin` | 10 MB padding. |
| `PARAM.SFO` | `ULUS10062`, title `STREET FIGHTER ALPHA3 MAX`, disc version 1.00, system 2.50. Module name `ZERO3`. |

## Program layout (loaded at 0x08804000, the hardware address)

| Region | Address | Size |
|---|---|---|
| `.text` | 0x08804000 – 0x089FC354 | 2.06 MB, 516,309 instructions |
| import stubs | 0x089FC354 – 0x089FC8FC | 181 OS functions |
| `.rodata` | 0x089FCFF0 – 0x08A02DE0 | 24 KB |
| `.data` | 0x08A02DE0 – 0x08AD8F18 | 857 KB, incl. switch tables and function-pointer tables |
| `.bss` | 0x08AD8FC0 | 10.3 MB |

- Entry: `module_start` 0x08804000, `module_stop` 0x08804360.
- **Relocations are complete**: about 90,000 relocation records. Because the program had to be relocatable,
  every code address stored anywhere carries one, so the analysis sees every function pointer.
- **No VFPU (vector unit) instructions at all**, about 2,500 single-precision FPU instructions (incl. loads/stores), and a
  handful of Allegrex extras (`ext`, `ins`, `seb`, `seh`, `min`, `max`, `clz`). Branch-likely is used
  (about 6,500).
- 14,932 functions: 4,839 called directly, 9,555 only through pointer tables (Capcom-style state
  machines), the rest reached by fall-through or never called.
- 74 `switch` jump tables (578 case labels), all resolved. No unresolved indirect jumps.

## Where things are

| What | Where |
|---|---|
| Controller read (`sceCtrlReadBufferPositive`) | one function, **0x088051BC**. Raw pad buffer at 0x08AD8FD0; buttons copied to 0x08AD8FE0 and 0x08E75900; analogue stick folded into the d-pad (threshold ±64). |
| Wireless (ad-hoc) VS code | one block, **0x088DE4A0 – 0x088E1EC4** (sceNet, sceNetAdhoc, Adhocctl, Matching). PTP send at 0x088DF910 / 0x088DFEF4, receive at 0x088DFA48 / 0x088E02C0. |
| Save data (`sceUtilitySavedata*`) | 0x089E347C – 0x089E3E78 |
| Graphics (`sceGe*`) | 14 functions, 0x089E4110 – 0x089EAAD4 |
| Sound (SAS voices) | 23 functions, 0x089EC8E4 – 0x089ED018; ATRAC3+ music 0x089E5BC4 – 0x089E68A4 |
| Compiler library (libc etc.) | about 0x089E6000 onwards |

## Modes named in the program

`SURVIVAL MODE`, `VS100 KUMITE MODE`, `VARIABLE BATTLE`, `DRAMATIC BATTLE`, `R.DRAMATIC BATTLE`,
`DRAMA SURVIVAL`, `RECOVERY BATTLE`, `FREE BATTLE MODE`, `TEAM BATTLE`, `TRAINING MODE MENU`, `ISM EDIT MODE`,
`ENDING MODE`. Wireless menu: `VS MODE`, `TRAINING MODE`, `TEAM VS MODE`, `SURVIVAL MODE`,
`DRAMATIC MODE`, `VS DRAMATIC BATTLE`, `VS VARIABLE MODE`, `TOURNAMENT MODE`, `LEARGUE MODE` (sic).
The wireless modes are the ones local 2P/3P should open up.

## Widescreen patch (Rickow SFA3MAX-PSP-widescreen v1.1)

What WIDE NATIVE started from (until 0.99.1 downloaded and translated in as an overlay; every function
below is native now, `rt_widescreen` choosing the width: [WIDESCREEN.md](WIDESCREEN.md)). It applies
cleanly to this `BOOT.BIN`. Changes 35 words in `.text` (viewport 384 -> 480 and the camera
-192 -> -240 as immediates; 0x0880F390, the pillarbox, returns at once; six stores in the background
tile drawers 0x0881AB28 / 0x0881B268 / 0x0881B7C8 become jumps into caves) and adds code in caves in
unused `.data` (0x08A02ED0, 0x08A02F38, 0x08A031B4; zero in the original, though 0x08A02ED0 is also
an address the program computes). The game's own display option must be **Normal** for it, which WIDE
NATIVE sees to.

## What boot does (from the runtime's trace)

1. `module_start` creates **user_main** (prio 32, 256 KB stack), which loads Sony's libraries
   (`audiocodec`, `sc_sascore`, `libatrac3plus`, `libfont`: handled natively) and starts **GameMain**
   (0x08804B84, prio 111).
2. GameMain sets 480×272 display mode, creates the `SceGuSignal` event flag, sets the GE callbacks
   (signal 0x089EA550, finish 0x089EA5D0) and submits the first display list (0x08A020E8).
3. Double-buffered frame buffers at **0x04000000 and 0x04044000** (VRAM), width 512, pixel format 1
   (16-bit 5551).
4. Grabs one big heap ("UserSbrk", 0x8E7000 bytes at 0x09531000), reserves audio channels 0–3
   (448/256 samples), starts **sound_thread** (0x089E5BEC, prio 16) which mixes SAS voices in
   256-sample grains and outputs 4 grains at a time on channel 0.
5. Loader threads (**task_ctrl_thread**, prio 107) read the data packs: `ascii`, `vram`, `efct`,
   `sign`, `memory_u`, `pit_u`, `zett`, `ake`, `opt_u`, `se_mid`, `select_u`, `titlesnd`.
6. At about 3.6 s it checks the memory stick (`fatms0:` devctl), then settles into one display list
   per frame: presumably the title or save-check screen.

Volume setting byte: 0x08AD8040 (written by 0x089E688C; read by the sound thread).

## Save data

| Save | File | Contents |
|---|---|---|
| `ULUS100620000` | `STFALPH3.SYS` | system data (options, unlocks, records) |
| `ULUS100620001` | `STFALPH3.WTR` | World Tour |

Both files carry 0x3399 at +0x280 and have no checksum. Loading (0x08816FC4) copies them in pieces:
SYS +0x284 (0x208 bytes) → 0x08A058A0, +0x48C (0x17C0) → 0x08A05AA8, +0x1C4C (0x3C0) → 0x08A07268,
+0x200C (0x140) → 0x08A07628, +0x214C (0x13F8) → 0x09519588, +0x3544 (4) → 0x08A05894;
WTR +0x284 (0x174C) → 0x09517E38. The project keeps these files in a3mx.dat / a3mx.cfg (savestore.c,
settings.c), not on a memory stick; a PSP keeps them encrypted (see "save key" below, docs/SAVES.md).

| Address | Meaning |
|---|---|
| 0x08A058A0 + 0x4F | AUTO SAVE (OPTION > SAVE LOAD); 0x08A077CC is the session copy (cleared without a memory stick) |
| 0x08A058A0 + 0x50 | bits 0-2: modes cleared in their alternative (L + R) version |
| 0x08A058A0 + 0x52 | unlock bits (16-bit), set by 0x0882AE7C when modes are cleared; bits 0x0001 / 0x4000 gate MODE MENU alternatives (0x0888CEC4) and the select screens' extras (0x08897434: SELECT held when choosing turns Akuma (2) into Shin Akuma (0x24) and the second Balrog (0x25) into 0x15, and makes M. Bison (0xA) Final Bison (fighter + 0x1B7) in Arcade, VS and modes 9, 0x11, 0x12) |
| 0x08A058A0 + 0x52 bits | (0.128.0) set by 0x0882AE20 on a mode cleared (mode 3 World Tour 0x400, + 0x800 with its +150; 7 Survival by kind 1 - 6: 0x10 / 0x20 / 0x40 / 0x100 / 0x80 / 0x200; 8 Dramatic 0x4, 15 Variable 0x2, 17 R.Dramatic 0x8, their L + R variants also + 0x50 bits 0 / 1 / 2; 18 Kumite by wins (fighter +478): 81 0x1000, 91 0x3000, 100 0x7000; 9 Final Battle's variant won by a human 0x8000) and by 0x089DE194 on Arcade cleared (0x0001). Readers: 0x0001 SELECT's extras and FINAL BATTLE's L + R, 0x4000 the other variants (mode_menu.c), all 16 EDIT MODE's points (0x088D43BC: 0x08A3E8B8's 30 / 30 / 30 / 30 / 50 x 7 / 100 / 50 / 100 / 250 / 30 a bit into 0x09525DA0 + 4; 9999 when + 0x50 & 7 = 7). Forced by the Cheats and Unlocks extension without being saved |
| 0x08A058A0 + 0x68 | game time in frames |
| 0x08A058A0 (+20 per player, 3) | button config: 8 halfwords (attack for Square, Triangle, L, Cross, Circle, R, Select, unused), +0x10 COMMAND, +0x11 TYPE, +0x12 RAPID. A fighter reads its entry when the button is pressed. Attacks 0-0x36, names at 0x08A37B44 (L PUNCH ... HP + HK, NO USE, CHOUHATU = taunt, SPECIAL1 L ...); COMMAND / TYPE / RAPID names at 0x08A37A5C / 68 / 70 |
| 0x08864DFC | a fighter's buttons, once a frame (a0 = fighter): held game bits of its slot (0x08E75BA0 + 0x2C n + 4; TRAINING: fighter +362) → a held flag per button (0x08B0264E + 16 × player: 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x4000 SELECT, 0x8000 START); each held button's config attack → game bits (attacks 0-14: 0x08A19782; specials / super combos: per character lists at 0x08A1B3F8 / 0x08A1B4F4, counts at 0x08A1B4A0 / 0x08A1B59C, 8 bytes per entry: bits, move id) and the attack kept at fighter +1150 + 2 × button; bits to fighter +752 / +764. Some modes read configs at 0x09523438 (0xD0 each) instead. Hooked: L2 / R2 (playercfg.c) |
| 0x08867794 | a fighter's newly pressed buttons as a byte (bit 7 START), a0 = fighter: slot +0xC by fighter +775, or TRAINING +362 & ~+364. Read with +1150 by 0x08867A60 (one-button specials / super combos) and 0x088679BC. Hooked: L2 / R2 |
| 0x08E75BA0 slot bits | game bits: 0x10 Square, 0x20 Triangle, 0x40 L, 0x80 Cross, 0x100 Circle, 0x200 R, 0x4000 SELECT, 0x8000 START; 1/2/4/8 directions |
| 0x08A058A0 + 0x200 | ISM-Pluses earned (one bit each in bits 0-27, 26 in all; bit 0 Alpha Combo, bit 4 ∞ Guard, bit 5 Auto Guard; the mode rewards at 0x0883B884 give bits 15-27 by mode). EDIT MODE lists the rest as ???. All held on (sysdata.c) |
| 0x08A058A0 + 0x204 | GAME OPTION > MODE SELECT (1 on; file +0x488). On in the save made on first start |
| 0x08A058A0 + 0x3C.. | GAME OPTION: +0x3C difficulty 0-7, +0x3D time (30 60 99 ∞), +0x3E rounds (1 3 5), +0x40 damage 0-3 (and +0x42), +0x43 speed TURBO1-7 (0: +0x44 NORMAL / FREE1 / FREE2), +0x45 S.C. gauge (0 MAX), +0x1FC / +0x1FD BGM / S.E. volume 0-15, +0x1FF player side. Value names at 0x08A379C0 on. Kept in a3mx.cfg (settings.c) |
| 0x08A058A0 + 0x58 | SCREEN SETTING > SCREEN SIZE (NORMAL / WIDE, and +0x62); +0x1FE WALLPAPER (NONE, 01-10) |
| 0x088B85BC / 0x088B78DC | SCREEN SETTING submenu: logic (row in 0x08E75912 + 7: SCREEN SIZE, WALLPAPER, DEFAULT, EXIT; +2: 0 running, 1 closing, others opening; up / down inline, timer 0x08B02E0C +0 frames open (input from 5), +2 repeat 0x14 then 6; SCREEN SIZE 0x088B700C, WALLPAPER 0x088B7064) / drawing (rows x 0x6C, y 0x40 + 0x18 n, values x 0xDC; title 0x089FF8EC). Its bar 0x088BAA90 (object type 0xA, y = 0x08A37DA8[row] = 240 - row y). Hooked: VSYNC row (screensetting.c) |
| 0x08AEF75C | OPTION MODE's copy of the options block (0x208 bytes) |
| 0x08E75910 + 0x2D | the difficulty in effect (GAME OPTION edits it and writes 0x08A058A0 + 0x3C, 0x088B6318); the other settings in effect are near it, filled from the options block after a load (LOAD row: 0x088B73B8 → 0x088B6108) |
| 0x088B70F8 / 0x088B7AE8 | SAVE LOAD submenu: logic (rows SAVE, LOAD, DELETE, AUTO SAVE, EXIT in +7; per-row handlers 0x08A37A34) / drawing (rows at y 0x38 + 0x18 n). Hooked: IMPORT and EXPORT rows (exsetting.c) |
| 0x088BAB44 | SAVE LOAD's green bar (object kind 0xC, type 0x14), once a frame: y = 240 - the row's text y |
| 0x08AD51D0 | the save icon (ICON0.PNG, 11005 bytes) the game passes with its system data save |
| save key | the game saves with SceUtilitySavedataParam size 0x600, secure version 0 and key 006FAF01D5700002C712242EBA83FFE1 (SDK 2.5: crypt mode 3) |
| 0x088B6164 | OPTION MODE menu, once a frame. Context 0x08E75912: +0 state, +1 cursor, +5 submenu shown, +6 in a submenu. Submenus by cursor: 0x08A37A10 (start) and 0x08A37A48 (each frame) |
| 0x088B7EC0 | menu cursor up / down (a0 pad slot, a1 cursor, a2 last item) |
| 0x088BA82C | OPTION MODE button (object kind 0xC, type 0x0F + item), once a frame: bright and bigger under the cursor, dim otherwise. Layout tables 0x08A37DBA (x, y) and 0x08A37C60 (size, page, u, v) |
| 0x088BA8F4 | GAME OPTION's green bar (object kind 0xC, type 4), once a frame: y from 0x08A37D28 by the row (+7 of the option context); shown only while +5 == 1, removed when +6 == 0 |
| 0x08B0C334 | texture pages, 0x18 each (+0 address, +4 RAM copy, +0x14 description); an object's +0x3C page n is entry 0x30 + n |
| 0x0880A7B0 / 0x0880A7F4 | draw a PSP button symbol (a0: 0 Circle, 1 Triangle, 2 Square, 3 Cross, 8 L, 9 R; font 5) / SELECT (font 6) at a1, a2 |
| 0x088D2B64 | unpacks one 16x16 tile (128 bytes, 4-bit) of a sprite into a 64x64 texture; save and boot messages are such sprites (pictures of the text), drawn tile by tile. The boot screen's "Auto-load completed." lands at 0x095FF600 |
| 0x08818BA4 | Yes / No question (a0 context: +4 message, +9 cursor 1 Yes / -1 No) |
| 0x09523C60 | save / load task context: +2 state (4 = result shown, waiting for a button; 0x08817C10), +4 message (0x41 load World Tour?, 0x18 load SYSTEM DATA?, 0x11 Load completed.), +5 result |
| 0x0888D2B0 | leaving a mode for the MODE MENU: +4 state (1 runs the auto-save 0x0881725C, 2 shows the result for 120 frames, 4 fades out), result in 0x09525880 (5 saved). The only caller of the auto-save |
| 0x088335B8 | entering NETWORK: "Save SYSTEM DATA now?" (state at task +6: 1 asking, 2 yes, 3 no, 4 back) |

## Graphics usage

- Each scene is drawn at **480×224** into a 512-wide buffer at **0x04088000** (RGB5551), then drawn as one
  bilinear-filtered sprite onto the visible buffer (0x04000000 / 0x04044000), stretched to 480×272.
- Textures live in RAM and in VRAM from 0x040CC000; formats seen: 5551, CLUT4, CLUT8 (palettes 565/5551).
- Only one blend mode (src alpha, 1 − src alpha, add), alpha test "greater than 0", texture function
  modulate (mostly with texture alpha).

Measured over 1,800 frames:

- All primitives are **through mode** (2D screen coordinates): triangle strips (≈98%) and sprites.
- Two vertex formats: `0x80011E` (16-bit UV, 32-bit colour, 16-bit position) and `0x80011C` (no texture).
- No 3D transforms, lighting, depth test, splines or DXT textures.

## Input path and players (found with --watch / --snap / --poke)

1. `0x088051BC` reads the pad (`sceCtrlReadBufferPositive`), folds the stick into the d-pad, runs the
   button-config remap `0x088E3660`, stores the result at **0x08AD8FE0**.
2. `0x0880509C` (now hooked) builds three records `{slot, present, buttons}` at **0x08E75C28** and passes
   each to `0x08804F50`, which keeps per-slot controller state at **0x08E75BA0 + 0x2C × slot**
   (+4 held, +8 previous, +0xC pressed, +0x10 released, +0x14 repeat). The local pad goes only to the
   slot named by the byte at **0x08AD8FE4** (0 host, 1 guest); other slots normally come over ad-hoc.
3. **Fighter objects** at **0x092E3EA0 + 0x498 × k** (k = 0, 1, 2):

   | Offset | Meaning |
   |---|---|
   | +0x00 | active |
   | +0x02 | player number (selects the controller slot in most modes) |
   | +0x12 | X position (s16) |
   | +0x16A / +0x16C | copy of the slot's held buttons (current / previous) |
   | **+0x175** | **computer-controlled flag**: clear it and the fighter obeys its controller slot |
   | +0x2F0 / +0x2FC | decoded game input (after the per-player button config) |
   | +0x307 | controller slot index |

4. `0x08864DFC` decodes a fighter's buttons; it chooses the source by the **game-mode byte at
   0x08E75982** (seen: 0x0D/0x13 use +0x307, 2 uses +0x16A, 7/0x0F/0x10 special cases, otherwise +2).
5. CPU fighters run AI routines from a pointer table at about **0x08A1914C** instead of reading input.

Roles seen: Arcade: fighter 0 = player 1, fighter 1 = opponent. **Dramatic Battle: fighter 0 = player 1,
fighter 1 = partner, fighter 2 = the boss.** P2's Start opens the game's own "2P PAUSE" menu.

## Menus

| Address | What |
|---|---|
| 0x0888C268 | MODE MENU task (task 0's entry; decompiled in `src/core/task/mode_menu.c`, 0.9.0): runs the screen at 0x08A26C8C[GAME + 0] each frame: 0 set up (0x0888C2DC), 1 press Start (0x0888C3A0, gives up after 1800 frames: the dispatch with -1), 2 the menu (0x0888C498, steps via 0x08A26CA0: 0x0888C4CC set up, **0x0888C5B0 running**), 3 back to the title (0x0888CAFC), 4 back from a mode with auto-save (0x0888D2B0: 0 start, 1 save (0x0881725C, result in 0x09525880), 2 result shown 120 frames, 3 retry question, 4 fade to screen 0, 5 memory stick question; results 4 off, 5 saved, 0x10 not needed, 0x0C no stick, 6 and 8+ ask) |
| 0x0951CE54 | u16: set when a mode returns to the MODE MENU; with auto-save on (0x08A058EF) screen 0 goes to 4 |
| 0x0888CB7C | MODE MENU pictures: background and palettes 1-4, 8 (0x08A26BC8, 32 bytes each) and 9 (0x08A35038) through 0x0880AEA8 (palette load: a1 colours, a3 slot, a4 count of 16 colours, into 0x092DF980) |
| 0x088325DC | back to the MODE MENU (decompiled, 0.12.0; a0 = 0x08E75910): stops the voices and task 2, clears the game state but keeps +0x40 and the mode (+0x72), sets +2 = 1 so the MODE MENU opens on the menu itself; formerly noted as: stops the other tasks, resets the game state and restarts task 0 at 0x0888C268 (used by the pause menu's quit and many more). Tasks are threads; the running one's record is at *0x08E75C40 (+0 state, +4 entry; task 0 at 0x08AD8FE8, 12 bytes each); 0x088054F0 waits for the next frame, 0x08805614 restarts the running task at a0 |
| 0x0888C5B0 | MODE MENU running state, a0 = menu object (+0x72 selected mode id, +0x35 how it was chosen). Reads slots 0-2; game bits 1/2/4/8 = directions, 0x8080 confirm, 0x100 back. L + R held on confirm (game bits 0x240, pad 1 or 2) picks a mode's alternative: Dramatic (8), Variable (15) and R.Dramatic (17) with unlock bit 0x4000, Final Battle (9) with bit 0x0001 (0x0888CE80; sound 0x3A, + 0xBF = 1) |
| **0x08B02711** | MODE MENU cursor = column × 5 + row (0 ARCADE ... 9 NETWORK ... 14 SCORE RANKING); 0x08B02710 = key-repeat timer (20 frames, then every 7). Set up by finding the mode in +0x72 in the table; a mode not there leaves it at 15 |
| 0x08A26C68 | cursor → mode id (15 bytes: 0,15,2,16,5,3,14,4,18,12,7,8,17,9,11); 0x09525DD0 = which mode ids are enabled (copied from 0x08A26C77) |
| 0x088D8128 | network task (task 0's entry while in NETWORK); state at 0x09523980 (+0x14 step table, +0x18 step). 0x08A3E8F8 is set while in NETWORK, so the task resumes rather than starts afresh after a battle. Its exit to the MODE MENU is 0x088D7A08; 0x088D7EDC shuts the network down (sockets, matching, AdhocTerm, NetTerm), as the exit callback 0x08804A88 does. A network battle sets the mode (0x08E75910+0x72) to 1 |
| 0x0888CD94 | MODE MENU dispatch (decompiled, 0.11.0; a2 = 0 chosen, 1 by player 2, -1 back to the title); jump tables at 0x089FF0D0 (variants, modes 8-17) and 0x089FF0F8 (mode id 0-19). Fighting modes start task 2 at 0x08833B6C and restart task 0 at 0x088233EC; their own tasks: World Tour and NETWORK 0x08837A44, Entry 0x088CC5A4, Option 0x088B5F48, Score Ranking 0x088BEF70, Edit 0x088D41B0, mode 10 0x0881749C. Mode 12 (NETWORK) copies 0x9FC bytes of settings to 0x0951C0D0. GAME + 0x88 two players, + 0x89 a mode with its own task, + 0xBF the variant |
| 0x0888C85C / C90C / C9B0 / CA5C | MODE MENU cursor down / right / up / left (wrap round the column or row, skip disabled modes). The menu's direction bits are Capcom's: 1 right, 2 left, 4 down, 8 up |
| 0x0888CC78 | auto-save error question, Yes / No (0x09523C60 + 9 = cursor), called by 0x0888D2B0 (still translated) |
| 0x0887C4CC | sound effect (a0 = 0, a1 = id, a2 = 0xC0): 0x38 cursor, 0x39 choose, 0x3A, 0x2F back |
| 0x088DD5D0 | vertical list menu (a0 = context, cursor at +0x2E; a1 = items; a2 = slot mask): returns 1 chosen, -1 back. Network menus share context 0x09523980: called from 0x088D85C4 (network MODE MENU: VS MODE, TEAM BATTLE, VARIABLE BATTLE, DRAMATIC BATTLE), 0x088D86D8 (SINGLE, LEAGUE, TOURNAMENT), 0x088D8790 (Dramatic: HOST, GUEST) |
| 0x088EC074 … 0x088EC724 / 0x088D6BC0 / 0x088D6D3C / 0x088E3B8C / 0x088E3BEC / 0x088E3DB0 | the network screens (`network/menu.c`, `network/screens.c`): the menu rows (11, one per row id, text and number from 0x08A3F75C / 0x08A3EA34[menu + 47 × 11], the chosen row's bar 0x088D6D74); the menu's backdrop (bars at row + 56 with + 57, the dark panel with + 58, shorter when 0x088DD114 ≥ 2 in a session of kind 2 / 3); the text's black backdrop (+ 61); the message box's panel (colour 0x08A3EC44[+ 4 set]) and its opening and closing by 12 rows a frame (+ 20, done at 120: + 23). All draw with 0x0880E788 (a0 - a3 the rectangle, t0 colour, t1 depth), the screen's width 384 (WIDE NATIVE: 480) |
| 0x088DD734 | horizontal value adjust (a0 = value, a1 = max): option screens |
| 0x09524A28 | network task's yes/no dialog ("Save SYSTEM DATA now?"): +0 = 0xFF and +2 = 2 while up, +1 cursor (0 Yes, 1 No). Handled at 0x08833700; the task state (s0 + 6) becomes cursor + 2 when chosen |
| 0x088331E4 | "confirm pressed" check for a slot (0x80, or 0x280 in two-button mode) |
| 0x092E2B88 | menu/screen objects: 32 × 0x94 bytes, handler table 0x08A25AA0 by +0x5B (run from 0x08887AFC) |
| 0x08E75A18 | texture list per object layer (+0x36), 4 bytes each: {entries, count}, an entry 12 bytes with +8 the page table entry. An object's page (+0x3C) is an index into its layer's list (0x0881036C selects it with 0x089E0EA4), not 0x30 + page as such. The OPTION MODE buttons' layer 0x12 lists 0x30 - 0x34 |
| 0x08B0C334 | texture page table, 0x18 per entry: +0 texture, +4 RAM copy, +0x14 description (+0 index, +0x18 format, +0x24 / +0x28 width / height). OPTION MODE tile pictures: page 0x32 (GAME OPTION 0, BUTTON CONFIG 32, SCREEN SETTING 64, EXIT 96), 0x33 row 128 (SAVE/LOAD); MODE MENU tiles 0x30, 0x31, 0x33 (176 × 31 at 32-pixel steps) |
| 0x09512770 | objects of another system: pools of 0xC0-byte entries (+0 active, +1 shown, +2 kind, +3 type, +0x12 x, +0x16 y up from the bottom), made from the top down: 0x08822EAC (32, kind in a0), 0x08822EE4 (pool from 0x09514AB0, 16); 0x0882196C sets an animation, 0x088215C4 steps and draws. The option BUTTON CONFIG's attack pictures are kind 0x93 types 0x24 - 0x2A (handlers 0x08A380EC: 0x088BB104, 0x088BB268), animation 0x08A38010[value] |
| 0x088B8ED0 | pause menu BUTTON CONFIG (task: 0x088BA028 once a frame, context 0x08B02E24: +0 - +2 each player's row 0 - 11, +4 the player from 0x08E75910 + 0x59). Input 0x088B8FC4 / 0x088B90E4 / 0x088B9208 (players 1 - 3; up / down 0x088B9CEC, left / right 0x088B93BC through 0x088B9B30), drawing 0x088B9790 (rows 16 apart from 0x18), attack pictures kind 0 types player × 8 + 1 + row (0x088D0D64, animation 0x08A3CC78[value]), green bar kind 3 type 5 (0x08888CC0, rows from 0x08A2620C) |

The yes/no prompt at boot ("Do you wish to begin the game without auto-loading?") is a different dialog.

## Network battle protocol (recorded with A3MX_NETCAP=1)

Lobby groups: VERSUS, LEAGUEVS, TOURNAVS, TEAM, LEAGUETM, TOURNATM, DRAMATIC, VARIABLE.
Group "VERSUS" (P2P matching, mode 3) or "DRAMATIC" (parent mode 1 with children mode 2), matching
port 555, hello/request data 4 zero bytes. After matching the game leaves the lobby group, joins a
group named from the players ("9B413301") and, after a wait counter at **0x09523984** (about 600
frames, 940 in Dramatic Battle), opens PTP streams on port 1025. VS: the guest connects to the host.
Dramatic Battle: every PSP listens and connects to the next one in a ring 0 → 2 → 1 → 0; data that
must reach everyone is passed round the ring. All PTP traffic goes through 0x088DF988 (send) and
0x088DFAC0 (receive); the message layer is 0x088E0CC8 / 0x088E11C0 and the sync state machine is
around 0x088E3860 (words at 0x08A3EB98).

| Message | Meaning |
|---|---|
| 0x1AC3C501 | sent once by the side that accepted the stream |
| 228 bytes | settings block (checksum word, button layout, member list); the host's has byte 30 different |
| 0xE198DE71 / 0x53201336 / 0x7F035D72 | sync request / answer / go; who asks alternates; a receiver skips words it does not expect |
| 0x1CE14355 | phase marker, sent by both sides; afterwards the guests ask for the sync |
| other words | lockstep input: low 16 bits the raw PSP buttons, high 16 bits the frame counter (+2 per frame); each side sends its own input to every neighbour, several frames per packet |

Dramatic Battle also uses PDP port 1026: an 84-byte member list from the host (MACs and roles), then
a roll call `AC 00 sum 94 type 00 step 00` (sum = 0xA3 + type + step) that everyone repeats about
every 21 frames until all report the next step.

Names in the network screens are drawn with sceFont: the host's from the system nickname
(sceUtilityGetSystemParamString 1), the others' from sceNetAdhocctlGetNameByAddr, into a
256x32 4-bit buffer one character at a time (GetCharInfo, then GetCharGlyphImage_Clip).

After a network match, CONTINUE / SELECT / EXIT is run by 0x088E9AE0 (context 0x08E75910: +0x16
cursor, +0x14 timer from 1200, then EXIT). Only the host takes input, from the local pad; a guest
(0x09523980 + 0x2B = 2 or 4, see 0x088D5E7C) waits for the host's choice.

## Select screen players (offline)

Each player object (the fighter objects above) runs its select cursor from 0x088945C0 only while
**+0x338** is set; 0x08894140 sets it from the players present (0x08E75910 + 0x35, bit per side)
when the screen starts, and Dramatic (mode 8) / Variable (15) hand it back and forth (0x08894950,
0x08895530). A player who presses Start later joins through 0x0883465C (+0x154 = 3, +0x35 |= side)
but its +0x338 stays 0, so on the PSP the joiner was frozen: hooked to switch it on. Cursor input
comes from 0x08896AA4 (slot by side +0x151). In offline Dramatic Battle the boss (fighter 3) has
player number 0.

The Survival and Free Battle select screen (code 0x088A2xxx - 0x088A6xxx, context 0x092E1228) reads a box's
buttons from fighter +0x334's +0x16A (held) / +0x16C (last frame's): 0x088A5174 finds that fighter,
0x088A507C / 0x088A5100 read it. +0x334 is set when the screen starts (0x088A6DF4 ...) to the player who
started, so one player picks every box; hooked for the Dramatic kinds. Each fighter 0-2's
+0x16A is the held word of slot +0x307 (= +775), copied each frame by 0x08820E50. The objects' states
(+4): 1 character, 2 chosen, 3 ISM, 7 speed; Survival Dramatic goes 1P character, 2P character, ISM,
speed. 0x08E75910 + 2 is the game's phase: 0 MODE MENU, 1 select screen, 2 VS screen and battle.
Free Battle's kinds, fighters on the select screen (player numbers 0 - 3 = fighter number there): Arcade
0, 1 (2 and 3 off); Team 0, 1, starting in state 0 (team size), then 1 (characters); Variable and Dramatic
0, 1 (the team) and 2 (the opponent; 3 unused); R.Dramatic the starter (0 or 1) and 2, 3 (the opponents).
In R.Dramatic the boxes' +775 (the slot whose word is in +0x16A) is 0, 255, 1, 2: the box that reads pad k
is the one whose +775 is k, among all four. Turn order (player 1 started): starter's character and ISM,
then the partner's character (Variable / Dramatic), then the opponents' character and ISM, then the
starter's speed (state 7 / 8). Boxes measured on the screen: Arcade / Team 1P 99.5 and 2P 379.5 at 43
(fixed); R.Dramatic's opponents 379.5 and 429.5 (player 1 started) or 49.5 and 99.5, at 72.
0x088A1548 (a0 = 0x08E75910) runs once a frame there and draws SPEED: with 0x0880A6CC in font 3 (x 0x78,
y 0xC2, colour from 0x08B02716). Text coordinates are 384 x 224, scaled to the 480 x 272 screen; font 3 is
about 10.6 units a letter. Box centres (screen): Survival 1P (50, 72), 2P (100, 72); Free Battle 4 to the
left. In Free Battle the opponent's box is fighter 2, with player number 2 on the select screen (0 in the
fight).

Dramatic Battle's select screen (mode 8): per player, display tasks with a1 = the player: box 0x0889961C,
portrait 0x0889B0A4 (its set-up 0x0889B15C), sprite 0x0889A818, name strip 0x0889BFA4, and more (0x08899744,
0x08899AC8, 0x08899D28, 0x0889AA6C, 0x0889B2AC, 0x0889C23C); they run only while the player's bit is in
0x08E75910 + 0x29 | + 0x39. Their side (task +0xB: 1 left, 0 right) is `side ^ 1`, except in modes 8 and 15
where it is (0x08E75910 + 0x35) & 1 for everyone: the team's side (player 1 present: left), so a player 2
joining player 1 was drawn over player 1. The tasks of a kind run through one entry each (a0 = the task, its player
at +0x5C, which calls the task's state handler from a table): 0x08899558, 0x08899A80, 0x0889A7C8 (sprite;
also the ISM banner), 0x0889B048 (portrait; also the ISM column), 0x0889BAB0, 0x0889BF30 (name strip;
also the ISM banner), 0x0889E434, 0x088A712C, 0x088A7694, 0x088A78E0, 0x088A7CB4, 0x088A8038, 0x088A81FC,
0x088A8404 (tables 0x08A2A8A8, A8CC, A994, A9F8, AA94, AAD4, B0A0, BB08, BB4C ... BC00, BC40; the first
nine are in `src/core/select/display.c`; 0x088A81FC / 0x088A8404 also step +82 by 0x80, wrapping at
2560, and 0x088A8404 ends the task (0x088231C8) unless GAME + 196 has bit 0x80). The ISM panel's parts take their sides when they start, some from the team rule and some
from the player's side: with player 2 started and player 1 joined, the banner went left of its column.
In Dramatic Battle the player's state after choosing a character is 0.3 (+4 = 0, +5 = 3), then 2 (ISM). 0x08896AA4 (new presses) / 0x08896B18 (held) give a box its
buttons: in modes 8 and 15 both boxes read the starter's slot. The cursor goes to the other box at 0x0889494C
(modes 8 and 15). A joiner's box (+0x154 = 3) waits in state 0.0 with +0x338 = 0 until then; the waiting box
sits at (149, 47) on the screen whichever player started. The select screen runs once a frame at 0x08894214
(a0 = 0x08E75910). Free Battle's boxes when player 2 starts: the team on the right (1P 379, 2P 429), ENEMY on
the left (96); Survival's: 1P 379, 2P 430.

The 2D library (used by the text and many screens): 0x089E0CF4(a0 = texture list {descriptors, count}),
0x089E0EA4(n) picks descriptor n (12 bytes: ?, ?, page index into 0x08B0C334), 0x089E1618(a0 = {xy, colours,
uv, n}, a1 = n, a2 = flags (0x80000000 textured), f12 = layer) adds a primitive to the frame's list
(0x089E44EC; 0x08E55C40 + 0x8000 per buffer, count at 0x08E65C40), which 0x089E4408 draws layer by layer, 0
to 23 (from 0x089E47C4, the frame's render). Vertex x, y are in the text's 384 x 224 space (+0x30, -8 added).
Decompiled (0.163.0, `syslib/draw2d_draws.c`, `syslib/draw2d.c`): 0x089E1950 (textured vertices: a0 16-byte vertices x, y, depth in the first one's +4, u +6, v +8, colour +12; a1 n, a2 texture, a3 blend, t0 effect), 0x089E10D8 (flat vertices: 12 bytes x, y, depth +4, colour +8; a2 the record's +8), 0x089E1618 (the quad list above). Each takes its record and vertices from the frame's arena (0x089E40C0) and queues them by depth (0x089E44EC, kinds 0 flat, 1 textured, 2 quads); colours ABGR to ARGB. A textured record (28 bytes): +0 vertices (16 bytes: u, v, colour, x, y), +4 palette entries (0x09525E08's base + 32 × the texture's palette number), +8 pixels, +12 blend / flags, +16 count, +20 / +22 size, +24 the pixel kind's group (kinds 5 - 6: 0, 7 - 8: 1, else 2, or 3 with bit 16 of the kind word), +26 effect. Textures: 24-byte records at 0x08B0C334 (+0 pixels: 0x089E155C, +20 their 68-byte info at 0x08B12334: +4 palette (0x089E1234 sets it; 0x089E1464 through a descriptor with D_DIRECT), +24 kind, +36 / +40 size).
Text is queued by 0x0880A6CC into 0x092DF240 (96 entries of 16 bytes) and drawn by 0x08812520 (or 0x0880B098):
fonts' advance / height at 0x08A03CE6 (font 0: 8 x 8, 1: 8 x 16, 2: 16 x 16, 3: 12 x 12), colours (top,
bottom vertex colour) at 0x08A03D04.

Battle setup after a select screen is 0x0882E380 (a0 = 0x08E75910). +0x39 holds a bit per player who
finished choosing (set by 0x088954E0, but only for the player who finishes second). Arcade (mode 0)
always takes the opponent from the ladder (0x0882FEB8: ladder table 0x09517988, writes the opponent's
+0x152 character, +0x173, +0x182, +0x56); other modes branch on +0x39 == 3 for player against player.
After a two-human Arcade match won by a player on a different character, the game shows that character's
profile and reason for fighting (input polled by 0x0882BB68 with mask 0x83F0).

Mode identification: game-mode byte 0x08E75982 (= 0x08E75910 + 0x72; MODE MENU ids: 0 Arcade, 2 Training,
3 World Tour, 4 Entry, 7 Survival, 8 Dramatic, 9 Final Battle, 12 Network, 14 Edit, 15 Variable,
16 Free Battle, 17 R.Dramatic, 18 VS 100 Kumite). Survival's kind: 0x092E1228 + 0x4F (1 Arcade,
2 Original, 3 Boss, 4 Dramatic, 5 Variable, 6 R.Dramatic, 7 R.Dramatic with lives, 8 Infinity).
Free Battle's kind: 0x092E1228 + 0x9F (1 Arcade, 2 Team, 3 Variable, 4 Dramatic, 5 R.Dramatic).
Fighter layout seen: 1-on-1 modes fighters 0-1 (player numbers 0, 1); Dramatic fighters 0-2 with the
boss as fighter 2 (player number 0); Variable fighters 0-2 with fighter 0 tagged out as CPU.

The fighter button reader 0x08864DFC picks the held word by mode: TRAINING the fighter's +362; modes 0xD / 0x13 slot +0x307; the Variable modes (15, Survival kind 5, Free Battle kind 3) slot 0 if player 1 is present, else slot 1, for every fighter (tag: one player plays whoever is in); otherwise slot 0 for player number 0 and slot 1 for any other.

Pause: 0x08828AF4 (a0 = the battle, a1 = a fighter on screen, called for each) pauses when Start is newly pressed on the slot in the fighter's +775; the pausing player is 1 << +775 in a0 + 0x59. A tagged-out fighter is not checked. A computer fighter's slot (its player number) also pauses, so an unused pad can pause.

## The C library (0x089E6000 onwards)

Newlib, plus Sony's libraries (sceGu graphics, SAS / ATRAC glue, thread helpers) between
0x089E6000 and about 0x089F3000. Decompiled ones are in `src/core/libc/`.

| Address | Function | Notes |
|---|---|---|
| 0x089F3224 / 0x089F32C8 | atexit / exit | table at `_impure_ptr` + 0x148 |
| 0x089F3374 / 0x089F339C / 0x089F33C0 | memalign / malloc / free | on `_impure_ptr` (0x08AD84DC) |
| 0x089F33E4 - 0x089F3540 | memcmp, memcpy, memset, strcmp, strcpy, strlen, strncpy | byte at a time |
| 0x089F35A0 / 0x089F3604 / 0x089F3670 | round digits up / strrev / itoa | for the float formatter 0x089F370C |
| 0x089F3E94, 0x089F40E0, 0x089F569C, 0x089F5820 | printf family | to decompile |
| 0x089F69F4 - 0x089F7938 | the heap: extend top, malloc_r, free_r, malloc_trim_r, memalign_r | Newlib mallocr.c, MALLOC_ALIGN 16 |
| 0x089F7BD4 / 0x089F7C10 | __malloc_lock / unlock | interrupts off; depth 0x08E758D8, saved state 0x08E758DC |
| 0x089F8E30 | _sbrk_r | calls the game's _sbrk 0x08804618; errno 0x09526410 |
| 0x089FAEC0 onwards | soft-float / 64-bit helpers | called from all over (0x089FB928 78 callers) |

Heap state: bins at 0x08AD8588 (bin_at(0): `fd` is top, `size` the bin-block bitmap; bin_at(1) the
last remainder); trim threshold 0x08AD8990, top pad 0x08AD8994, sbrk base 0x08AD8998, peaks
0x08AD899C / 0x08AD89A0, sbrked 0x08AD89A4.

The game's own allocation wrappers: 0x089E04EC (memalign + memset 0: aligned, zeroed) and 0x089E0540
(free), used by tasks and loaders all over the game.

## Input

| Address | What |
|---|---|
| 0x088051BC | pad read, once a frame (decompiled: `src/core/input/pad.c`) |
| 0x08AD8FD0 | SceCtrlData read this frame |
| 0x08AD8FE0 | buttons the game uses (stick folded into the d-pad past ±64; not while HOME / HOLD) |
| 0x08E75900 | the raw buttons, before the stick is folded in |
| 0x088E3660 | buttons -> buttons, applied last (to identify) |

## Tasks (decompiled: src/core/task/)

The game is a few tasks, each a PSP thread, run in turn once a frame by the main thread. Exactly one
runs at a time: they hand the CPU over with sceKernelWakeupThread / sceKernelSleepThread.

| Address | What |
|---|---|
| 0x08804AF8 | start-up (module_start's thread): the exit callback (0x08804A88), the main thread (id at 0x08E75904); then it only sleeps |
| 0x08804B84 | the main thread: set-up, task 0 = 0x088056A8, task 1 = 0x0880775C (the loader); then per frame: input, the scheduler pass (unless 0x08A02DE8, set while exiting), the frame finished (graphics), sound, the controller read |
| 0x08805374 | the scheduler pass: the 8 slots of `Task { u16 state, u16 wait, entry, thread }` at 0x08AD8FE8; state 1 start (a new thread: prio 0x6B, stack 128 KB), 2 wait `wait` frames, 3 has run, 4 resume; the slot being run in 0x08E75C40 |
| 0x088054C8 / 0x088054F0 | start a task in a slot / the running task waits N frames (every task loop goes through it) |
| 0x08805530 / 0x08805564 / 0x08805614 | the running task ends / kill a slot / the running task restarts at a new entry |
| 0x088056A8 | task 0's first entry: the boot screens (table at 0x08A02EB0, screen number at 0x08E75910) |
| 0x0888B398 | the title task: title screens (table at 0x08A26BA4: title, four attract demos, cycle, PRESS START, on to the MODE MENU), and a button press ending the attract mode (0x0888B92C / 0x0888BA08) |
| 0x0880AA74 / 0x0880ABD4 | start a fade task in slot 3: to black (0x0880AB04) / from black (0x0880AC18); a float level at 0x08E75B9C, 1/16 a frame; GAME + 0x5D is set while one holds the slot |
| 0x08A05888 | an s8 the program never writes (0 in the shipped game): a build option; with it set the boot screens would hold instead of setting up |
| 0x088233EC | the fight loop (task 0 in a fighting mode, `fight.c`): per pass: the frame counter GAME + 0x20 (not while GAME + 0x59 / 0x8A / 0x91 halt it), frame skip 0x088235C0, the fighters' step 0x08820C94, then 0x088D7FF4, 0x088DBC7C, the network step 0x088E3FF0, the stage effect 0x088859C8, the fight's frame 0x08823674 (0x08828C40 on screen 0, else 0x088238B4), the network text 0x088D80D8. It passes again without waiting while GAME + 0x24 is 0 or the frame is skipped |
| 0x092E1228 | BATTLE: +0 stage number, +22 game speed (& 15), +23 this frame skipped, +45 the speed applies, +52 a skipped frame done, +56 the fighters' order in modes 13 / 16 / 19, +159 Free Battle's state. Skipped frames: 0x08A0E09C[speed] has a bit per frame (GAME + 0x20 & 31) |
| 0x08833B6C | the battle task (task 2): per frame, unless GAME + 0x59: each fighter's CPU routine 0x08833BD4 (from 0x08A0F8B0[fighter + 340], skipped with GAME + 0x88, for a human fighter (+336) and in Final Battle for slots not in GAME + 0x35), then 0x088347DC (CPU common step, or Free Battle's 0x08832678 / Survival's 0x08832898) |
| 0x088E3550 | the network is up (0x09523920 + 0x30 or + 0x25) |
| 0x08828C40 | the fight's set-up (screen 0 of a fight, `fight.c`): game state defaults, the round's flags, three random numbers into BATTLE + 33 / 34 / 80, fighters 1 and 2 started (0x088236C8: slot, held buttons, the party at 0x09517A28 / 0x09517A50), CPU fighters for the slots not in GAME + 0x35 (all of them in Training): +336 = 2, +340 = 3; the game speed BATTLE + 22 from 0x08A0E748[GAME + 0x30]; Dramatic and Variable set BATTLE + 90 (2-on-1) and + 56 = 3; the round time (0x08836538: 0x08A0F9E0[GAME + 0x49]) |
| 0x088238B4 | the fight's screens after 0: 0x08A0E0DC[GAME + 2] (game, battle). 0 by mode (0x088238E8: Survival 0x0882BEA0, mode 16 0x0883087C, else 0x08823970), 1 0x088938C8, 2 steps by GAME + 4 (0x08A0E0F8), 3 by mode (0x08823A50), 4 0x0882B5FC, 5 a mode's end (0x08823B28), 6 quit (0x08828148: sound off, 0x088325DC), 7 0x08828F60 (rounds), 8 0x0882429C, 9 steps by GAME + 6 (0x08A0E180), 10 0x0882462C (steps 0x08A0E190), 11 0x08827B98 (steps 0x08A0E2E0), 12 onward 0x08823D3C / 0x08829460. Decompiled: 0, 1, 2, 8, 9, 10 (0.15.0); 3 (the continue countdown), 4 (GAME OVER), 6 (back to the MODE MENU), 11 (the win screen) (0.16.0); 7 (a round starts: 0x08828F60) (0.17.0); 5 still translated. Several of the mode routines read the third and fourth argument registers as the screen leaves them |
| 0x08821368 / 0x08820BE0 | a random number / the generator: a Mersenne Twister (624 words at 0x08B01564, index at +2496) |
| 0x088D5E44 | a network battle (mode 12, or 0x09523980 + 34) |
| 0x08820DE8 | the fighters' pads (the fighters' step, `fight.c`): each fighter's pad slot (+775) from 0x08A0E024[BATTLE + 154] (4 bytes each; the fourth fighter -1), then for the first three last frame's held buttons (+364) and this frame's (+362) from 0x08A0E074[slot] (pointers to each pad's held word, pad + 4) |
| 0x088D7FF4 | a network battle's input step (`fight.c`): the next message (0x088DC018 / 0x088D5680), or with one pending the local pads emptied (Cancel kept in 0x09523980 + 33) |
| 0x08823BEC / 0x08823C60 | each fighter's per-round reset; in Arcade a non-playing slot's 0x354 bytes at 0x09358528 + slot · 0x354 cleared |
| 0x08823D08 / 0x088303B8 | the round's step by BATTLE + 59 (0x08A0E10C) / each fighter's round step (0x08831558) |
| 0x08834888 | a CPU fighter's label (fighter + 412 into 0x08A0F858: x offset, text) |
| 0x08831558 | a fighter's round behaviour (+371, from +386): 2 where World Tour (+440), Free Battle, a network battle or a human fighter (+439) asks; character 10 by chance in Kumite and Survival's stage 8; else from 0x08A0F434[character + 42 · group], the group by BATTLE + 56, the slot (+337), BATTLE + 79 and mode 17. +430 = character 10 with behaviour 2 |
| 0x08823970 | fight screen 0 for most modes: step on, the fight's state cleared, 0x08821F9C; a continuing match (0x088D7C1C) also 0x088E2304 |
| 0x088938C8 | fight screen 1: modes 0, 8, 9, 15, 17, 18 (and 1 in a continuing match) step from 0x08A27128[GAME + 4]; others 0x088A0664 (reads a3) |
| 0x0882B204 / 0x0882B5FC | Arcade's screens 3 and 4: steps from 0x08A0EEE4 / 0x08A0EEF8 by GAME + 4, then the object lists and the end of the frame |
| 0x08837690 / 0x088379B8 / 0x08887AFC | the object lists (`src/core/object/lists.c`): 0x20 objects at 0x09512770 (0xC0 each, routines 0x08A0FDC8), 0x10 at 0x09514B70 (0xC0, 0x08A101F0), 0x20 at 0x092E2B88 (0x94, active +90, type +91, 0x08A25AA0); the loop counter is GAME + 66 |
| 0x0880B6CC | the end of a screen's frame: the text pass (0x0880B7BC, 0x0880EBF8) unless the frame is skipped, then the sprites finished (0x088224DC, or 0x088225EC while halted) |
| 0x0880B7BC | the text pass (`src/core/object/frame.c`): 40 calls in a fixed order, the HUD and text layers; 0x0880C080 (n) draws the third object list's objects on layer n by kind (+88 & 0x3F: 0x0880F4FC, 0x0881032C, 0x08810754, 0x0880F820, 0x08810128), 0x0880BCBC (n) a layer's queued sprites (counts 0x092E2488[4], entries 0x092E2490 + n · 128; 0x092E2690 / 0x092E2698 while GAME + 0x91), each drawn by 0x0880C308; 0x08812520 is hooked (selectscreen.c) |
| 0x0880BBD8 / 0x0880BD90 / 0x0880BFAC | more sprite queues by layer (`frame.c`), each like 0x0880BCBC: counts 0x092E22F8 / 0x092E2898 / 0x092E29F8, entries 0x092E2300 + n · 96 / 0x092E28A0 + n · 64 / 0x092E2A00 + n · 64; while halted 0x092E23C0 / 0x092E2920 / 0x092E2AC0 and entries 8 bytes on |
| 0x0880BE64 | one queued sprite per layer: flag 0x092E29A8 + n, entry 0x092E29B0 + n · 4 (halted 0x092E29D0 / 0x092E29D8) |
| 0x0880DB78 | the fight's overlay object at 0x092E51C0 (+0 active, +2 shown), skipped while 0x08E7602C or BATTLE + 36: layer 0 0x0880DC88 (the bottom: super / ISM bars), layer 1 0x0880DC08 (health bars), 0x0880DE2C (guard marks, stun fill), 0x0880DF98, 0x0880DFC8; its 0x40-byte elements drawn as pictures by 0x0880E038 or as shaded rectangles by 0x08810B74 (all native: `src/core/object/hud.c`) |
| 0x0880C308 | a queued sprite (`src/core/object/sprite.c`), a tree: +52 and +48 drawn first, then itself into the draw state 0x08AD9320 (+80 / +82 position, y from 0xF0 - +22; anchor 0x0880E6E8; +56 / +60 flips from +11; +48 colour from +160..163; +85 from +168; +44 from +24), drawn by 0x08A04B48[+148] (a0 draw state, a1 sprite), with 0x089E0C4C (1 / 0) around it when +169 and not 0x08E759F8; then, unless +8 = 3, +44 and the next (+40). Nothing is drawn while 0x08E7602C. +86 = 5 sets +164 |
| 0x0880E6E8 | a sprite's anchor: kind +14 (anchor kind 2 first adds +38 · (0x092E5F78 + 28) >> 16) moves the position by 0x08A04014[kind] (- x at +18, + y at +22); +15 shakes it by BATTLE + 74 |
| 0x0880F4FC / 0x0881032C / 0x08810754 / 0x08810128 | object kinds 0, 1, 2 (`src/core/object/draw_kinds.c`) and 4 (translated, no scenario reaches it): a plain rectangle (0x089E10D8), a textured one (texture 0x08E75A18[+54], palette +60, uv +64 / +76, per-corner uv at +68 / +80 when +88 & 0x80; 0x089E1950), a set of kind-1 parts (+132: 12 bytes, last has +8 set; each drawn as a kind-1 object built on the stack), a shaded rectangle (0x089E0F0C, f12 depth). Kind 3 (0x0880F820) builds a shape of many polygons, also unreached. Corners from +6 / +10 by anchor +3, +12 / +14 / +24 / +26, through the float scale 0x08E759E8 / EC (flipped, +89: F0 / F4) and offset 0x08E75A04 / 0C; colours +36 / +42 / +48 (4 corners), alpha +136. Depth 0x08AE03B8[draw state + 44] |
| 0x0880EBF8 | display timers: 0x200 slots at 0x092E8000, each a chain (+0 next) counted down at +15, unlinked when it runs out |
| 0x088224DC / 0x088225EC | the sprite counts reset for the next frame (with a0 = 0 three more), and 0x092E29A8 - AF / while halted, only 0x092E2898 - 99 |
| 0x08828F60 | a round starts (fight screen 7): the round's state cleared (BATTLE + 8 the round number from GAME + 0x4C, + 9 from 0x08A0E098[GAME + 0x2F], + 10 = 0x3B); World Tour takes the fight's kind from 0x09517A78 + 904 (1, 5, 2, other); modes 13 / 19, Survival, Free Battle (by + 159), 17, Kumite (+ 72 = 99), Training (0x0884A07C), mode 6 (a random stage of 37 from 0x08A0E750); otherwise a continuing match (0x088D7C1C or GAME + 186, or GAME + 0x39 = 3) keeps fighters' + 352 modulo 100; then 0x08823BEC, 0x0883206C, 0x08823D08, 0x088303B8 (game, battle) |
| 0x0883206C | the round's kind (`fight.c`, BATTLE + 59, with + 85 / + 104 / + 106 / + 109): early (GAME + 74, BATTLE + 61, GAME + 146) 3 for modes 13 / 19 or a continuing match, else 0; World Tour (GAME + 137) from 0x09517A78 + 904 / 910 / 940; a fight under way (BATTLE + 79: 7 Survival's pair from 0x095179F8[BATTLE + 20], 8, 6, 4 / 5, the 0x1E stage); otherwise by the fight's number BATTLE + 20: 4 → 4, 8 → 5, 9 → 6 or the character's boss (0x08A0F64C, checked by 0x08830384) as 2, and boss 0x1E as 1. The me / other fighters by GAME + 57 bit 0 |
| 0x0889562C / 0x08895BD4 | screen 8 sub-screens 0 / 1 (`fight.c`): wait while BATTLE + 61 / 159 / 90 / 79 (and some modes), then start the win (winner by GAME + 57: + 411 bit 0, voice 0x0882E110 (+338), pose 0x08813AC4 (+338, +376), text 0x109) and run 0x08A27284[GAME + 10] / 0x08A2729C[GAME + 10] (the second called with a1 = the routine) |
| 0x088246DC | screen 10's frame offline (`fight.c`): the round's clock (BATTLE + 28 seconds, + 29 ticks, + 30 rate, + 78 between seconds), GAME + 59 counted unless BATTLE + 52, the round's steps, the objects' steps (halted: 0x0888D64C, 0x088D08E8, 0x088D2B5C), 0x088289A4 / 0x08828B88, 0x0881DF10, the end of the frame. 0x0882485C is the network version (translated) |
| 0x0881DF10 | every fight frame's effects (`fight.c`): BATTLE + 74 shake (BATTLE + 35 counts down, odd counts shake by count >> 2), fighters' + 591 gathered at 0x08B01560 by BATTLE + 56 (1: fighters 1, 3, 4; 2: 2, 3, 4; 3: 1, 2, 3), camera layer + 123 = 15 unless BATTLE + 36, then 0x0881D1A8 |
| 0x088E30FC / 0x088DBC7C | the network's part of every fight frame (`fight_network.c`): packets at 0x09523920 handled by 0x08A3EBB8[packet + 212], the session failing after 1200 frames (+16 = 0x81001005), the fight halted (GAME + 0x59 / 0x91) while + 49; the network text 0x09523980's steps 0 - 6 by + 0 |
| 0x08823B28 | fight screen 5, a mode's end (`fight.c`): BATTLE + 69 (set by 0x0882AE20, from 0x088271DC once Arcade's final fight, BATTLE + 20 = 9, is won; 0x0882B394 also sets it after a continue at fight 9 with BATTLE + 85 clear) 0 / 1: the first frame 0x088162FC, 0x08815870, 0x089E6050 (2), the next starts the ending task 0x089DE0E8; otherwise 0x088D1634. Forcing BATTLE + 20 = 9 before a fight makes its win end Arcade (`arcade_ending`) |
| 0x08828AF4 | a fighter's pause check (`fight.c`, wrapped by `hooks.c`): pad PADS + 44 · fighter + 775; not while GAME + 0x59 or the player (+337) is barred by GAME + 135; pressed 0x8000 (Start) pauses (GAME + 0x59 = the pad's bit); a pad whose +0 word is 0 pauses too, with GAME + 138 and 0x08822BB0 |
| 0x0888CC78 | the save error question's Yes / No (`mode_menu.c`): cursor 0x09523C60 + 9 (1 Yes, -1 No), up / down with sound 0x38, cancel (0x100) → -1 (sound 0x2F), confirm (0x8080) → the cursor (sound 0x39) |
| 0x08894040 / 0x08894138 / 0x08894214 | the character select screen (`src/core/select/screen.c`): its step (start once GAME + 6 is 0, then the frame), the start (BATTLE + 90 or frame & 0xFF = 7: fighter + 0x338 on for the players in GAME + 53, sound 0x124), the frame (cursors via 0x088945C0, player 2 first when BATTLE + 90; names from 0x09523454 (network, 208 per side, 3 × 0x3C) or the six slots at 0x09519588 (0x354 each), text 0x08A27148 / places 0x08A27178, font 9, blinking on frame & 3; done when (GAME + 57 \| + 41) = GAME + 10: GAME + 4 on, + 43 = 1, + 72 = -1, frame \| 0x100, team modes copy + 53 to + 57 / + 41) |
| 0x088945C0 | a select cursor: while fighter + 0x338, state 0x08A271D8[+4] (me, other); states 0 - 3 step by +5 through 0x08A271EC / 0x08A27264 / 0x08A27258 / 0x08A27270; state 7 0x0889494C hands the cursor to the partner in modes 8 / 15 (GAME + 41 = 3); 0x088954E0 finishes a choice (GAME + 10 and + 57 bit 1 << slot, BATTLE + 0 = the character, 0x088969FC) |
| 0x08894644 … 0x088969FC | the select cursor's states (`src/core/select/cursor.c`; fields in `select.h`). State 0, the character: enter 0x08894644 (cursor to 0x08A270B7[character] = column, row), move 0x08894768 (on an entry's box from 0x08A26FC2 → +127 = 1-6; attack buttons 0x3F0 choose, directions move, a random box draws), grid 0x08897008 (7 × 7 s8 at 0x08A26F60: character, -1 empty, 0x40 random box for side bit 0, negative network-only boxes), random 0x08894A84 (pool 0x08A271FC of 38, hidden ones via SYS + 73 + n and 0x08A27222; ISM drawn from 0x08A27228), chosen 0x08897344 (entry copied to 0x09358528 + slot × 0x354 from the six at 0x09519588 or the network's at 0x09523454; SELECT extras; colour by button 0x20 → 2, 0x40 → 4, 0x80 → 1, 0x100 → 3, 0x200 → 5, flipped (^ 1) if the other player has the same character and colour), wait 0x08894990. State 1, the play style (+438: 0 NORMAL, 1 MAZI (+428 = 1), 2 SAIKYO (+385 = 1), 3 CLASSICAL (+431 = 1, ISM decided), 4 (+373 = -1; offered only to Final Bison by 0x088A4F1C, and masked out by 0x0889507C)): enter 0x08894FC0, choose 0x0889507C (styles offered 0x088A4F1C, by mode), chosen 0x088951DC, wait 0x08895248. State 2, the ISM (+386: -1, 0, 1): enter 0x08894C74, choose 0x08894D40, chosen 0x08894E5C (Chun-Li 4 ↔ 0x12, Sodom 6 ↔ 0x14 by ISM), decided 0x08895564, wait 0x08894F4C. State 3, the speed: enter 0x08895338, choose 0x088953CC (GAME + 20 low byte; BATTLE + 22 = 0x08A2727C[it + GAME + 118 - 1]), wait 0x088954A0. Counted by 0x088969FC: SYS + 174 + character × 8 + ISM × 2 (ISM 2 for an entry). Fighter + 78 / + 424: chosen / done bits (1 character, 2 ISM, 4 style, 8 speed); +82 the step's timer (0x258 to choose, network; 0x20 shown) |
| 0x088A0664 … 0x088A5B38 | the Survival / Free Battle select (`src/core/select/battle_select.c`): steps by GAME + 4 from 0x08A2B5E4 (0 the start's sub-steps by GAME + 6 from 0x08A2B5F4: 0x088A08E4, 0x088A0ADC, 0x088A0CE4, 0x088A0D44, 0x088A51A8; 1 0x088A12C8; 2 the frame 0x088A13F8; 3 0x088A1F98). Layout BATTLE + 56 (0 two players, 1 / 2 player 1 / 2 against FIGHTER_3 + 4, 3 two against one). Cursors by fighter + 4 from 0x08A2B7D8 while + 824, called with (fighter, other, list, list) (lists 0x09517A28 / 0x09517A50 by GAME + 53). Text colour 0x08B02716 from 0x08A2B608[mode]; titles 0x08A2B630; SPEED: 0x089FF444 and 0x08A2B688; stage 0x089FF44C ("STAGE:") and 0x08A2B428[GAME + 193], hidden by GAME + 195; entry names 0x08A2B698 at 0x08A2B6B0. Players expected done 0x088A1D30. Cursor states by fighter + 4 (steps by + 5): 1 the character 0x08A2B84C (0x088A2870, 0x088A29B4, 0x088A315C), 2 the play style 0x08A2B918 / modes 13-19 0x08A2B924 (0x088A34A8, 0x088A35E4, 0x088A373C), 3 the ISM 0x08A2B930 (0x088A382C, 0x088A3914, 0x088A3B70), 4 0x08A2B948 (0x088A3F98; flag 0x10), 5 0x08A2B960 (0x088A4410, team kinds only; flag 0x100), 6 the difficulty 0x08A2B954 (0x088A4210, 0x088A42E0: GAME + 190 0-7, 0x088A43BC; flag 0x80), 7 the speed 0x08A2B93C (0x088A3D0C, 0x088A3DE8: GAME + 124 bit 0, 0x088A3E80: BATTLE + 22 = 0x08A2B3E0[GAME + 124 + GAME + 118 - 1], 0x088A3EF8; flag 8), 8 the stage 0x08A2B96C (0x088A45B8, GAME + 194 = shown; 0x088A4650: GAME + 193 0-38, BATTLE + 24; 0x088A4760; flag 0x40), 9 done 0x088A47A0 (BATTLE + 0 / + 100 = 0x08A2B3E6[stage - 1], or [rand & 63] for RANDOM). A cursor's list (0x09517A28 / A50): + 0 last member, + 1 member now, per member + 3 character, + 6 ISM, + 15 box, + 18 entry. Fighter + 112: rows the mode skips; + 362 / + 364 the driving pad's held buttons now / before (0x088A5174 picks the fighter). Boxes 0x088A60F8 (fighter, which): places 0x08A2B4C4 (36 bytes per side: heading, then rows), headings 0x08A2BA48 (by side; + 8 the ISM names by ISM + 1; + 20 modes 13 / 19; + 40 Free Battle by box), colours 0x08A2BA78, two-digit buffers 0x08A2BA7C (five per side), rank names 0x08A2B5B0; labels "ISM" 0x089FF564, "WIN" 0x089FF568, mode 1's record " V:" / " S:" / "SS:" / " P:" / "VITAL" 0x089FF56C on (fighter + 433 - 437); style line 0x088A4D30 ("MODE", names 0x08A2BA34 by + 438), difficulty line 0x088A2578 ("DIFF", names 0x08A2B820 by GAME + 190), mode 6 / TEAM's lines 0x088A2480 (0x08A2B810, team size + 441). Free Battle's whose-turn 0x088A5600 by BATTLE + 159. Grid 0x088A6A10: boxes 0x08A2B378 (s8, 0x40 + kind for a random box, < 0 none), locks 0x08A2B3A9 (-1 open). Start: 0x088A08E4 (entry boxes 0x08A29A28, 6 bytes each), 0x088A0ADC (0x088A6C74 per fighter; display tasks 0x088A4874: kind 0x47 from 0x08A2B996 / 0x08A2B978), 0x088A0CE4, 0x088A0D44; end 0x088A1F98 |
| 0x0889472C | a character barred (GAME + 148 / + 152, bit per character) |
| 0x088D7C1C | a continuing match: NETWORK (mode 12) or GAME + 146 (`fight.c`) |
| 0x09358528 + 0x354 n | (0.127.2 / 0.128.0) the entry each side plays as, or EDIT MODE edits (n 0, 1): +0 in use, +4 - +7 level - 1 (the total, X-, A-, V-ISM's; 31 = Lv 32, MASTER), +8 total EXP, +0xC / +0x10 / +0x14 X- / A- / V-ISM EXP (u32, at most 9,999,999), +0x26 - +0x2E the five STATUS values (ATTACK, SC ATTACK, DEFENSE, GAUGE, STAMINA; s16), +0x30 - +0x38 their limits. World Tour adds the fight's EXP (0x09517A78 + 920) after a win and raises one level at a time |
| 0x092E3F10 / 0x092E43A8 | fighters 1 and 2's health (s16). Set to 1 at a round's start, the next hit is a KO (the `arcade_match` scenario does this with `--poke`); held at 1 through the KO, it stalls the KO sequence. BATTLE + 46 and 0x09524A68 hold the round's starting time, not the running clock |

## Step dispatchers, text and small helpers (decompiled 0.61.0)

**Step dispatchers** (`src/core/object/step.h`, `steps.c`). Objects, fighters, effects, tasks and screens keep
their progress in step numbers (a routine number, then steps within it: usually the bytes at +4 to +7 of
the object; fighters also use +128, +236, +488 and +692), and each level is run by a 13-instruction
function that calls `table[step]` with the arguments it was given. The program has 1,160 of this exact
shape; the 268 the scenarios run are decompiled, one line each with the step read and the table. The
handler and the table are left in a1 / a2 (or a2 / a3), which some handlers read.

| Address | What |
|---|---|
| 0x0880A6CC | text(string, font, x, y, colour) (`src/core/text/queue.c`): takes the first free of 96 requests at 0x092DF240 (16 bytes: +0 used, +1 font, +2 colour, +3 kind = 7, +4 x, +6 y, +8 string, +12 cleared); returns the request, or 0 when the queue is full. Drawn and emptied by the text passes 0x0880B098 / 0x08812520 |
| 0x0880A3C4 | a draw depth (`src/core/stage/depth.c`): u16 at 0x08A03B10 + column × 4 + row × 2 (a0 row, a1 column) |
| 0x08861D5C / 0x088622C0 / 0x088623BC | a fighter's held directions, fighter + 752 (`src/core/fighter/buttons.c`): left / right unless up or down is held; left / right; down |
| 0x088639C0 / 0x0886A2D8 | what a fighter pressed this frame, fighter + 760: the six attack buttons (0x3F0); SELECT (0x4000) as 0 / 1 |
| 0x088D7CE0 / 0x088D5E7C | a network battle (mode 12 or 0x09523980 + 34) whose session has started (+ 42 = 1) / that waits for the host's choice (+ 43 = 2 or 4) (`src/core/network/state.c`) |
| 0x088D7E80 / 0x088D7E90 / 0x088D7F18 / 0x088D7F28 | the network state 0x09523980: + 59 read; + 60 cleared (the end of every frame); + 8 read (the session's failure); + 267 read, setting + 61 when it is set |
| 0x088E3FE0 | 0x09523960 + 25 cleared |
| `src/core/empty.c` | 40 functions that only return (steps with nothing to do, routines compiled away) |
| 0x0881E49C / 0x0881E4E4 | the camera's step right / left (`src/core/stage/camera.c`): layer + 34 moved by a1 (5 at most; a1 negative for left); answers the new x, or the limit (+ 70 right, + 68 left) once past it, leaving the stored x for the caller to correct |
| 0x0881EB78 | the higher of two fighters' y (+ 22) into `*a2` |
| 0x0882196C | an object's animation started (`src/core/object/animation.c`): + 28 = the entry, + 74 - 77 = its first four bytes, + 152 = 0 |
| 0x0882D95C | a fighter recorded in a trail buffer (`src/core/fighter/trail.c`): (fighter, buffer, index): u32 [index] = fighter + 28 (animation), s16 [+ 512] = x, s16 [+ 768] = y, u8 [+ 1024] = facing (+ 11) |
| 0x0888A1B0 / 0x0888A1EC | falling objects (0x94 bytes, `src/core/object/drift.c`): x (+ 4) += + 104, wrapping to 128.0 (256.0 for type + 92 = 0x11) at 0 or less; y (+ 8) += + 108, back to 0 at 240.0 |
| 0x088593D8 / 0x088622CC | fighter + 697 = the opponent (+ 92) is to the right, noted only when more than 24 apart; the fighter faces away (+ 697 ≠ facing + 11) (`src/core/fighter/state.c`) |
| 0x08859C10 | a fighter's slide: + 690 frames left, x moved by the s8 at 0x08A190F7 + frames, forward by facing |
| 0x08861E94 | up held (+ 752 & 8) and nothing halting (BATTLE + 13, + 14, GAME + 38) |
| 0x08863384 | the other side's first fighter (by + 337 bit 0) into `*a1` and `*a2` |
| 0x08834604 | Start pressed this frame on the pad of the fighter's side (0x08E75BA0 + 12, or + 56), unless a1 + 6, a0 + 43 or a0 + 40 |
| 0x0887BA84 | a fighter in routine 1, step 0 (+ 4, + 5) whose part (+ 6) is not 3, 5, 7 or 8 |
| 0x0885971C, 0x08872994, 0x08873D30, 0x088741C8, 0x0887BD00, 0x088347B4 | fighter fields not named yet (+ 366, + 248, + 722 - 748, + 270 / + 272 / + 296, + 251 / + 262 / + 528, + 412): see `state.c` |

**Objects' shared steps** (0.63.0, `src/core/object/motion.c`). The 0xC0-byte objects (and fighters, which begin
the same way) keep x and y as 16.16 at + 16 / + 20, speed at + 96 / + 100, acceleration at + 104 / + 108, a
goal at + 112 and the target being worked towards at + 114, a timer at + 82, the floor's y at + 132, the
owner at + 88, and frame data at + 296.

| Address | What |
|---|---|
| 0x08862004 | x, y by speed, speed by acceleration; 1 while y + frame data byte 3 is above the floor |
| 0x0889CE64 / 0x0889CEA4 | x / y by its speed, the speed by its acceleration; 1 once the speed points away from the target |
| 0x0889E704 | y by its speed, wrapped into 0 to the height in + 76 / + 77 |
| 0x088ADA3C / 0x088ADA8C | left, braking to speed 2.0 (then substep on, timer \| 0xC00) / left while the timer's high byte counts down |
| 0x088BBB88 / 0x088BBDC8 / 0x088BBBBC | right by 4 to x 48 / down by 2 to the floor (then timer 150, step on) / the timer counted down, step on at 0 |
| 0x0889E674, 0x0889F01C / 0x0889BE20 / 0x088B1454 / 0x088B2634 | waits on GAME + 20 (negative), + 22 (high byte), + 20 bit 15, + 20 bit 8 before aiming at the goal or stepping on |
| 0x0887DA58 | (object, table): the owner's place and facing, plus the table's s8 pair for the owner's frame (frame data byte 9), x mirrored |
| 0x0887DF88 | (object, n): animation 0x08A24120[n] started |
| 0x08887C24 | the object's corner colours (+ 36, + 42, + 48, four bytes each) from the 15-bit colour 0x08A25B38[BATTLE + 102] |
| 0x08809A08 | four u16 into the next of 64 entries at 0x092D9EF0 (index 0x092D9EED) (`src/core/misc.c`) |
| 0x088232B0 | a record cleared, its kind (+ 8) set |
| 0x088939AC | the mode is neither 8 nor 15 |
| 0x088ABA0C | once GAME + 16's low byte reaches 7: object + 17 on, 0x08B02800 = -0x180 |
| 0x088AC4D8 | the fighters' layer + 123 bits 0 - 2 from an object's + 78, + 79, + 80 |

**Drawing, animation and the camera's layers** (0.64.0).

| Address | What |
|---|---|
| 0x088216FC / 0x08821780 / 0x08821828 | an object added to a sprite queue at its layer (+ 9), both sets of entries and counts (`src/core/object/frame.c`): the single queue; the layers' queue (not while BATTLE + 36, unless object + 72); queue D (not while BATTLE + 36) |
| 0x088215C4 | an object drawn: + 1 = 1, then the drawer 0x08A0E080[+ 8 - 2] |
| 0x088219B0 | an animation's frame (`animation.c`): + 74 counted down; at 0 the next entry (8 bytes: + 0 frames, + 1 flags, + 4 picture, + 6 s16 entries to the next), + 152 = the picture changed; an entry with flag 0x40 ends it (+ 75 = -1) |
| 0x08821330 | 0x08A0E05C[object + 14] |
| 0x0883771C | a fourth object list (`lists.c`): 0x09515770, 42 of 0xC0, routines 0x08A10040 by + 2 |
| 0x08819BBC / 0x0881EE84 | callback tables run each frame unless BATTLE + 37 or + 52: 8 entries of 0x14 at 0x095177C8 (routine at + 16), 12 of 0x18 at 0x09517868 (+ 20) |
| 0x0881E058 / 0x0881E148 | a background layer's x / y from the camera's travel (0x092E88A0 + 32 - + 8, less 0x092E5F78 + 112 for x) × rate / 16, plus the layer's + 8 / + 12 and + 80 / + 84; + 59 = 8 or 12, + 58 = 4 or 0 by the limit + 40 / + 44 (`src/core/stage/camera.c`) |
| 0x0881E7DC | two fighters' span: the least x - (+ 232) and the greatest x + (+ 232) |
| 0x08822FE4 | an object made (`pool.c`): the first free one looking down from a0 through a3 of them, kind + 2 and type + 3 set, the pool's free count (*t0) one less |
| 0x0880E150 | a sprite's picture drawn as a grid of cells (a0 draw state 0x08AD9320, a1 the sprite, a2 the picture: +0 cells, +4 columns, +5 rows, +6 / +8 origin, a3 its base, t0 a flag): by the flag and the sprite's +164, one of 0x08810D84 (16-pixel cells from the picture cache, 16 to a page, uv 0x08A04BE0), 0x088112A8 (32-pixel, 4 to a page, uv 0x08A04C60), 0x088117D0 (16-pixel, each cell its own palette and texel cell) and 0x08811BCC (32-pixel, the same). A cell is 3 bytes (0xFF empty; the last: bit 7 / 6 flips, bit 5 blends) and is drawn unless it starts at or right of draw state + 20 or at or left of minus its width (+12 / +16); scaled sprites (+87) have 1.2 times wider cells. WIDE NATIVE: the left limit is -96 in all four (Rickow's patch had it in 0x08811BCC only); with `sprite_grid_wide_edges` set, each row's last cell is drawn again out to both margins (the ROUND band, FIGHT's translucent box). `src/core/object/sprite_grid.c` has all four; 0x0880E150 itself is in `object/sprite_cache.c` (0.161.0): with t0 set the cells' own palettes (0x088117D0, or 0x08811BCC when the sprite's +164 is set), otherwise the draw state's +84 palette by the sprite's +12 (0: the first non-empty cell's flags & 0x1F; 1 / -2: the sprite's +13; -1: both added; 2 and over, under -2: kept), then the picture from the cache (0x0880EB84), cached first (0x0880E9E0 + 0x0880EE34 / 0x0880EFB8) |
| 0x0880E9E0 / 0x0880EE34 / 0x0880EFB8 | (0.161.0, `object/sprite_cache.c`) the picture cache filled: 0x0880E9E0 counts the non-empty cells from the base it is given (columns × rows + 1 of them), takes ceil(cells × 128 (× 4 with +164) / 2048) free pages of the 512 at 0x092E6000 (16 bytes: +0 next, +4 the picture's +0, +8 texture, +12 the sprite's +86, +13 palette, +14 in use, +15 frames wanted), chains them, lists the first at 0x092E8000 with +15 = 8; short of pages it runs 0x0880EBF8 and looks again, seven passes, then waits for ever. 0x0880EE34 (16-pixel) / 0x0880EFB8 (32-pixel) unpack each non-empty cell's tile(s) into the pages, 16 / 4 to a page (draw state +64 counts them, +68 the 32-pixel cell's quarter), placed by 0x08A042EC[i] (swizzled 64 × 64 4-bit page), between 0x089E155C (a texture's pixels) and 0x089E1234 (written, with the palette). Tile sets: 0x092D9D40[+86] is a table of u32 offsets from itself, tile n at entry n; a 32-pixel cell n is entries 4n - 4n + 3 |
| 0x088D2B64 | (0.161.0, `object/sprite_cache.c`) a 16 × 16 4-bit tile LZ-unpacked (128 bytes out): eight tokens to a flags byte, bit 0 first; flag 0 a literal byte; flag 1 a byte hl: h = 0 the next byte l + 1 times, else l bytes copied from h back by the table 0x08A3E600[(dst & 7) × 16 + h] (h 1 - 7 along the row, 8 - 15 the row above); the write steps by 0x08A3E680[dst & 7] (1, then 25 after a row's 8th byte: rows 32 bytes apart, as in a page). Also the save and boot messages' pictures |
| 0x0880C4C8 / 0x0880C598 / 0x0880C70C / 0x0880CAA8 / 0x0880CF60 | sprite drawers 0, 1 / 2, 3 (as 0, picture number at +84), 6 (as 1, pieces from +156) and 11 (`object/sprite_drawers.c`; a0 draw state, a1 sprite): the frame is (+28) + 4 (bit 15: nothing), pictures from 0x08E75AD8[+86] (12 bytes; each with a nonzero +10 goes on into the next), through 0x0880E150 with +170 / +171 copied to the draw state's +86 / +87. Drawer 0: one picture. Drawers 1, 2: pieces from 0x092E3E98[drawer - 1] (6 bytes: x, y, picture; bit 15 last, bit 14 not drawn), drawn last first at the sprite's place plus their x, y. Drawer 11: pieces from the sprite's +156, all at the sprite's place, a piece with a nonzero x at half alpha (the after-images of ROUND / FIGHT). WIDE NATIVE: bands continued (ROUND, FIGHT's after-image box, GAME OVER, the continue bar); a row of one piece at even steps (FIGHT FIGHT, KNOCK OUT) gets a piece past an end at the 4:3 edge; the continue count (kind 13 type 3, digits 572 + d / 582 + d) its earlier numbers; the map's beam (kind 19 type 2) scaled copies behind it in the margins |
| 0x0880C7D8 / 0x0880C930 / 0x0880CC08 / 0x0880CCEC / 0x0880CE74 / 0x0880D0F4 / 0x0880D68C | (0.162.0, `object/sprite_drawers_more.c`) sprite drawers 4, 5, 7, 8 / 9, 10, 12 and a fighter's extra picture. Drawer 4: u16 entries from +156 at the frame (bit 15 the last), pictures drawn while x is -31 - 415 (the last -15 - 399), each next 16 right (left when +11). Drawer 5: 8-byte pieces from +156 (x, y, picture, +6 palette kind, +7 palette), last first, through a stand-in sprite on its frame (+12 / +13 the piece's, +86 / +164 the sprite's). Drawers 7, 8 / 9, 10: as 0, 1 / 2 (tables 0x092E3E98[drawer - 8]), 3, with the cells' own palettes (t0 1) after 0x089E0CF4(0x08E75A18[+86]). Drawer 12: as 6, each piece placed by 0x0880D214, one picture each. 0x0880D68C (from 0x0880D62C): the fighter's animation frame's record (+416's +16, by the frame's +8, 12 bytes) with +6 set picks (s16 entry of 0x08A03D60, s16 x offset) at +416's +32; the entry's +4 a picture of list 5 at the fighter's place moved back by the offset, flipped by +11, colour 0xC0000000, palette 0x20, 32-pixel cells. None reached by a scenario: drawers 4, 8 / 9, 10 (checked by pokes) |
| 0x0880D468 / 0x08811FF4 | sprite drawer 14 and the mask layer's cells (`object/mask_layer.c`, 0.99.25): the text pass's mask layer (512 x 224 texels at *0x092E22E4, cleared to opaque black by the screen's setup, drawn by 0x0880F160) gets holes (texel 0) where a picture's 16 x 16 cells have mask bits (32 bytes a cell, table 0x092D9D40[sprite + 86]; cell 3 bytes: number, flips; 0xFF empty); cells taken at x -16 - 383, y -16 - 223, rows 1 - 16 below the cell's top. Drawer 14: pieces at the sprite's +156, last first. Drawer 13 (0x0880D3B0, translated) uses it too: the attract mode's name rows and fighters' outlines. WIDE NATIVE: x -64 - 447, the left margin's texels at the rows' ends (464 - 511), drawn there by 0x0880F160 |
| 0x0880C1AC / 0x088108D8 / 0x0880C208 | the text pass's three text boxes (0x092E3E08, 0x30 bytes: +0 in use, +1 shown, +10 depth index, +14 first glyph, +26 x, +30 y, +35 characters, +36 string: an s8 line offset, characters, 0 = new line 16 lower; 8 × 16 glyphs from texture row 0x50) (`object/text_boxes.c`); the super finish's backdrop (BATTLE + 36 set, kind BATTLE + 43 not 0 / 11 / 12: picture 0x08A04B2C[kind] from 0x08E75AD8 + 68, through 0x08811BCC) (`object/super_backdrop.c`) WIDE NATIVE (0.99.22): the backdrop's vertical and speed lines (kinds 3 - 5) mirror their side cells out, the other kinds are drawn whole 1.25 times over-sized about (192, 112) |
| 0x0880E434 / 0x0880D848 / 0x0880D8C8 / 0x0880D988 | the wipes' flat shapes (`object/shapes.c`: a0 place +0 x, +2 y, +44 depth index; a1 shape, quads from 0x08A042C8[a1] ending 0xFFFF (4 corners: top left, top right, bottom right, bottom left; a shape is a third of the screen, 128 wide; shapes 0 - 2 X, 3 - 5 A, 6 - 8 V; WIDE NATIVE: a quad's edge on or past the 4:3 side gets a rectangle out to the screen's side), colour 0x08A04B88[a1 / 3] with alpha 0x08A04B98[a2], blended unless a2 = 7; drawn three side by side by 0x0880D5B4, faded by 0x0880DA78); the single object 0x092E5100's six slots (`object/single_draw.c`: +0x20 - +0x70, kind = top four bits of the slot record's +4: 4 / 0xB a picture 64 left and 16 above the slot from the list 0x08E75AD8 + 28, 0xA the fading shape): the logo between the VS screen and the fight |
| 0x088BC164 | the attract ranking screen starts (`object/ranking.c`, 0.119.0): table 0x08A05AA8 + cycle (0x09358400) × 0x2F8 into 0x09525DE8 (8 tables × 38 records of 0x14: +0 score, +4 name, +8 character, +9 colour, +14 kind 0 - 5, +15 new; 6 / 7 the entries', written by 0x08892A98, never shown by the game), palettes by +14 % 3 from 0x09335A00. Title band: kind 0x23 types 6 / 7, animation 0x08A38474[+14], pieces 0x08A38208 (letter pictures 0x2A X, 0x2B Z unused, 0x2C V, 0x2D A; 0x2E "-ISM") |
| 0x08885A44 | the logo between the VS screen and the fight starts (`object/screen_steps.c`, 0.118.0; the single object 0x092E5100, type 0xD): six slots from 0x08A257B8 (x, y, +10, +11, an animation from 0x08A25758; below 12 the wipe's shapes, + 0 / 3 / 6 by ISM), the logo's palette 0x08A25826 + 0 / 0x20 / 0x40 into palette 0x1E, by the ISM (X -1, A 0, V 1) of fighter 3 (BATTLE + 56 = 3), 2 (BATTLE + 48) or 1. An entry (I-ISM) plays as its own ISM; `extensions/i_ism_display.c` gives it a yellow I (shapes 9 - 11 of its own) and a gold palette |
| 0x0880E388 | a colour dimmed by the fade: each of R, G, B less (0xFF - level), the level from 0x092E11A0[owner + 13] or 0x092E1220; not for objects with + 85 |
| 0x0880EB84 | the picture cache (512 pointers at 0x092E8000): the entry in use (+ 14) with the same data (+ 4), + 12 and + 13; + 15 = 8 |
| 0x0882D6FC / 0x0882D794 | fighter 1's / 2's trail frame (`fighter/trail.c`): the place (0x09523CA0 / 0x09523C9E) on by one, 0 - 127, and the fighter recorded there |
| 0x0888D8BC | the clock's digits from BATTLE + 9 (the round's clock as shown) |
| 0x0883727C | fighter + 485 = 0 - 3, the worse of the clock (under 80 / 60 / 40) and health + 112 (under 112 / 72 / 32) |
| 0x08859238 | fighter + 508 = the distance to the near edge of the opponent's box |
| 0x0886A1E4 / 0x0886A264 | a punch and the same-strength kick changed together this frame (+ 760 \| + 762 = 0x90, 0x120, 0x240) with + 366 ≥ 72, for V-ISM (+ 386 = 1) / among the changes, with + 764 bit 1 |

**A fighter's input, script and hits** (0.65.0).

| Address | What |
|---|---|
| 0x08859650 | a fighter's input for the frame (`fighter/state.c`): + 752's left / right swapped when facing left (+ 11); + 760 = bits that came on against last frame (+ 754), + 762 = bits that went off, + 666 = bits that came on in any of the last three frames (+ 754, + 756, + 758), + 290 = the turned bits; + 764's left / right swapped by + 697 |
| 0x08877564 | the fighter's script run: handler 0x08A22498[+ 489 & 0xF](fighter, value), each given the last one's answer, until the budget 0x08B0268E is used up |
| 0x0886EDA8 | a fighter's move routine 0x08A1BFF0[+ 656, or + 670 while + 669]; then + 657 = + 656 |
| 0x088772C0 | a fighter's routine 0x08A22488[+ 484] unless BATTLE + 14 or + 788; + 506 held to 255 |
| 0x08862F28 | (fighter, opponent, push): the opponent's x less the push while the fighter is in routine 1 step 1 (conditions on + 537, + 73, + 541, + 239 and the opponent's + 713, + 73, + 596) |
| 0x08864140 | the wall jump check: characters 4, 7, 0x12, 0x1C, 32 above the floor, + 238 the wall touched (1 / 2), moving into it, holding away |
| 0x08862B84 / 0x088632C4 | the partner / both leading fighters in routine 1 step 6 |
| 0x0885911C | fighters whose frame data byte 1 is clear clear + 570 / + 571 on the fighters across |
| `fighter/hit.c` | 0x08830384 (one of 48 flags at + 400), 0x08872174, 0x088723D4, 0x08872540, 0x08872CD8, 0x08873054 (damage less for the fighter ahead on health), 0x08873448, 0x0887347C, 0x08874C90, 0x08877F44 (back to routine 1), 0x08864620, 0x08864D40 (+ 13 from 0x08A19622 by layout and side), 0x0886DC3C. The hit's working record is 0x09358410 (+ 24 the other fighter, + 44 a flag) |
| 0x0881E760 / 0x0881EB14 | the camera's span / height routine for a pair of fighters, from 0x08A09438 / 0x08A09458 by which of them has + 579 (left out) |
| 0x08854C10 / 0x08886E18 | object lists 5 and 6: 0x09512170 (8 of 0xC0, routines 0x08A16D18), 0x092E3E08 (3 of 0x30, 0x08A259F8) |
| 0x08823304 | list 3 emptied (0x1280 bytes at 0x092E2B88; free count 0x095176F9 = 32) |
| 0x0888D64C | the object at 0x092E51C0 each frame: its routine 0x08A26CB0[+ 2], then + 6 counts frames, + 8 every fourth, + 9 every third |
| 0x0888DA7C | an object's two parts (+ 12, + 32) run through 0x08A26CBC |
| 0x088A96B8 | a sequence writing GAME + 16's low byte from 0x08A2C536, timed by 0x08A2C1A8 and 0x08A2C20A (state 0x08B02840 / 44) |
| 0x0888BB24 | three lines of text: 0x089FEFE0, 0x089FEFF4, 0x089FF014 |
| `object/motion.c` | BATTLE + 44 is the fight intro's counter: 0x088560EC (at 2), 0x088562A0 / 0x08857550 (at 1), 0x08856650 (5 on), 0x08854F10 (sets it to 2); also 0x08854ED8, 0x0885661C, 0x08857D70, 0x08857E24, 0x0887E10C, 0x0887D990, 0x08881E2C, 0x08899430, 0x0889995C (an 8 × 8 grid), 0x0889BD9C, 0x088A0464, 0x08887018 |

**Pools, clears and the screens' objects** (0.66.0).

| Address | What |
|---|---|
| 0x08822E74 / 0x08822EAC / 0x08822F1C / 0x08822F54 | an object made (kind, type) from the pool of 8 (0x09512170), 32 (0x09512770), 16 (0x09514B70) or 42 (0x09515770); free counts 0x095176F2 / F3 / F5 / F6 (`object/pool.c`) |
| 0x0882319C / 0x088231C8 / 0x0882324C | an object freed to the pool of 8 / 32 / 42 (+ 8 = 3 / 4 / 6) |
| 0x08823278 / 0x088233BC / 0x08823074 | a record freed (count 0x095176F8); a list-3 object freed (0x095176F9); the first free of the 12 callbacks taken |
| 0x0880E998 | the picture cache's 512 entries (16 bytes at 0x092E6000) emptied |
| `reset.c` | clears: BATTLE (0x08822D04), fighters 3 and 4 (0x08822C4C), 0x092E51C0 on (0x08822B60), 0x092E5100 (0x08822A64), the text queue (0x0880A87C) and two more queues (0x0880A8B8, 0x0880A8F4), 0x092DCA40 filled with 0xFF (0x0880A39C), 0x08E76068, 0x08E86E20 |
| 0x0881D488 | the stage's three bytes from 0x08A09310 into + 122 of the layers 0x092E8800, 0x092E88A0, 0x092E8940 |
| 0x088192C0 | the stage's own routine, 0x08A0893C[stage], if any |
| 0x0881E64C / 0x0881EA10 / 0x0882D5D8 | by layout (BATTLE + 56): the camera's span routine 0x08A09428, its height routine 0x08A09448, the trails' routine 0x08A0F1A4; the usual ones are 0x0881E688, 0x0881EA4C and 0x0882D614 (fighters 1 and 2; trails at 0x09523CA8 and + 0x480) |
| 0x0887A10C | a script command read: the word into fighter + 488, the place after it into + 528, the budget 0x08B0268E up by one; a command whose high byte is -1 goes to 0x0887A154 |
| 0x0887B504 / 0x0887B7CC | a fighter's own routine (+ 416 → + 84); + 480 - + 484 reset and the + 484 routine run |
| 0x0895CD24 / 0x0895F2E8 / 0x0895FD00 / 0x0895FDB0 | Cammy's own routine (character 0x16: + 416 → + 84, set up by 0x0895BEEC from 0x08A858C4; reached through the CPU's script commands): by + 236 from 0x08A85984; routines 23 and 24 step by + 7 from 0x08A85C10, whose states 19 and 20 (`network/screens.c`) give 0x0895FF6C the screen's width (WIDE NATIVE: 480) once she is far enough from her opponent. In the scenarios a CPU Cammy only ran routine 4 |
| `object/screen_steps.c` | the screens' objects wait on their fighter's flags at + 424 (bits 1, 2, 4, 8: 0x08899DC8, 0x0889A194, 0x0889ADFC, 0x0889A478, 0x0889A728, 0x0889C604), start animations from 0x08A27744 (0x0889CDC8, 0x0889CDF8) and 0x08A28950 (0x0889CE34), and move to their targets (0x0889B888, 0x0889BE88, 0x08899514) |

**The fight's intro, character routines and script commands** (0.67.0).

| Address | What |
|---|---|
| 0x08854CD0, 0x08854F94, 0x08855EEC, 0x08856168, 0x08856364, 0x08856520, 0x08857364 | the intro objects' routines (`object/intro_steps.c`): the handler for + 4 from 0x08A16D40, 6D64, 6E58, 6E78, 6E94, 6EB4, 6FAC; while GAME + 38 the object goes to step 2 |
| 0x08857AC8 | an owned object's routine 0x08A17110[+ 4](object, owner) unless BATTLE + 36 |
| 0x08856058, 0x0885609C, 0x0885612C, 0x088562CC, 0x0885757C, 0x088575C8 | the intro's moves in x: until past a place or out of (into) a range, then the goal + 112 and the next step |
| 0x08854E78 / 0x08854F54 | falls to y 128 (intro stage 1) / drops by 24 to y 288 (intro stage 3) |
| 0x08855D44 / 0x08855D80 | an owned object made from the pool of 8; (object, layer, x, y) placed |
| 0x0885F838, 0x08863918, 0x0885B7D4, 0x0885C1EC | a character's own routines, from the table fighter + 416 points at: + 76; + 80 (after + 564 = 0); + 64 (after the countdowns + 638, + 643, + 542); + 88, or + 92 while + 373 |
| 0x08864494 | characters 0x11 and 0x13 swap when bit 0 of + 627 asks (the table's + 140 list is called) |
| 0x08861DE4 | the walking speed: + 96 from the character's pair in the table at + 704 (forward unless back is held), by facing |
| 0x08878A20 / 0x08879D98 / 0x08879FC4 | script commands: nested (depth + 501, handler 0x08A22598[+ 490]); its end; bits into + 544 for fighters above a level (+ 375) |
| 0x08877258 | a chance by level: table[+ 375] & (1 << random 0 - 31) |
| 0x08837238, 0x088591F4, 0x08872950 | once a frame for all four fighters: 0x0883727C, 0x08859238, 0x08872994 |
| 0x088590E4 | the hit record's first word (0x09358410) = a random one of the 32 words at 0x08A18FC0 |
| 0x088988FC | a fighter's display side: 0x08A2A116 by layout and side |
| 0x08822F8C | one of the three 0x30-byte objects made (list 6) |
| 0x0882E0D0 / 0x0882E110 | the fade back to full; BATTLE + 102 (the stage's colour number) from 0x08A0F1C4 |
| 0x08836E60 / 0x08836E90 | the s16 at 0x09524A68 changed, and held to 0 - 255 |
| `object/screen_steps.c` | objects report arriving with their bit (by type) in GAME + 20 (0x0889E6A8, 0x0889F894, 0x0889EBFC, 0x0889F050); 0x0889CF90 sets a y motion from 0x08A2A148; 0x0889610C drops the top layer (0x092E8800) to y 256 |

**Random numbers, the director and damage** (0.68.0).

| Address | What |
|---|---|
| 0x08820B7C | the random numbers seeded (`misc.c`): a Mersenne Twister, 624 words at 0x08B01564 (then its index, u16 at + 2496); word i = 1812433253 × (last ^ last >> 30) + i; GAME + 64 = the last word's low half |
| `object/director.c` | the record at 0x08B0274C that directs a sequence of screens: handlers by its + 2 (0x08A2C5A4), + 8 (0x08A2C5BC, C5E4, C644, C768) and + 16 (0x08A2C738), and by GAME + 4 (0x08A2C23C) and the high bytes of GAME + 16 (0x08A2C59C) and + 22 (0x08A2C664, C670); scroll records 0x08B027E0 and 0x08B02810 |
| 0x08872C50 | damage by the other fighter's ISM: a fifth less for ISM 1, a fifth more for the rest (not ISM 0, not for hits with byte 19 = 2; 127 at most), one less while + 308, never under 1 |
| 0x088732E0 | a value scaled by + 644: ×2 for 1, + ¼ for 2, + ½ for 3 |
| 0x088721B8 | which way the one hit falls (+ 134): the attacker's facing, away from the attacker (hit byte 11 bit 7), by the screen's half (2), or turned by the byte |
| 0x08872368 / 0x088724C0 | + 575 = 3 / 2 / 1 / 0 by + 637, + 73 bit 7, 0x088723D4; a hit by an object (+ 8): + 661, + 537, BATTLE + 28 - + 30 |
| 0x08862D88 | a fighter's ISM data: seven words from the character table's + 20 list by ISM, into + 128 (the pointer), + 208 - + 224, + 200, + 300 |
| 0x08812FD4 | the character number for display: 4 → 0x12 and 6 → 0x14 with a negative ISM; 0x15 with + 373 while BATTLE + 59 = 2 |
| 0x08879D1C | a script's block skipped: words passed over (0x7600 opens a nested block, 0x7602 closes one) to the close that ends this one |
| 0x08859AD8 | + 555 walked through its row of the table 0x08A1FD5C as + 557 counts down |
| 0x08823338 | an object made in the third list (kind + 91, type + 92) |
| 0x08822C84 / 0x08822AEC | the three layers cleared; a fighter's steps and work fields reset |
| 0x08836A3C | the s16 at 0x09524A68 grows on a timer: + 8 every 1920 frames, or + 2 every 640 while GAME + 137 |
| 0x08819020 | the save question's cursor (0x09523C69) shown by an object |
| 0x088550E8 / 0x0885515C | intro objects: settles at y 128 (intro stage 4); bounces by the table 0x08A16D88 |

**The CPU's scripts and the versus screen's objects** (0.69.0).

| Address | What |
|---|---|
| 0x0887B1B8 / 0x0887C25C | a script picked for the CPU from its character's lists; the pick at random |
| 0x0887A350 | the CPU's script restarted from where it was kept (+ 512, first word + 504); a command whose high byte is -1 picks a new script first |
| 0x088771DC / 0x0887B48C / 0x0887B648 | the CPU acts; its wait set; a script word unpacked |
| 0x08822AA8 | every fighter's steps reset |
| 0x088D55D0 | the network record (0x09523980) cleared; 0x088D5ECC, 0x088D7C4C, 0x088D7EA0, 0x088DD81C, 0x088DC080 are its small steps |
| 0x088AA6B0 / 0x088AA890 / 0x088AA950 | three more of the director's routines |
| 0x08899AC8 / 0x0889A818 / 0x0889B0A4 / 0x0889BFA4 | an object's substep handler run with its fighter, only for a side marked in GAME + 41 or + 57 (tables 0x08A2A8DC, 0x08A2A9A4, 0x08A2AA08, 0x08A2AAE4) |
| 0x08897D78 / 0x08898308 / 0x0889E5FC | arrives in y / x (at once while BATTLE + 81) and stops on its target (+ 114); the y one sets bit 2 of GAME + 20, the last its bit by type |
| 0x088993C8 | two speeds until + 32 reaches 0, then its bit (by + 10) in GAME + 22 |
| 0x0889A754 | lit (+ 12 = 0) and nudged 4 towards the middle while GAME + 20's low byte names it |
| 0x0889C6A0 / 0x0889BEC4 | a row: y from 0x08A2AB4C, animation 12 or 14 by side; animation 4 or 5 by side, or 8 |
| 0x0889EF1C | handler by substep (0x08A2B164); objects with + 10 = 2 scroll down, round from 96 to 0 |
| 0x0888D71C | 54 parts of 0x40 bytes slide while + 4 counts down: those in use up, the rest down |
| 0x088958C0 | + 22 counted down, then the second record shows fighter 1's or 2's character (bit 0 of + 57) |
| `object/screen_steps.c` | 0x0887E094, 0x08885950 (a part animated), 0x08886EE4 (a counter started), 0x08887BBC, 0x08889E80, 0x08889E00, 0x088BBF48 (a marker follows), 0x088B2C8C (the third list fades out); `intro_steps.c` 0x088551D0 waits, then intro stage 5 |

**The pools emptied and more of the screens' objects** (0.70.0).

| Address | What |
|---|---|
| 0x088222C4 / 0x08822934 / 0x088229CC / 0x08822444 / 0x0882222C | the five pools of 0xC0-byte objects emptied (`pool.c`): 8 at 0x09512170 (list 3), 32 at 0x09512770 (4), 16 at 0x09513F70 (7), 16 at 0x09514B70 (5), 42 at 0x09515770 (6); free counts 0x095176F2 - F6 |
| 0x0880A028 | the queues beside the ring (0x092DA0F0: three rows of eight words, 0x8C bytes at 0x092DA1B0) emptied, and five 0x800-byte buffers from 0x092DA240 |
| 0x088156FC | the current 216-byte record (number at 0x08E76084, records from 0x08E76088) partly cleared and 0x08808424 run with 5 |
| 0x088DF288 | a record's eight-character name (+ 0xB0), or the default at 0x08A3EB78 |
| 0x08877BC4 / 0x08879C8C | the CPU's wait set, then its script read on (or 0x08877F44 with + 506); a block left at its close or its 0x7601 |
| 0x08877148 / 0x0887BAD8 | two questions of a fighter's frame (characters 4, 7 and 28 above + 132; the opponent in routine 1.1.1.1) |
| 0x088A0248 / 0x088A0374 | follow a record while it is shown: 24 above it, or 44 to the side by the owner's side |
| 0x088AD5A8 / 0x088B2754 | thirteen frames of 12 a frame (x, or + 6 by type 4 / 5), answering 1 on the last |
| 0x088B18FC / 0x088B1978 | animations picked at random (tables 0x08A30248 / 0x08A30140; 0x08A30288 / the list at 0x08A2FFFC) |
| 0x088BB8A0 / 0x088BB9BC | scroll round 224 while sliding in and out by GAME + 18 |
| 0x088BBB14 / 0x088BBD54 / 0x088BBBEC | a row of kind 0x71 objects, each making the next when its count (+ 82) runs out |
| 0x0889A1BC / 0x0889FB04 | scroll in y / x round the length + 76 (high byte) and + 77 |
| 0x08899DF0 | the fighter's character shown: picture 0x127 + its number from 0x08ACCAE6 into the animation at 0x08A287FE |
| 0x0887D9D0 / 0x0887D684 | jittered by sixteen s16 at 0x08A242F4; and a second object made beside it |
| 0x08886160 / 0x08886314 | six parts moved by the table 0x08A25818; four parts animated, then step 3 |
| `object/screen_steps.c` | 0x0889A600, 0x0889A6C4, 0x088AD328, 0x088AD3B8, 0x088BB728, 0x08899590, 0x0889961C (table 0x08A2A8B8), 0x0889BD08 (reports bit 2 in GAME + 18), 0x0889F810, 0x088A0104; `intro_steps.c` 0x08854FEC, 0x088563BC, 0x08857A3C, 0x08855AA4 |

**The CPU's script branches and a fighter kept on the screen** (0.71.0).

| Address | What |
|---|---|
| 0x08878B30 / 0x08878C24 / 0x08878CD8 / 0x08878EEC / 0x08878A68 | script branches: into the block (0x0887A10C) or past it (0x08879C8C) one time in two, by the opponent's + 73 = 1, by its + 698, by 0x08876BE4, or once + 492 (set from the script) reaches + 508 |
| 0x08879E10 / 0x0887A188 | a script called at random (this one kept in + 504 / + 512 to come back to); a random script started (+ 528, + 488), answering the word after |
| 0x08877A38 | the CPU's first wait (0x08877BC4), then its wait set and the script read on, or + 483 = 8 and 0x08877F44 with + 506 |
| 0x0887BD60 | a script command allowed: 3 always; 4 while + 536 and + 228 are clear; 5 for ISM other than 1 while + 366 is at least 48 (ISM 0) or 144 |
| 0x08876A0C / 0x08876AA8 | 1 once (+ 498) when nothing halts the fight and the record at + 296 is shown; the question numbered by + 492 / 2 (table 0x08A22178) |
| 0x08862DF8 | the fighter kept on the screen: past the left (+ 238 = 1) or right (2) edge by its width (+ 232, 24 more with 0x08A0588A) it is pushed back and 0x08862F28 told how far |
| 0x08863168 | speeds + 96 - + 108 from the 16-byte records at 0x08A182C0, picked through 0x08A180C8 (by + 655, + 575) and 0x08A18218 (by the argument); x ones turned round unless + 134 |
| 0x088AC3A8 / 0x088AC3EC | the director empties pools 4 and 6 and the object list, or pool 5, and clears its + 78 - + 80 and + 92 |
| 0x08814B4C / 0x088DEB10 | 0x08808424 run with 6 and 7; the 0xC4-byte record at 0x09523740 reset with the default name |
| `object/screen_steps.c` | arriving in x then scrolling (0x0889A0C4, 0x0889A3A8, 0x0889B9E0, 0x0889A154, 0x0889A438, 0x0889BA70) or showing the character (0x08899CCC, 0x08899D78); the next part on a bit of the fighter's + 78 (0x08899D28, 0x0889A110, 0x0889A3F4, 0x0889BA2C, 0x0889A670); 0x0887D63C; 0x088AD1D4, 0x088B270C; 0x08889CC8 (by type from 0x08A26950) |
| `intro_steps.c` | 0x08855B3C (two parts crossing from x -384 and 384), 0x08857B14 |

**The script step, a fighter's move state and objects on the screen** (0.72.0).

| Address | What |
|---|---|
| 0x088774A8 | the CPU's next script command read (a new script for -1) and run by 0x08877564; where it left off in + 528 and, by the nesting (+ 484, 0 - 3), in + 512 - + 524 |
| 0x088647C4 | a fighter's move state cleared: speeds + 96 - + 108, many flags, + 574 of all four fighters, the opponent's + 586 / + 587 |
| 0x08863A9C | the button just pressed (+ 760 bits 4 - 9) as strength 0 - 2 and punch 0 / kick 1 |
| 0x0886BCB8 | an entry of a fighter's table of values (0x08A1FFEE with + 792's bits, else the character's from 0x08A2002C, or 0x08A20006): row by + 192 (0, 6 or 12), 3 more with + 193, column + 194 |
| 0x08821424 | an object drawn only while its x on the screen (64 to the left counted) is within 0 - 511: fixed with + 14 = 0, else by its camera (kept at 0x08B01F28), moved by the camera's + 28 × + 38 for + 14 = 2; out of it + 1 = 0 |
| 0x088081D4 | the sixteen 216-byte records from 0x08E76088 emptied, and the 0x28 bytes at 0x08E87908 |
| 0x088A9AD8 / 0x088A9D58 / 0x088AB948 | the director makes a row of objects from 0x08A2C5CC (if pool 4 has room); one of kind 0x31 every eighth frame; two of kind 7 in the third list, then its handler (0x08A2C5F4 / 0x08A2C748) |
| 0x088A9E24 / 0x088ABA4C | the s16 at 0x0951CE52 taken into GAME + 22; the word at 0x08B027F8 moved by its speed, kept above 0x2000000 |
| 0x0889C2EC / 0x0889C9FC / 0x0889CEE4 / 0x0889EE08 | scrolls while its fighter's character is shown; a row chosen (four buttons a side at 0x08A2882E); a motion entry by mode (0x08A2A3A0 / A5F8 / A148); eight entries of 0x08A2824E shown from BATTLE + 72 |
| 0x0888D5B0 | the record at 0x092E51C0 and its 54 parts set up (the ones 0x0888D71C slides) |
| `object/screen_steps.c` | 0x08889D64 (by type from 0x08A26980), 0x088B1374, 0x088B1BB4, 0x088B1D10, 0x088B2104 / 2184 / 232C / 23B4 (a record placed with a size) |
| `intro_steps.c` | 0x08855F44, 0x088561C0 (coming in by BATTLE + 63), 0x08857464 (three numbers' pictures from GAME + 20) |

**The CPU's first frame and more objects** (0.73.0).

| Address | What |
|---|---|
| 0x08877328 / 0x08877388 | the CPU's first frame: a script picked once (+ 480; by level, or at random), its first command run once from + 512 / + 516 (+ 481), then 0x0887A400 |
| 0x08863A50 | a human fighter's button just pressed kept in + 194 / + 193, its held directions in + 290 (the pair read into the guest stack) |
| 0x08879E58 / 0x088780A0 | a script called at random when 0x08877258 (list 0x08A22B20) says yes; within 2 of + 508 the script read on, else routine 1.0.2.0 with + 497 / + 78 saying whether + 490 reached + 508 |
| 0x088073E8 | the records' start-up: 0x088081B0, the reset (0x088081D4), 0x0880829C |
| 0x08881EB4 | a thrown object: falls by + 100 (growing by + 108) and swings about x + 96 by + 104 (growing by 0xC000) to alternate sides; the next step once + 75 is negative |
| 0x0888639C | frames for a record from the table 0x08A25808 while it is shown; a negative one puts it out and sets + 129 of the object at + 20 |
| 0x088894B8 | a record placed at the object at + 124 by the next entry of the list at + 120 (sizes from 0x08A262E0); -1 ends it |
| 0x0887E6EC | a jittered copy (kind 5) made beside an object (sixteen s8 at 0x08A2445A) |
| 0x08897B80 / 0x0889AB98 | arrives (y or x by + 10 bit 1) then y 120, reporting bits 0 - 1 in GAME + 20; set up by side unless the fighter's + 424 bit 1 |
| `object/screen_steps.c` | 0x0887DD04, 0x0889C1E0 / 0x0889C23C / 0x0889C290 (then 0x0889C2EC), 0x088B1314 |
| `intro_steps.c` | 0x0885647C (past x 128), 0x088564C8 (into 88 - 168), 0x08857620, 0x088573BC |

**The 2D library, the save names, the network's start and more objects** (0.74.0).

| Address | What |
|---|---|
| 0x089E0CF4 / 0x089E0EA4 | a texture list made the one in use (copied to 0x08B23334) and its descriptor 0 picked; descriptor n picked into 0x08B2333C (its number u8 at 0x08ACCD80) unless it already is (`syslib/draw2d.c`) |
| 0x089E1204 / 0x089E0778 / 0x089E1438 | a 12-byte descriptor set (+0 itself unless flag 0x40000000 gives a word, +4 flags, +8 set with 0x800000); its value: +8 itself with 0x800000 (or 0x40000000 for 0x089E0778), otherwise the word +8 points at; the same for the picked one |
| 0x089E1254 | count palette entries copied to the word at 0x09525E08 + 2 × start (2 bytes an entry for the kinds 0 - 2 at 0x08B2334C, 4 for 6, else none) |
| 0x089E055C / 0x089E0DE0 | a code's number from 17 pairs at 0x08ACCD88 (bits 4 - 19, low four kept); a 24-byte record set, +8 / +12 by the low byte of its third argument |
| 0x089E04EC | the game's zeroed allocation: (size & ~63) + 64 bytes, aligned to 64 (`libc/malloc.c`) |
| 0x089E1D3C / 0x089E26D0 / 0x089E272C | a record taken from 0x08ACCE10 (8 × 20), 0x08AD3AF8 (16 × 20) or 0x08AD3C38 (8 × 24); 0x07000101 when all are in use. 0x089E2340 / 23A0 / 25E8 / 2644 set their values (`syslib/tables.c`) |
| 0x089E3158 / 0x089E31E0 / 0x089E3248 | which of STFALPH3.SYS / .WTR / .NET / .DWN (0x08AD3D8C) a name is; a system dialogue's 0x600-byte parameters (size, language 1, button swap 1, thread priorities 0x11 / 0x13 / 0x12 / 0x10); save parameters for file n: "ULUS10062", "0000" - "0003" (0x08AD3D3C), the file's name |
| 0x088DBF88 | the network from scratch: the 64 KB block 0x09316A00 (0x08B02EA0), "heap_work_sema" (0x08B02EA4), 0x088E0A58 (the thread record 0x095236C0 and "network_sema" at 0x08A3EB88), the session 0x09523920 and step 0x09523960 cleared, 0x09523820 (0xF4 bytes), the text, 0x09523C20 |
| 0x088E3660 | the button-config remap: while the session is up (+ 48) and has not failed, the buttons go into the session's first word and 0 is answered |
| 0x088E358C / 0x088E3604 / 0x088E36B8 / 0x088E1ABC | the session has no error and has not halted (+ 16, + 49); is down (+ 48, + 37); + 38 counts 0 - 3 while up; the network thread woken (0x095236C0 + 4) while + 16 |
| 0x0886DB2C / 0x088639CC | a human fighter with + 80 and not + 262 starts routine 1 / 5 on an attack button while the opponent has health: facing + 697, 0x0886DC3C, the button kept, + 192 / + 696 whether down is held, 0x0885B7D4 |
| 0x08879DBC | a script called at random, or maybe called (0x08879E58) when + 488 has a command |
| 0x0892EA9C / 0x0892B188 / 0x0892EFB8 | x (+ 16) moved by + 96 (backwards while + 11 is 0), + 96 growing by + 104; a blink at + 828 after 23 frames, then every 15; an object copied from a fighter |
| 0x088AD538 / 0x088ADC44 / 0x088AF2D0 / 0x088B01A0 | the same routine four times: drawn on the screen while GAME + 16's high byte is 0, + 4 on while its low byte is not + 32; 0x088AFC90 counts, sinks and draws with it |
| `object/screen_steps.c` | 0x0887DAFC / 0x0887DC54, 0x0887E230 / 54, 0x08889440, 0x088F1718 (0x08A43C50 / 0x08A43C60 by + 2), 0x088BB510 / 61C / 820 / 93C, 0x088B243C / 24C0 / 2B98, 0x088EB1A4, 0x0889AE58, 0x0889B544 |

**A script restarted, the queues' records and more objects** (0.75.0).

| Address | What |
|---|---|
| 0x0887A1D8 | a CPU fighter's script from the start: picked (+ 484 = 0) or the one left off at + 504 / + 512; its first word into + 488; a command of -1 runs at once (0x0887A154). Answers the next place |
| 0x08873094 | v scaled by GAME + 116 (the record's + 19 = 2) or GAME + 46: 0 takes an eighth off, 2 adds an eighth, 3 a quarter |
| 0x0885E9A4 | the chance by level (list 0x08A22CA0) for a CPU fighter of character 6, 15 or 20, when nothing stops it (+ 702, + 568, health, ISM -1, BATTLE + 13 / 14, GAME + 38, both in step 6) |
| 0x088638A8 / 0x088638E0 | a jittered copy (+ 78 = 17 / 16) moved by the character's offset (0x08864D98) |
| 0x08809EF0 / 0x08809F48 | the record in word n of 0x092DA0F0 (from table B, 0x089E26D0) or 0x092DA130 (table C), taken the first time |
| 0x088AA6F4 | the director by + 93: GAME + 10 cleared to its high byte (negative; + 2 steps on and places scroll A), 2 (for 1) or + 93 - 2; GAME + 16's low byte 0x17 sets GAME + 20 bit 8 and scroll B |
| 0x088BBA24 / 0x088BBC54 | a line of text (18 bytes a line from 0x08A05834 + 16, the second + 0x48) in the stage's colour (0x08A381B0 / D0 by BATTLE + 102) after the step from 0x08A38198 / B8; freed while GAME + 39 or no GAME + 18 |
| 0x088BBE98 | the stage's colour (u16 at 0x08A381E0, five bits a channel) into a record's colour bytes |
| 0x088F1860 / 0x0889BC30 | an object on its fighter's picture (frame data + 10; animations 0x08A3F9E0); a substep (0x08A2AAC4) then + 96 kept within (+ 76 << 8 \| + 77) << 16 |
| 0x088957EC | six objects of kind 0x71 once pool 4 has 6 free (0x095176F3), three given the character of the fighter + 57 names |
| `object/screen_steps.c` | 0x088AFC50, 0x088B1260 (0x08A301F8), 0x088B2878, 0x088AF91C / 0x088AF658 (by the byte 0x09525DE3), 0x088AF1C8, 0x088B19F0 (switch 0x089FF778), 0x0889B71C, 0x088B59A0, 0x0889592C, 0x08897E2C |

**The fight frame's end, damage by values and more objects** (0.76.0).

| Address | What |
|---|---|
| 0x0882453C | a fight frame's last part (`task/fight.c`): unless GAME + 40 or the pause, GAME + 4 on (+ 6 / 8 / 10 cleared), BATTLE + 81 cleared, GAME + 59 set for a continuing match (+ 32 / 33 cleared) or counted, BATTLE + 52 = 1, + 23 cleared, 0x08824624 both ways; then 0x0881DF10, the second object list unless paused, 0x0880B6CC |
| 0x08872F68 | (attacker, defender, record, v): v changed by (attacker + 796 or + 798 by the record's + 19, 100 with + 792 bit 25) + + 802 - the defender's + 800 (75 with its bit 25) and + 802, each from 100, in 200ths; at least 1 |
| 0x08872080 | a gauge at + 700 filled by the hit's + 12 (+ 25 % with + 588; 20 / 30 by the hit record fighter's + 810); at + 701: + 702 set, + 700 / + 699 cleared, + 701 up by 5 to 160 (not for + 810 = 8) |
| 0x0887335C | + 126 counts to 99, the highest kept in + 357 of 0x09358410 + 24's fighter (layout 0) and of its pair |
| 0x088592E4 | 0x088593D8 for the fighters in play by layout |
| 0x08822600 / 0x0882235C | the three queues emptied and the flags at 0x092E2690 / 23C0 / 2AC0 / 29D0; the three small objects at 0x092E3E08 reset (copied from the first) and the text queue emptied |
| 0x088214E8 | 0x08821424 with a margin argument: drawn while 0 <= x + margin < 2 × margin + 0x180 |
| 0x08863850 | with + 117 = 5, a jittered copy (16 or 17 at random) |
| `object/screen_steps.c` | 0x088B2800, 0x088AE99C, 0x08889BA8, 0x088AF758 / 0x088AF574 / 0x088AF838, 0x088EB1E8, 0x088ACE00 (0x08A2CB60 by + 3), 0x0889C738 |
| `intro_steps.c` | 0x08857E98 (two parts built at + 0x78) |

**A hit's damage, speeds and script picks** (0.77.0).

| Address | What |
|---|---|
| 0x08872B54 | (attacker, defender, hit, v): v or the attacker's + 260, through 0x08872C50 and 0x08872CD8; bits 0 - 6 index the s8 table 0x08A1C0C8 (32 by CPU level, 0x09358410 + 24's + 375); ¾ for a hit + 19 of 2; at least 1; + ½ with that fighter's + 309; 0x088732E0; under 128 (`fighter/hit.c`) |
| 0x08862068 | speeds from the character's 16 s16 at + 708: rows 0 / 8 / 12 by + 497 (CPU) or the held direction; + 96 / + 100 / + 104 / + 108 (<< 8; + 104 unshifted for ISM -1 characters 17 and 19); turned for facing left |
| 0x088597F0 | the character's routine (0x08A19040), then { index, value } lists (routine table + 116 / 112 / 120) into 0x08A10040 / 0x08A10130 / 0x08A0FDC8 |
| 0x0887B308 | a CPU script by the opponent's + 307: lists at routine table + 164 (network battle with + 815) or + 56 (+ 499 added to the random pick); + 511, + 486, + 520, answers + 520 |
| 0x0886E3CC | (fighter, kind, length): 0x08805310 (empty) with the pad slot + 775 and the pair at 0x08A1BFD8 + 2 × kind, for a human (Training: the side GAME + 57 names) |
| 0x08899FD0 / 0x0889C0D4 | rows of 6-byte entries laid out by a character's width (0x08A27FFC by 0x08A2A914; 0x08A280B0 by 0x08A2AB0C) |
| `object/screen_steps.c` | 0x0889B15C, 0x0889C3D8, 0x08881FB8 (kind 15 beside, jittered by 0x08A24C38), 0x08818F1C (tables 0x08A078D0 - 0x08A07900) |

**The random numbers' twist and more** (0.78.0).

| Address | What |
|---|---|
| 0x08820A68 | the Mersenne Twister's twist over the 624 words at 0x08B01564 (mag01 at 0x08A0E06C); run by 0x08820BE0 when its place (+ 2496) is 0 |
| 0x0883021C | (n): the s8 at 0x08A0F3A8 + n; n = 41 outside a continuing match picks one of 41 at random (32 tries; not 9, 10, 23, 30, 31, BATTLE + 98 or GAME + 192's) (`task/fight.c`) |
| 0x0881E538 | a camera layer's y (+ 38) stepping by 1 towards the height 0x0881EA10 gives (on the guest stack) less 0x60, within + 66 - + 64, plus + 86; + 58 = 4 under + 46; only + 86 added while 0x08B01560 (`stage/camera.c`) |
| 0x0887B6B8 | 1 when a CPU fighter may take a chance (0x08A228A0): see `fighter/state.c` |
| 0x0889682C | nineteen kind-0x10 objects from 0x08A27328 once pool 4 has 19 free; one more of type 4 in Final Battle |
| 0x088AD60C / 0x088892C4 / 0x088ADB28 | a record bobbing by + 10 (1 on the 14th frame); flashing / freeing / fading by + 92; y wrapped within (+ 76 << 8 \| + 77), hidden for GAME + 22's low byte matching + 78 |
| `object/screen_steps.c` | 0x08897C64, 0x0889A4E8 |

**The score, the held history and more** (0.79.0).

| Address | What |
|---|---|
| 0x088211CC | (n, fighter): + 352 += 0x08A0DEC0[n] for a human, capped at 9,999,999; the partner's (+ 1168) too in the team modes (15; 7 with BATTLE + 79 = 5; 16 with BATTLE + 159 = 3); World Tour's + 920 in mode 3; not while BATTLE + 61 or World Tour + 899 (`task/fight.c`) |
| 0x08858D54 | + 754 / 756 / 758 history of + 752, masked to 0x800F by a pad setting (byte 18 of 0x08A058A0 + 20 × slot; 0x09523438 + 208 × slot in a continuing match; 0x09525D9A in Training); + 766 = + 764 |
| 0x0887B528 | a CPU state from a script word: + 497 bit 0, + 290 bits 0 - 3; bit 11 → 0x0887B648; else + 688 / + 192 / + 193 / + 194 |
| 0x0886E638 | (out, base, table, n): addresses from a table of offsets (+ 8) and counts (+ 264): one, a -1-ended list (× 10), or a count of entries (+ 12) |
| 0x08822808 / 0x088226E0 | the two pools of twelve 0x168-byte objects (0x0950FFB0 / 0x09511090; counts 0x095176F0 / F1) reset; the fight's word tables cleared (0x092E2A00 only when the argument is 0) |
| `object/screen_steps.c` | 0x08899EB0 / 0x0889A288 (falling set-ups), 0x08899258 (by GAME + 41) |

**Hold frames on a hit, button attacks and more** (0.80.0).

| Address | What |
|---|---|
| 0x0887223C | (attacker, defender, hit): + 127 of each from the pair at 0x08A21EC4 by the hit's + 16 (second half for the defender's + 117 bit 7); at least 16 with the defender's + 590; halved with + 637; + 16 (max 30) while 0x09358410 + 46 (`fighter/hit.c`) |
| 0x0886BE50 | a human's attack on + 760 bits 4 / 7: facing, + 193 kick, + 192 down, 0x0886DC3C, the opponent's + 592 / + 270, ISM -1 + 194 = 2; + 551 = 1 and answers 1 |
| 0x08878798 | a script's routine 1.0.5.0: + 482 / 483 / 498 / 235, facing, then + 490 from the script and 0x0887B528 |
| 0x0885847C | score 0x08A17270[record + 6] added as 0x088211CC does (also not while BATTLE + 16) (`task/fight.c`) |
| 0x088644F4 | + 771 by the characters met (lists 0x08A215A4, values 0x08A195D0 / E1); 1 for BATTLE + 79 of 7 or 10 |
| 0x088AB814 | the director's start: pool 5 emptied, scrolls reset, the layer's + 122 = 6, kind-0x7F objects (types 2, 1, 0, 4 × 9, 6) with 14 free in pool 7 (`director.c`) |
| `object/screen_steps.c` | 0x0889F5F8 (round pictures from 0x08A2B1F4), 0x0888A224 (lit by mode, 0x08A269B0), 0x0889E46C (nine by width, 0x08A2B0B0) |

**Sides down, starting places and more** (0.81.0).

| Address | What |
|---|---|
| 0x088262C0 | (game, battle): bit 0 second side down, bit 1 first, by layout (pairs 3 / 4 by fighter 4's + 810 = 4; layout 3 by the game's + 137) (`task/fight.c`) |
| 0x08864BC8 | a fighter's start: facing by + 121, turned in layouts 2 / 3 (GAME + 57 bit 0, network), x 0x280 less 0x60 / 0x4A / 0x40 towards its facing, y 0x28 |
| 0x0882FC2C | (game, battle, fighter, n): BATTLE + 98 / + 100 / + 17: picks at random (0x0883021C) by mode or a continuing match; rounds 8 / 9 and Final Battle from 0x08A0F341 (`task/fight.c`) |
| 0x08821080 | team score: a CPU fighter's too with a human partner (`task/fight.c`) |
| 0x08867A60 | (fighter, v, mask): an entry of the character's tables 0x08A1B3F8 / 0x08A1B4F4 by its slots + 1150 naming v; its first u16 |
| 0x0888D924 | the gauges (+ 556) placed at + 0x6FA / + 0xD3A; kind-0x1F markers at 17 or more while + 590 (flags + 27 / + 47) |
| 0x0889DE64 | an object travelling from BATTLE + 98's place to the stage's (0x08A2AFB0), speeds by a divide by 0x21000 |
| `object/screen_steps.c` | 0x0889BAE8 (0x08A2AAA4 by side), 0x0889A8C0, 0x08899B6C |

**Sprite parts, the camera's x and more** (0.82.0).

| Address | What |
|---|---|
| 0x0880D214 | (draw state, sprite, size, offset): a part's offset scaled about its centre by the sprite's + 32 / + 34 (8.8) and turned by + 36's high byte (2 × 2 matrices at 0x08A0432C), added to the draw state's + 80 / + 82 (`object/sprite.c`; ~50,000 calls in the first fight) |
| 0x0881E320 | the camera's x (+ 34) following the fighters' span (two s16 on the guest stack from 0x0881E64C): centred for a span of 192 or more, else kept within + 0x60 / + 0x120; + 82 added; + 59 = 8 / 0xC by + 42 (`stage/camera.c`) |
| 0x08873160 | damage less by the hits in a row (+ 126 into the s8 at 0x08A21F5E: ½, ¼, ⅛, 1/16, 1/32 off); Training's flags at 0x0950FF70 (`fighter/hit.c`) |
| 0x08874CDC | a hit's kinds and lengths for 0x0886E3CC (the length table 0x08A1FF60) (`fighter/hit.c`) |
| 0x088585B0 | a count's reward: a kind-3 object by + 142 (0x08A172B0) and score from 0x08A172C0 / E0 (+ 1,000 a count past 15) (`intro_steps.c`) |
| 0x08836AA8 | the s16 at 0x09524A68 limited: mode 18 at random from 0x08A0FAC8; World Tour 0xF8; else 0x08A0FA48 by GAME + 73 and BATTLE + 20 (`misc.c`) |
| 0x08895DD8 | fourteen kind-0x13 objects from 0x08A272C4, their fighters from a table on the guest stack |

**Small steps from the wider profile** (0.84.0). From 0.84.0 the functions come from a profile of ten scenarios (see the decomp log), not only the first fight.

| Address | What |
|---|---|
| `object/small_steps.c` | 25 small object and record steps: 0x08881F70, 0x088B098C / 0x088B48F0 (swaps), 0x08987D68, 0x089993E4, 0x089DFCA4, 0x088301F4 (0x08A0F396 by + 55), 0x08856D30 / 0x088815A4 / 0x088B51D8 (+ 82 counts), 0x08856E18, 0x088AA23C, 0x088AC334 / 0x088B366C (GAME + 4 unless + 93), 0x088AC37C, 0x088BDA60 / 8C, 0x089CD7D4, 0x089DEC5C (fade in), 0x088BE36C (0x08A3B01C at random), 0x088CEDA0 / 0x088CFC70, 0x08912FBC (moves by ~speed) / 0x08987474, 0x08858D04 (0x08A17E58) |
| 0x08822BD8 / 0x08838688 / 0x088392E4 / 0x088B2EFC | GAME's 0xD8 bytes, World Tour's 0x3B8 (0x09517A78), a 0x354-byte record, 0x08B0284C's 16 and the layer's + 123 cleared (`reset.c`) |
| 0x0881E84C / 0x0881E870 | a fighter's edges (x ± + 232) into two s16 (`stage/camera.c`) |
| 0x0887192C / 0x08877C30 / 0x0887BB6C / 0x08891FE8 / 0x088344B4 | + 117 by + 588; + 506 then routine 1; nesting 3 and 0x088772C0; + 340 on; + 341 on and + 412 = 10 |
| 0x088AA8E8 / 0x088E3630 / 0x08823220 / 0x08818EBC | the director's next pair; the session's + 33 from 0x08A3EB96; list 5 freed and counted; x by the save question's cursor |

**More small steps** (0.87.0), all in `object/small_steps.c`.

| Address | What |
|---|---|
| 0x088A9F54 / 0x088AAA28 / 0x088AB438 / 0x088AC020 | the director's (0x08B0274C) step from 0x08A2C608 by + 8, 0x08A2C69C by + 2 (u16), 0x08A2C720 by + 16, 0x08A2C780 by + 8 |
| 0x08812F90 / 0x088B2E2C | the step 0x08A05864[BATTLE + 56]; the step 0x08A36EF0[GAME + 4] |
| 0x089CD248 / 0x089CF574 / 0x089D9994 / 0x089DFA0C | an object's step by + 4 from 0x08AB6148 / 0x08AB6348 / 0x08AB69F0, given 0x09358BE0; by bits 8-11 of + 66 from 0x08AB79F0 |
| 0x088212F4 | a number in binary-coded decimal (a digit to each 4 bits) |
| 0x088230B4 | the first free of 8 slots of 20 bytes at 0x095177C8, marked used |
| 0x08830348 | bit k set in a record's + 400 (k < 32) or + 404 |
| 0x089DF1E0 / 0x089E04B0 | the pad word 0x08E75BA0 + 12 (+ 53 is 1) or + 56 has a bit of 0x83F0 / 0x8000 |
| 0x088BE334 | one of 36 s8 at 0x08A3AFF8 at random |
| 0x08984604 / 0x088748FC / 0x08837058 | a fighter's + 833 / + 236 when BATTLE is 0x1C; BATTLE + 28..30 once (+ 660); 1 added by 0x08836E60 unless GAME + 57 is 3 or + 373 |
| 0x08826844 / 0x08855550 / 0x088569B0 / 0x088A27CC / 0x089DF0BC | count-downs (+ 20, + 82, + 74, + 82, + 16) that move a step on |
| 0x088AD250 / 0x088B38C0 / 0x08856E44 | + 5 on after 0x088AD60C; + 3 on when GAME + 10 has bits 5-10; + 4 on once x passes 0x1C00000 |
| 0x08987404 / 0x08987440 / 0x0890A19C / 0x089CEF38 / 0x089D7808 | speeds: x and y moved, y then 0x08987474, a jump's four speeds set, four speeds times 256 |
| 0x088BCD70 / 0x08913098 / 0x088B4578 / 0x089DFD04 / 0x0892EB34 / 0x088AE200 | places and fields from an owner or the object itself; right of the camera + 0xC0; y moved 8 toward the middle |
| 0x08987D8C / 0x089880E4 / 0x089CEF04 | + 84 from 0x08A92E30 (below 345) / 0x08A930E2 (below 346); an animation from the list at 0x09358BE0 + 280 |
| 0x08817C94 / 0x088B3D94 / 0x089DE61C / 0x088CEE80 | pools reset and + 2 or 0x08B0284C + 8..10 cleared; three steps in a row; + 1 by GAME + 4 / + 6 |

**More small steps** (0.88.0), all in `object/small_steps.c`.

| Address | What |
|---|---|
| 0x088B0248 / 0x088B3DDC | 0x08B02848 / 0x08B02E08 = 1, then the step 0x08A2F21C / 0x08A3731C by + 3 |
| 0x088BDDA8 / 0x089DF82C | the step 0x08A3AFE8[GAME + 4] given (GAME, BATTLE); 0x08AB79CC[GAME + 6] given (GAME, object) |
| 0x089879F0 / 0x08987DC8 / 0x0888AAFC / 0x0883A388 | steps by + 4 from 0x08A9477C / 0x08A947C4 (+ 38 from the owner first); by + 92 from 0x08A26B3C; by + 6 from 0x08A12230, then 0x08887AFC and the frame's end |
| 0x0880A7B0 / 0x0880A7F4 | text n of 0x08A03CC0 (kind 5) / 0x08A03CD4 (kind 6) at (x, y), by 0x0880A6CC |
| 0x08857678 | BATTLE + 112, or the second fighter in layout 3 when GAME + 57's bit 0 is clear |
| 0x0886D29C | the opponent (+ 92), unless the computer, scores 0x08A1BE04[+ 126] (99 at most) through 0x08821080 |
| 0x0887763C / 0x0887D900 / 0x08834318 / 0x08827A94 / 0x08876998 | a fighter: script read (+ 696) or routine 1 again; + 9 = 2 and its animation by type; + 340 on and the side's bit out of + 42; + 452 = + 352 (and + 478 / + 451 in mode 0x12); + 208..+ 224 from + 128 |
| 0x088AC2F0 / 0x088B3628 / 0x088B3BC4 | a word (+ 84 / + 12) counts down, then the fade out and + 9 / + 3 on |
| 0x08855420 / 0x08855508 / 0x08855934 / 0x08856960 / 0x08856D58 / 0x0890CC04 / 0x0899939C | objects moving until a mark (0x700000, -0x680000, 0xF00000, y in 0x740000..0x8C0000) or by their facing |
| 0x088B0434 / 0x088B0608 / 0x088B1578 / 0x088B2838 / 0x088B2930 / 0x088B2978 / 0x088B4E74 / 0x088ABACC | objects drawn or moved on by GAME + 10 / + 16 / + 22 |
| 0x088BD2F0 / 0x088AB1D8 / 0x088A1750 / 0x08892A58 | k's place in 0x08A3AF8C's zero-ended bytes; 0x08B027B0 / 0x08B02810 from 0x08A2C6F8; 0x09517A50 / 7A28 by GAME + 53; 0x08A058A0 + 60 / 62 / 64 |
| 0x08821A64 / 0x088EAC84 / 0x08826A14 / 0x088B4878 / 0x0896A4D4 / 0x088BD0C8 | fields from a record; + 6 on and cleared; + 5 on and the swap 0x088B48F0; animate and draw; + 4 = 2 by the camera's y |
| 0x08855268 / 0x08856908 / 0x08881544 / 0x088B3348 / 0x088B376C / 0x088BC45C / 0x088BD7D8 / 0x089DEF3C / 0x089DEB88 / 0x089DFD68 | steps from tables (0.103.0, `object/batch_steps.c`): by + 4 from 0x08A16DA8 (+ 4 = 2 while GAME + 38); by + 5 from 0x08A16F14 (+ 5 = 2, y 0xF0 when BATTLE + 44 is 5); by + 5 from 0x08A24B5C (the owner's + 10 takes + 22); by + 3 from 0x08A36F24 / 0x08A36F40 after the bottom text when GAME + 20 is 4; by + 3 from 0x08A3AEF8 / 0x08A3AFC0, or freed (0x088231C8 / 0x0882324C) once GAME + 4 is 0; by + 4 from 0x08AB76D8 / 0x08AB76BC, then object lists and the frame's end; 0x08AB7A28 by bits 8 - 11 of + 66 |
| 0x088773E8 / 0x0885EACC / 0x0887A2A4 / 0x0887A0B8 / 0x08876894 / 0x08987118 / 0x088BE788 | a fighter: the CPU's first script (+ 480) and command (+ 481), then 0x0887A400; routine + 96 (human) / + 100 (CPU) of + 416, kept on screen unless + 135; a chance by level (0x08A227A0) to restart the script, else one at random; routine 1.2 from a script word (+ 490, + 192 / + 193); the frame record (+ 28: + 296, + 74 - + 77, + 204 / + 256); x nudged 4 px (CPU towards the opponent, a human by + 362); + 376 flipped for the same character (or 0x15 / 0x25) |
| 0x088B0A50 / 0x088B53F4 / 0x088CEABC / 0x088B1E18 / 0x089CEFC8 / 0x088BCAFC / 0x088BCC2C / 0x089DFE78 | places from 0x08A2F2CC (by + 3 and 0x08B02848) and 0x08A376C2 (by + 3 and 0x08B02E08); shown by the 0x354-byte record 0x09519588[+ 78] at the owner's place (+ 0x72, - 8); the other's shown flag and place (types 5 - 9); a bounce at the limit + 88; x by + 98 wrapping at + 76:+ 77 (a big-endian u16) right / left; an entry at + 224 + 10 * + 264 (kept 0 - 3) |
| 0x08999370 / 0x0899544C / 0x088AB120 / 0x08855874 / 0x088BD44C / 0x088BDFBC / 0x0884A210 / 0x088AA268 / 0x088B0BCC / 0x088378F8 / 0x088B5B2C / 0x088EACC8 / 0x08881D9C / 0x088B09B8 / 0x088B4ABC / 0x088B4424 | moves by facing then a fall, or until + 96 is negative; + 9 on and 0x088AB1D8; + 82 counting down before 0x08855934; animation 0x08A396A8[n]; a record reset with the fight's effects and 0x092E891B = 15; 0x0950FF7C / GAME + 48 = 2; count-downs (+ 13, + 280), count-ups (+ 98, + 82 / + 32 / + 34 under 14, + 38 by 4); set-ups (kind 0x1B, white colours, kind at x / y) |
| 0x0880BA94 / 0x0880DA78 / 0x08821600 / 0x08822D2C | an object drawn (0.104.0, `object/batch_large.c`): parts + 52 / + 48 before, itself through the drawer state 0x08AD9320 (place x + + 268 and 240 - y, facing + 11, colour + 160 - + 163, + 168, + 24; 0x0880E6E8 then 0x0880C4C8), parts + 56 / + 44 / + 40 after; the fading shape (shape 3 * (n / 24) + (n % 24) / 8, alpha n % 8, n = the low 12 bits at + 12's + 4), drawn twice unless + 1; an object put on 0x09517700 / 7760 (by + 121, counts 0x095177C0 / C1) and 0x092E2300 + 0x092E23C8 or their + 0x60 (by + 9, counts 0x092E22F8 / F9 copied to 0x092E23C0 / C1); made from twelve 0x168-byte slots down from 0x09510F28 or 0x09512008 (free counts 0x095176F0 / F1) |
| 0x08873728 / 0x08873BF0 / 0x088627D0 / 0x08862FF0 / 0x08863E1C / 0x088BE210 | fighters: two boxes meet (x mirrored by facing, half widths + 4 and heights + 6; + 714 - + 720 keep the places; the second version 4 wider when + 386 is -1); in range of the boxes along the frame record's chain (+ 28, + 6, + 416's + 16); pushed apart (+ 238 = 1 overlap, 2 past 0x180, margin 0x18 with 0x08A0588A); a walk step from 0x08A18D04 / 0x08A18C8C / 0x08A18EC4 (+ 584 the count); a random character and ISM, not the side's last (0x09525DEC / DEE) |
| 0x08856B38 / 0x088AF9DC / 0x088CF388 / 0x088D0354 / 0x088B2A5C / 0x088B520C / 0x088B42D0 / 0x088BD334 / 0x089DFA54 / 0x089DFED4 | set-ups: the intro's + 73 by the fight's state and 0x08A16F34 into 0x08A16750; kind 0x14 with an animation by + 3 (0x08A2ED04 / EBA0); places and animations by GAME + 4 / + 6 (0x08A3C87C); a panel shown by screen; colours by + 92; 66 particles (0x08B0285C, places 0x08A3709E, reset from 0x08B02C7C); moving to a target (+ 92 / + 94); five kind-0x23 objects; a record unpacked into three slots at 0x0951F950; objects made from a record's 32-byte list |
| 0x0880BA48 / 0x08871ED0 / 0x0885ECE8 / 0x0886731C / 0x0887DD64 / 0x0887684C / 0x0889229C / 0x08897F34 / 0x088980F4 | (0.105.0, `hud/fighter_labels.c`, `fighter/guard.c`, `fighter/round_setup.c`, `object/effect_steps.c`, `fighter/fighter_frame.c`, `object/ranking.c`, 0.220.0) the four fighters drawn (0x092E22F4 down to 0x092E22E8); a guard's damage cut (+669 = 4, +670 = 11, by 0x08A21EAC[+647 + kind]: half, or 1/4 - 1/32; the hit record 0x09358410); the guard choice by count +82 (CPU: chance 0x08A22AA0; human: back held with one of eight button pairs; mode 2: 0x0950FF6A / 6B); a fighter's round clear (~60 fields; the opponent's +592 / +770 settle); a kind-4 effect beside a fighter or its owner at a random spread; frame n of +352's list; name entry (+456 + cursor +463, pads 0x08E75BA0 + 4 / 12 / 48 / 56); a fighter's label set up (x 0x08A2A05C, y 0x08A2A060) and shown (0x08A287FE entries, 0x08ACCAE6 pictures) |
| 0x088B5578 / 0x088B56E4 / 0x088AED5C / 0x088AE5A8 / 0x088BDBB8 / 0x088B0960 / 0x088B48C4 / 0x088BC044 / 0x088813EC | objects: moving for +73 frames then turning round (+106 / +107); moving to a target and bouncing (+79 times, then GAME + 22's bit); set up by type (0x089FF750's switch, entries at 0x08A2EA10, animations 0x08A2E988); copying a source and making a kind-0x23 object (0x08A2E198 / E190); a name box by +92 (0x08ACCD54); swap then tick; +6 on and the five kind-0x23 objects; kind 0 at (0xB0, 0x88) |
| 0x08878ACC / 0x08877FBC / 0x0882BD04 / 0x088344E8 / 0x088636D8 / 0x08869B70 / 0x088768F0 / 0x0886B468 | (0.106.0, `object/batch_mid.c`) fighters: script commands that leave the block or read on by the level +508 (+492; +490, else the script ends); a level 1 - 2 by the other's +9 (0x08A0EF1C); new direction presses counting +341 (+347 reloads with 31); the input (+248) recorded at +378 and counted at +436 / +433 (0x08A195B0); a press counter with a wait and a need; the next frame record (+6 records of ten bytes on, flag 0x40 stays); BATTLE +136 / +140 by +121, swapped in battle states 2 and 3 |
| 0x08848050 / 0x088CF908 / 0x08847FE4 / 0x088B4514 / 0x088B4FD4 / 0x088B4EBC / 0x088B3040 / 0x088B30A8 / 0x088AA9BC / 0x089DFC40 / 0x089E044C / 0x088D42F0 / 0x088BC4B8 / 0x088BCC8C / 0x08887CBC / 0x08998214 / 0x088CE120 / 0x089D99E8 | objects: shown by the side record 0x09519588 +58 at 0x08A13408's point; shown with a parent (+124 / +88) at its place; the trail ring at +112 (sixteen points by +36; a set +72 empties the slot after); +108's top kept within 0 - 155, and split by 39 for y and the animation (0x08A37314); the timed list 0x08B0284C (0x08A36EFC / 6F0C by GAME +14); 0x08A2C68C's entries into +72 / +73 and 0x08B027F2; set-up from +66 - +76; 0x09525E00's change of +110 (switch 0x08A01D70); the fight's two side records 0x09358528 / 0x0935887C cleared; steps from 0x08A3AF28 / AF58 while the parent lives, 0x08A25B48 by +128, 0x08A98AA8 / 8A74 by +192, 0x08A3C93C, 0x08AB6A00 unless under +118 |
| 0x08822144 / 0x0887B418 / 0x0885F050 / 0x08878D30 / 0x088A377C / 0x088BBFA0 / 0x0883A6E0 / 0x089DEBE8 / 0x0880D5B4 / 0x0887BBC8 / 0x089DE978 / 0x088AB0A4 / 0x088B4498 / 0x088BC070 | (0.107.0, `object/screen_pieces.c`, `fighter/fight_reset.c`, `task/fight_screens.c`, `task/fight_round.c`, `hud/round_banner.c`, `hud/bar_numbers.c`, `task/ending.c`, `fighter/cpu_scripts.c`, `object/effect_steps.c`, `select/battle_select.c`, 0.222.0) the pools, small objects and fight tables reset with the four fighters at 0x092E22E8; a fighter's script +510 from its routine table's +60 (or +168 networked with +815); its routine +772 (0x08A19344) and kept on screen; a script command by the opponent's +536 / +228; the first unused colour from +376 (bits at 0x08B02718); the VS screen's step (0x08A381F0) with lists 1, 4, 3; texts from 0x08A12244 and 0x08A01CB8 - CE0; three shapes 0x80 apart; free to act (step 1.1 with +116 = 6, or standing); a small object with line n of 0x09358BE0 +304; companions of kind 7, types 9 / 10; following four back in an owner's trail; the camera 0x092E8800 scrolled by +132 / +136 |
| 0x08877B58 / 0x088781C4 / 0x08878F40 / 0x088793A8 / 0x08834558 / 0x08834430 / 0x08856C60 / 0x088572E4 / 0x08863748 / 0x088637CC / 0x088B5334 / 0x088AB150 / 0x088AC210 / 0x089CF0A4 / 0x088BD268 / 0x0887D738 / 0x0889C04C | (0.108.0, `fighter/cpu_scripts.c`, `hud/fighter_labels.c`, `hud/round_banner.c`, `object/effect_steps.c`, `select/battle_display.c`, `object/screen_pieces.c`, 0.222.0) script commands: read on while free to act (else +483 = 10, routine 1), +490 / +506 by the level, by the opponent's +73 / +78 and +73 / +100; +347 counting down (the side's bit in +53 cleared at 0) and the press step from 0x08A0F8F0; the intro's pieces placed and moving (0x08A16962, 0x08A16A90 +60 / +64); four kind-15 objects beside (0x08A195C0 / C8); the 66 particles' start (0x08A37628, 0x08A3763E); flashes by +13 into GAME +22; y held at +114; dropping to the routine entry's y + 0x30; a kind-4 object on an owner; a row by side at 1.5 |
| 0x088BE178 / 0x088BE4E0 / 0x0887B9EC / 0x08871E40 / 0x0892B31C / 0x088576EC / 0x08855CB0 / 0x088BD1D4 / 0x088AAC80 / 0x088B5AA0 / 0x088B2204 / 0x088B2298 / 0x0888AB48 / 0x0888ABDC / 0x088AA398 / 0x088BC868 | (0.109.0, `object/screen_pieces.c`, `hud/bar_numbers.c`, `hud/round_banner.c`, `fighter/fight_reset.c`, `object/effect_steps.c`, `fighter/hit.c`, `fighter/cpu_scripts.c`, 0.223.0) both fighters at random (P1 second colour on a match) and the stage by P1's character (10, 30, 31 become 30); a fighter's first state (+420 = 0x90, +362 the keys); close enough to throw (+508 under 48, the opponent standing, +235); x pushed by 0x08A1ECDC by +647; an effect taking a fighter's look (+228, +536); digits as pictures 0x49 + n (blank 0x4000); the intro's owner with parts 10 - 12; two kind-0x23 objects and a kind-11 one; panels (white full screen, black 0x180 x 0x40 / 0x18, 0xB0 x 0x18); GAME +22 by +2 (0x08A2C62C / C63C); falling to +132 |
| 0x08837854 / 0x0887E7AC / 0x088728B0 / 0x08869AC8 / 0x08809934 / 0x08878B88 / 0x08821384 / 0x089E3364 / 0x088230F4 / 0x088B4230 / 0x088B4DD4 / 0x088B0D08 / 0x089D9C04 / 0x0884A0B4 / 0x08846BBC | (0.110.0, `fighter/cpu_scripts.c`, `fighter/buttons.c`, `task/boot.c`, `object/effect_steps.c`, `object/lists.c`, `object/pool.c`, `fighter/fight_reset.c`, `object/screen_pieces.c`, 0.223.0) the first list's twelve 0x168-byte objects from 0x09511090 (count GAME +66, steps 0x08A10130); a kind-5 object from a description (step, kind, +78, offset mirrored by +11); a fighter's input (+248) given to its team by battle state; three press counters with a table's waits / needs; file 0x08A03150 queued and frames waited for 0x08E7606C; a script command by +366 (0x90 with +371 / +386); routine 3 past the screen's edge (depth by +38); values for 12 kinds (0x08A01DE8); an object cleared for use (free counts 0x095176F0 / F1); following a trail until GAME +22's bit; moving to +104; a panel object of kind 13; the record 0x0950FF60 reset |
| 0x08820BE0 / 0x088288F0 / 0x088782C8 / 0x088783B0 / 0x08871CA4 / 0x088734B4 / 0x08887D54 / 0x088A44B8 / 0x088BCFC0 / 0x08892438 / 0x089DE194 / 0x089DEA64 / 0x0880D3B0 / 0x08821AA8 | (0.111.0, `misc.c`, `fighter/round_setup.c`, `fighter/cpu_scripts.c`, `fighter/hit.c`, `object/screen_pieces.c`, `select/battle_select.c`, `hud/round_banner.c`, `object/ranking.c`, `object/effect_steps.c`, `task/fight_round.c`, `task/ending.c`, `object/mask_layer.c`, `object/animation.c`, 0.223.0) the random number (the twister at 0x08B01564, index 0x08B01F24, tempered; GAME +64); the four fighters' routine tables 0x0951CE68 + 0xAA8 n; script commands within 2 of the level and setting the CPU state (0x0887B528, commands 0x08A2254C); a push with a random spread (0x08A1DB88 / DBB2 / DBDC); a hit's score (0x08A21F6E / 1FAE); colours from the 15-bit palette 0x092DF980; a choice of two on the select screen (+441); a four-letter name matched in 0x08A26DF4; the next round's flags; the three camera tables 0x0951F950; mask pictures from 0x08E75AD8; an object's next frame record |
| 0x088377A8 / 0x0887BC44 / 0x088726EC / 0x0890EC3C / 0x089D32D4 / 0x088764A8 / 0x088B4618 / 0x088B47B8 / 0x088B3E84 / 0x088B4174 / 0x088B0AA8 / 0x088B0DE4 / 0x088B2544 / 0x088EAD20 / 0x0888AE14 / 0x08846B58 | (0.112.0, `object/screen_pieces.c`, `object/effect_steps.c`, `fighter/buttons.c`, `object/lists.c`, `fighter/cpu_scripts.c`, `fighter/step_choosers.c`, 0.223.0) the twelve objects at 0x0950FFB0 run like the first list, then the first list; the CPU's first script from 0x08A2277C by a random 0x08A2275C entry; a fighter's pad byte (+22; 8 with +80; +0x20 with 0x09358458; +0x40 while its team stands) and BATTLE +68 from 0x08A21F4E; a fighter's step by +192 / +193 (0x08A5ACDC - AD04); falling to +114 then bouncing; moved unless paused; particles cleared, placed and animated, their motion from 0x08A373C0; pictures by +3 and 0x08B02848 (0x08A2F314); panels by GAME +22 (0x08A352B8) and +92 (0x08A3F440 / F4A0); a green pulse 8 - 0x80 |
| 0x089DE8A4 / 0x08863600 / 0x089130D4 / 0x088ABD4C / 0x089CD714 / 0x0892ED04 / 0x088B03C0 / 0x088B0590 / 0x088B0840 / 0x088B4C74 / 0x088B0F28 / 0x088BC944 | (0.113.0, `object/screen_pieces.c`, `object/effect_steps.c`, `task/ending.c`, `fighter/buttons.c`, 0.223.0) a record's four timed lines at +0xE0 (start count +6, then a small object with line +2 / +4; end count +8, BATTLE +82 = 2); a fighter's input recorded for its team by battle state; an effect at a fighter's place animated by its frame's +10 (0x08A58688); counts of a screen's pieces at 0x08B0274C (+18 / +22 / +23 to 9 / 15 / 14); steps by kind or +119 (0x08AB6234); +139 counting down to frame 6; pieces set up from 0x08A2F2CC / F314; particles from 0x08A37554; set-ups from 0x08A2FBFC and by the screen record (+8, +9, +14 mod 3) |
| 0x08871D60 / 0x08857F8C / 0x08855BD8 / 0x088CF7A4 / 0x089E0178 / 0x089CD29C / 0x088B4B84 / 0x08847CF8 | (0.114.0, `object/screen_pieces.c`, `hud/round_banner.c`, `hud/bar_numbers.c`, `task/ending.c`, `fighter/hit.c`, 0.224.0) damage scaled by the move's +21 row of 0x08A21E8C (x 1.25 / 1.5) and the fighter's +792 flags (0x4000 / 0x40 x 1.375, 0x40000 x 3, 0x20000 x 2.5, 0x10000 x 2); the reward count's shapes from 0x08A17208 / 7218 (60 frames apart); the intro's owner with parts from 0x08A16DF8 by GAME +114; option panels placed from 0x08A3CAC0 / CAC4 and shown by mode; camera table n restarted from 0x08AB77B0 / 7840 / 78D0; a start at +118 (steps 0x08AB6158); a particle's wait from 0x08A37548; pictures by +3 |
| 0x0886ABB4 / 0x0883436C / 0x0883311C / 0x0882659C / 0x08817950 / 0x08879EB4 / 0x08889968 / 0x08889200 / 0x088B4014 / 0x0889B90C | (0.115.0, `task/title.c`, `task/fight_round.c`, `fighter/throws.c`, `fighter/cpu_counter.c`, `task/mode_menu.c`, `object/screen_pieces.c`, `select/battle_display.c`, 0.221.0) the held fighter put into the hold (state 1.3, +82 = 4, +135 = -1) and both throw fields cleared; continue counting (+340) by mode, character 10 or 0x08A058A0, else the step 0x08891DF0; a continuing match's pick (+157 / +158; pad 0x20 = 4, 0x40 = 3, else 0x08A0F81C); the special match for character 9 (+112 / +116, +50 / +51, +69 / +70); the demo screen (step 7.0, kind-0x99 objects, list-3 kinds 0x18 and 6); a script command by layout with +500 kept by a chance (0x08A228A0); panels from 0x08A264C0 / 68F8 and 0x08A262D0 / 62D5; a row of particles (0x08A37390); a record rising by side |
| 0x088CE18C / 0x088B3A84 / 0x088B3258 / 0x089DE52C / 0x089DDA68 / 0x088BE69C / 0x0885CC1C | (0.116.0, `object/entry_screen.c`, `object/screen_pieces.c`, `task/ending.c`, `fighter/round_setup.c`, `fighter/cpu_counter.c`, 0.221.0) an object set up by kind from 0x08A3C94C (animation index in 0x08A3C87C, x, y; kinds 6 / 7 hidden); four kind-0x7D objects from pool 4 (0x095176F3) with GAME +10 / +22; four objects of a kind chained by +88; the three camera tables (0x0951F950) moved by +160 and copied to the camera layers 0x092E8800 / 88A0 / 8940; a panel's blend and colour by type from 0x08AB6F20; a fight's two fighters paired (P1 / P2 in use and facing, P3 / P4 cleared, colour +376 from the ISM, flipped if both match); the CPU's aggression (+589) nudged by 0x08A19226 / 922A / 924A, at most 8 either way |
| 0x089CFFC4 / 0x088B4C40 / 0x089E0144 / 0x088AAD0C / 0x088ADEF0 / 0x0892EEE8 / 0x08869A88 / 0x0887E420 / 0x08821F58 / 0x0885EE74 / 0x088B4F2C / 0x088790C4 / 0x088BD180 / 0x089DEC88 / 0x088788D4 / 0x0887B7FC / 0x089CF6A8 / 0x089E0054 / 0x089E00CC / 0x089E3400 / 0x08877448 / 0x088B40E0 / 0x08822040 / 0x088ABC3C / 0x088B5074 | (0.121.0, `object/screen_pieces.c`, `task/ending.c`, `object/effect_steps.c`, `fighter/fight_reset.c`, `fighter/cpu_scripts.c`, `fighter/buttons.c`, 0.222.0) an object bounced then animated; +73 counting down to a particle; the 0x08B02810 entry restarted; an object following its leader's y / facing; an owner's +536 count; three presses reset; the description at 0x08B026A4; the fight reset, short and full (fighters 3 / 4 off, 0x095177C8 records, the twelve 0x18-byte records at 0x09517868); a fighter's +772 routine or its character's +72; moved by +96 / +98 and wrapped; the 0x23 pair's steps; +18 counting to the fade out; the CPU script's word into its state (+490, +482 = 4); the CPU's attack from its script bits +544 (bit 0 throw, 1 from 1/1/2/0 with +508 < 64, 2 with +508 < 96, 3 against an opponent in 1/1 with +116 = 6; +510 the kind); animating while under +119; camera lines 0 - 2 started unless their table's flag (0x0951F950 + 152 n: +2, +10 / +14) and layers 0x092E8800 / 88A0 placed; +28's value (2: +1484); a step by +5 (0x08A37398) with the trail; +21's three kinds moved (0x08B027C8 / F8 / 0x08B02828), then +17; 66 particles at 0x08B0285C placed from 0x08A3709E |
| 0x0885EB74 / 0x088B1ED0 / 0x08871AC4 / 0x08865BEC / 0x08875DBC / 0x088CE33C / 0x088939DC / 0x088625C0 / 0x08896DE8 / 0x088CD7E4 | (0.122.0, `fighter/guard.c`, `fighter/fighter_frame.c`, `fighter/hit.c`, `fighter/hit_sparks.c`, `fighter/hit_check.c`, `object/screen_pieces.c`, `object/entry_screen.c`, `select/cursor.c`, 0.221.0) a fighter's round part reset (+7 on, +366 down by 0x48 for itself or its side's pair, BATTLE + 53 -1 with the battle word's +356 = 8, the guard choice); a part copying its parent by type (+12 / +13, animation 0x08A302F8, place 0x08A30330); the hit's amount into a fighter (strength +26 / +8 through the push table 0x08A1ECDC rows 0x700 / 0xB00 / 0xC00, spread, scaled, pushed, guard cut; +557 / +559 / +650, +590 / +573 past +556); life at a round's start by mode (+420 / +422 into +112 / +114 / +366: Survival kinds 7 / 8 / 10 and 4 / 5, mode 6 and Free Battle TEAM, network 0x09517E00 / E08); a hit's spark (kind 4, type / count from the hit record +20 / +15 or 0x08A2210A, between +714 - 720 from +728 / +736 / +744); the entries' names and two-digit numbers (0x08A3C994 / 97C, line 0x08A3C751, digits 0x08A3C7C6 / blanks 0x08A3C7D0); the entries into the select grid (0x08A26F60 at 0x08A26FC2, pictures 0x08A28418, faces 0x08A27020; barred characters' boxes emptied by 0x08A26FCE / 0x08A2708C; Dramatic / Variable clear 0x09358528); near the other side (0x0950FFB0 / 0x09511090 records within 80; fighters 0x08A17F88 by +263); the select cursor's set-up (+424 bits 1 - 3, character 0x13 to 0x11 and past barred ones, network style GAME + 185 and ISM + 184); a screen's objects owned by 0x08B02E70 |
| 0x08821FC8 / 0x08821F9C / 0x08821FEC / 0x089DE0E8 / 0x0885EB2C / 0x088B4D88 / 0x088CE274 / 0x08862484 / 0x088586C8 / 0x08887EE8 / 0x08857810 / 0x08866A84 | (0.123.0, `fighter/fight_reset.c`, `task/ending.c`, `fighter/guard.c`, `fighter/throws.c`, `fighter/knockdown.c`, `hud/bar_numbers.c`, `object/screen_pieces.c`, `object/entry_screen.c`, 0.221.0) the fight reset with the game's objects, with the layers, and with everything (text queues 0x092DF930 / F840, fighters, layers, BATTLE, 0x092E5100); the ending task (short reset, 0x09525E00, GAME + 0 - 22; each frame GAME + 32 on and the step 0x08AB7680[GAME + 0] with GAME, BATTLE, 0x09358BE0, then a frame's wait); a fighter's round part or guard choice, then the push apart; moved and +82 counted to the next step; the entries' panel by type (5 names, 6 / 7 blinking on +82 bit 5 unless up / down held); a throw allowed (+251, +816, +790, +764 buttons by +792 0x00800020 / 0x2000, Training marks 0x0950FF71, +694, ISM -1 with +73 needs +792 0x100, then 0x088625C0); a hit's follower (8-pool kind 4) and score points (0x08A17300 / 7320 by +248, +352 at most 9,999,999, the partner +1168 in Variable, Survival kind 5, Free Battle kind 3; World Tour 0x08A17340 / 7320 into 0x09517E10 while 0x09517E03 is 0 and 0x09517E11 or 0x09517E02 < 46); a panel by type (+92: pictures 0x1C / 0x1B / 0x1E, sizes 0x08A25B6C, type 4 on the owner's display side moving in); the score panel's digits (kind +73 by BATTLE + 16 / 5 / 32, GAME + 137; animation 0x08A16B0C + 20; pictures 0x08A166D8; 0x09523C88 - 94, +426, +392); getting up early (human: +604 by two or three punches / kicks held or Training's 0x0950FF68, height over +132 by 0x10 / 0x20 / 0x30 from +752 or the setting, 5 random; computer: level chance 0x08A22AA0 and 48) |
| 0x08896190 / 0x089DE3F4 / 0x088B2FE8 / 0x088BE118 / 0x08857BD0 / 0x08872D20 / 0x0886EB48 / 0x08988FAC / 0x088758E8 / 0x08892020 | (0.124.0, `fighter/fight_reset.c`, `hud/bar_numbers.c`, `fighter/hit.c`, `fighter/buttons.c`, `fighter/state.c`, `hud/fighter_labels.c`, 0.221.0) screens starting (next step / screen, +2 - +22 cleared) with the fight reset (objects; layers, record +6 = 0; all, GAME's next screen; all and 0x092DCA40 filled, unless +93); a hit effect's step +6 (fighter +356 halved, or 0x08A17170 by +769 into +141; +248 bit 7: 0x08A17160 step, bit cleared, scored) and its routine 0x08A17120; a hit's damage (base 0x08A1D0C8 by character x 32 + level, -4 ISM -1, -24 +309, the lead; combo row 0x08A21820 by the hit's +29 or row 1 with +637; random 0x08A1DB48 at 48 health or less, 0x08A1DB68 at 16; strength x 4 against +792 0x200 in a guard, 0 - 127, through 0x08A1DC5C by the total, or 0x08A1ECDC added for a negative total; scaled, 1 - 127); a character's lists unpacked (0x0886E638 into +0xC8 ... +0x88 of its routine table +416, from +196 / +192 by the given 21 entries, or fixed ones); whether a button counts (kinds 4, 7 - 14 never; Training 0x0950FF65 / 71 for a human side, +696 by the guard bits; +792 0x00800020 with +73 / +696; then by kind's button); the name panel (+462 wins in 0x08A26F18 digits at 0x08A26F40 by side, label 0x08A26F04, name +456 through 0x08A26DC0 into +464, tag 0x089FF184 / 88 with BATTLE + 79 or mode 0x12) |
| 0x08896160 / 0x08891FA0 / 0x088ED71C / 0x08929B8C / 0x08908F68 / 0x0890DEC4 / 0x0899A430 / 0x08982ECC / 0x08892D6C / 0x0896A6C4 | (0.125.0, `fighter/fight_reset.c`, `hud/fighter_labels.c`, `fighter/character_setups.c`, `object/ranking.c`, 0.221.0) a screen starting with the fight reset on +20 = 0xFE; the name panel's count (+347 down, +341 on; shown on odd GAME + 32); characters' set-ups (+171 = 0, +12 = -1, 39 routine words into +416's table, lists unpacked, +86 the side, +164 = 1): 0x08A438FC / 0x08A43998 kind 0 (+828 = 0, shadow), 0x08A6BC60 / BCFC kind 0xC (table +176 from 0x08A6A79C), 0x08A581B0 / 824C kind 6 (facing from its companion), 0x08A5ABA0 / AC3C kind 7 (companion typed by the character), 0x08A98C7C / 8D18 kind 0x1F (+600 the side's character 0x1E by layout BATTLE + 56; table +176 from 0x08A96FE0), 0x08A943D4 kind 0x1C (fixed lists, record +828: +7 in a network battle with 0x09517E2A = 0x12 for the computer, companions 0x13 / 0x14 at +40 / +44); a score into the rankings (0x08A05AA8 + 0x2F8 * (ISM + 1), or table 6 for an entry; the same character's record kept if higher, else moved up past lower scores as CAP, +460 the place + 2, the other player's +460 moved down); another character's lists unpacked (entry 5 for ISM -1) |
| 0x0884FEAC / 0x08880E74 / 0x08908BA8 / 0x0889858C / 0x0887CAD0 / 0x08826D44 / 0x08831C90 / 0x08831FF4 / 0x08827ED4 / 0x088D0D34 / 0x089CE80C / 0x0884E570 / 0x089DFC14 / 0x088231F4 / 0x08822B88 / 0x088A063C / 0x088E4960 / 0x08828890 / 0x0887A094 / 0x08877610 / 0x08871904 / 0x08880A04 / 0x088DE3D4 / 0x088DBF14 / 0x088DD1AC / 0x088E066C / 0x088DC054 / 0x088E3F98 / 0x088E376C / 0x088E32BC | (0.126.0, `object/small_routines.c`, `fighter/cpu_scripts.c`, `network/state.c`, 0.228.0) moves by +96 / +100 (+22 wrapping by 0x1C0 from 353; +96 accelerating by +104, against facing +11); +84 from 0x08A2A098; a half-word through 0x08A22DD0's pointers; count-downs +20 / +8, +22 / +10, +5 / +4; step 5 for 0xF with an object made ready; +18 = 0x168 parts; step once then drawn; +82 random 0x40 - 0x23F; +134 / +308 / +103 from +66 - +70; pool 7's free (0x095176F4); 0x0950FF40 (11 bytes) cleared; 0x08A2B594 = 0, -1, 1, 2; 0x08B03F50 + n = n; +55 off by +61 / +373 / +32; the CPU script +550 / begin (+506, returns the script after); +117 by +588; an owner free of +560 - 562; a hex digit; the network session 0x09523820 (0xF4 cleared, its list +232, a list append +0 / +4 / +8, checksum 0xA0E7949F + bytes + 1, 0x09523960 +24, state 0x09523920 +46 / +48, 0x08A3EB96 / 97 / A8 from 0x09523980 +265 / +266) |
| 0x0895DE28 / 0x089DA968 / 0x089DBF60 / 0x089DC074 / 0x08822EE4 / 0x0882B35C / 0x0882B77C / 0x0882DE00 / 0x088F169C / 0x088FC40C / 0x089A55BC / 0x08961A6C / 0x088EFBF4 / 0x0884FE6C / 0x089619A0 / 0x089087C0 / 0x08878148 / 0x08878184 / 0x088688EC / 0x0882655C / 0x0896134C / 0x088E0698 / 0x088DD164 / 0x088DD3DC / 0x088D591C / 0x088DF574 / 0x088DE8F0 / 0x088E40D8 | (0.131.0, `object/small_routines.c`, `task/ending.c`, `task/fight_round.c`, `fighter/cpu_scripts.c`, `fighter/buttons.c`, `network/state.c`, 0.228.0) rising while +100 < 0 above +132 + 16; the next step when a record's +2 reaches +119; speeds +96 - +108 << 8; the ending's animation n (0x09358BE0 +280); an object from pool 7's last (0x09514AB0, free 0x095176F4); count-downs +16 / +4 (+43 / +72 cleared; or the other's +81 cleared, +16 = 120); slot fades 0x092E11A0 + n set; an owner's (+88) +536 down, +228 cleared at 0, then object_clear_for_use (three steps); moves with +104 / +108 growing the speeds; falling to +132; +5 cleared from +18 = 768 then moved and animated; the next part on +75 < 0; +692 random from 0x08A53B7C; fighter script starts (+506, +482 = 1, +483 = 3 / 4, routine 1 / 0 / 2 / 0, +78 / +497); +760 bit 14, or +752 bit 4 with +760 / +762 bit 15; both fighters' +424 / +412 / +336 cleared, +360 = 1; how many fighters are character 10 (BATTLE +56 layout 0; 1 for layouts 1 - 3); the session list's first taken (+0 / +4 / +8); the session place +228 + n within +236; 1 while waiting for the host else +236; 3 for NET +42 = 2 / 3 with +44 = 1, else 8; sceNetAdhocctlScan (+20 = 5); sceNetGetLocalEtherAddr + nickname (system parameter 1) at +8; game_text with +3 = 8. Dispatchers (`steps.c`): 0x088E2F48 (a1 +0xD6), 0x088EFF88, 0x088F5B18 (owner), 0x08905E14 (+696 = 1), 0x0895CD24, 0x0895CE40, 0x0895D8A0, 0x0895DAAC, 0x0895E42C, 0x089610B0, 0x08961154, 0x089615F8, 0x08961778, 0x089CF384 (the ending's state in a1), 0x089DA5DC, 0x089DDE90 |
| 0x0884FDC4 / 0x0889D71C / 0x0895E620 / 0x08961448 / 0x089DBEC0 / 0x08880DDC / 0x08881920 / 0x08881ACC / 0x08857254 / 0x08857200 / 0x0889D37C / 0x0887CAF4 / 0x08880E2C / 0x08881978 / 0x08881B24 / 0x08881768 / 0x08961958 / 0x08856EB4 / 0x08908C84 / 0x0884FB5C / 0x08853EE4 / 0x08880D10 / 0x088810AC / 0x089CD490 / 0x089DB634 / 0x089D9BB4 / 0x089DA338 / 0x089D4DD8 / 0x0884E518 / 0x0889DB8C / 0x088D63E8 / 0x0882B578 / 0x0882507C / 0x0882804C / 0x088D6E1C / 0x088633BC / 0x088DC3D4 / 0x088F16D4 / 0x08905718 / 0x0887CA88 / 0x08824114 / 0x0886C040 / 0x088370D8 / 0x088EF8C8 / 0x088798BC / 0x08878C80 / 0x08879A18 / 0x088D595C / 0x088DF068 / 0x088DF46C / 0x088DF4BC / 0x088DF0B8 / 0x088E9CE8 / 0x088DD23C | (0.132.0, `object/object_steps.c`, `network/state.c`, `fighter/cpu_scripts.c`, `fighter/state.c`, `task/fight_round.c`, `task/ending.c`, 0.229.0) objects moving: +5 = 2 above 64 then moved and animated; rising by +100 then +22 down by +77; slowing to a stop (+96 / +104, against facing +11); both speeds growing with facing; +100 swinging to +88 (+108 and +88 turn round); +18 up to 160; sliding left to 0x880000 / 0x780000; sliding off left past -112 before intro stage 7 (BATTLE +44); +82 counting before stage 7; sliding to 0xC00000; the next of 128 places in a table (+11 / +28 / +18 / +22 from +1024 / +0 / +512 / +768); +82 counting with +18 from 0x08A24AA4 / 4BA8 / 4BE4; GAME +69 / +42 gating the next step; animated, then the next part on +77 (+13 down); intro place kind 6 at 0xC0, 0x80; a copy of a fighter's +24 / +338 / +12 - +14 / +86 / +164; animations from 0x08A15488 / 5388 (type, direction), 0x08A165A8 (type), 0x08A299FC (+0, +16) after setup_kind_at; a list-3 object kind 13 type 6 (+10 0x100, +14 0x180, +26 0x90, owner +124); the next step at +119 else drawn; the ending's next animation (+116) then step 0x089DA5DC; moved, +82 restarting from +138 with the next frame; +28 = the 8-byte frame +78 / 8 of +96 (+74 - +77); placed with kind +9 at (x, y), +24 = 7, +86 = 8; +0 / +98 / +100 random of 14 bytes at 0x08A3EAAD. Records: step 4 with an object made ready; the next step once the four fighters' +372 are clear; single object 14 taken (0x092E5100 +10 cleared, small objects reset); +0 counting to 100 (+20 = 0x08A3EB14). Fighters 1 / 3 / 4 as a pair by +337 bit 1 and fighter 4's +810; the record 0x09523720 cleared with its semaphore (+8); the script entry by +346 and health +112 (0x08A43C44 - 12) into +128; +7 = 3 against character 11 with a CPU; the fighter's record 0x09523CA8 + 0x480 n (n from 0x08A22DC0 by layout and +78); CPU start (+373 = 1, +420 = 0x90, +376 = (ISM + 1) * 2 outside mode 16); +81 from +564 with the battle record's +356 = 2; +502 = 1 and strength * 2 + 2 to 0x09524 (add_to_09524); +260 = 14 / 12 by +7, +311 = 2, +312 = 8; script commands branching on ISM X, ISM V, the opponent's +696. Network: 0x10 / 3 / 8 by NET +44 / +42; the ad-hoc link 0x09523740's data by flags (+16 bits 0 / 2, state +20); sceNetAdhocctlConnect (+0xB0, +20 = 1); matching stop / delete / term (+8 = -1); the next step while the session is up (fade out unless failed); the session member by id (+228, list +232). Dispatchers (`steps.c`): 0x088884FC (+128 up, +93 = 1, +3 = 0, step by +92), 0x08961910 (by +5, then drawn) |
| 0x088DD2A8 / 0x088DD314 / 0x088DCE0C / 0x088D0BA8 / 0x089CD960 / 0x0889D5DC / 0x089DA2DC / 0x089DFBAC / 0x08853E34 / 0x088580C4 / 0x08881708 / 0x0889D9C4 / 0x0882DED8 / 0x088FBFD4 / 0x0896688C / 0x0884FC04 / 0x08856FA4 / 0x088792C4 / 0x088817B0 / 0x08881848 / 0x088819F4 / 0x088D6440 / 0x088DC2C4 / 0x088E3B28 / 0x08905BC4 / 0x08961714 / 0x0884FCF4 / 0x0884F8AC / 0x0887E984 / 0x08880B1C / 0x08886590 / 0x0896181C / 0x089A3F24 / 0x0892F82C / 0x089A5550 | (0.133.0, `object/object_steps.c`, `network/state.c`, `fighter/cpu_scripts.c`, `fighter/state.c`, `task/fight_round.c`, `task/ending.c`, 0.229.0) the session member by id as +0x98 / +0xAC, by MAC address (six bytes at +4 of the list +232); eight half-words from 0x08A058A0 + 20 n; a first-time +88 = -(+100) then bounce_by_88; rising by +77 with +74 = 1; the ending's next animation with +14 / +38 cleared; GAME +93 / +98 = 1 and +110 = +66 >> 12 (kinds 1 / 3 copy +68 - +74 to +162 - +168); animations by type from 0x08A165A8 (+15 = 1, +12 cleared); +18 = 0x20 / 0x120 until intro stage 4 (+127 / +119 = 21); kind 3 at (0xC0, 0x78) with 0x08A24A50; kind 0 at (8, -224) with 0x08A29870 +20; fighter 1's fade slots 0 - 7 or fighter 2's 0x40 - 0x47 by +237; +349 flipping with +13 = +349 + +350, step by +5 from 0x08A4991C; 39 words from 0x08A8B6A8 into the routine table +416; +82 random by type (0x08A154A0 mask / offset); a list-3 kind 5 type 7 at intro stage 2; a script branch on the opponent's health; a list-3 kind 1 then freed; thrown (-16.0, 0x14000 / 0x18000) with 0x08A299FC +28 / +32; a record's +0 - +10 = 0 - 5 and three 60-byte rows cleared; 0x1AE49CF1 -> 0x1AE49CF0 under semaphore 0x08B02EA4; result codes (n + 1, eleven errors at 0x08A3EBD8, 0x8041xxxx -> 0x12, else 1); steps by +7 from 0x08A53884 / 3878 by +193; by type 0 (0x08961778 / 0x08961910) unless BATTLE +42; steps from 0x08A154C0 / 0x08A15478 unless BATTLE +37 / +52, then drawn within 0x58 / +128; types other than 11 / 12 from 0x08A24490 unless BATTLE +36; animation 0x30 + 2 n + 0x08A24A3C random; six 16-byte parts from 0x08A257E8; +82 counting by 40 with growing speeds; the CPU's +78 = -1 by its level's mask (0x08A9D5DC); up to two objects beside a fighter one frame in four; frame 3 then next frames |
| 0x088DF400 / 0x088E3ED8 / 0x088DF500 / 0x088EB790 / 0x0880A740 / 0x08835B30 / 0x08880D68 / 0x088818AC / 0x08881A58 / 0x08908EDC / 0x089617AC / 0x089619E0 / 0x08857114 / 0x08857188 / 0x088D605C / 0x088F1624 / 0x089CF3D8 / 0x089D4D60 / 0x0884E3A4 / 0x088594D0 / 0x0882B4E4 / 0x0887802C / 0x089610E4 / 0x0895BEEC / 0x089A2778 | (0.134.0, `network/state.c`, `network/menu.c`, `hud/menu_screen.c`, `fighter/cpu_scripts.c`, `fighter/state.c`, `task/fight_round.c`, `task/ending.c`, `object/object_steps.c`, 0.230.0) the ad-hoc link closed (+184 unmarked, matching +8 stopped / deleted / ended, group left); the network step 0x09523960's first result (+0 its number, +4 the error); the link's flags bit 1 (parameters into +0x1C) / bit 0 (+4), state 1; the network menu on a row (NET +47, NET +0 screens 3 - 5, else 2 below 6, else 0); ten 24-byte text records at 0x092DF840 (+6 / +10 x / y, +12 kind, +16 word, +20 byte); +138 = a slot's bit (0x08E75BA0 + 44 n by +775) when +57 has the side; parts from 0x08A24A98 / 4B9C / 4BD8 while GAME +42 (+69 not negative), then drawn; animated until +75 or BATTLE +42; thrown when the owner's +77 is set (2.0, 6.0, -0.25); +78 round 32 places moving +20 by 0x08A85F14; a list-3 kind 5 type 7 after +82 (at 0x70, 0xB1), kind 5 type 9 at intro stage 6 (-16.0); eight random bytes +14 - +21 of 0x08A3EAAD; frame 6 then next frames back to step 3 (owner +228 cleared); the next animation at +118 from the record's list +280; next frames from +138 until +120; frames by +78 = 8 with 0x08A150C8 (+96 from +28, +82 random). Fighters: the target +92 the nearer of two with health, every 30 / 60 frames by +574; the side ahead (+42 = 3: +348 then +346); a script count +490 against +508; +692 of 0x08A85E90 by health / layout; 39-word routine tables from 0x08A858C4 / 0x08A9D3B8 with fighter_unpack_lists 0x16 / 0x22 |
| 0x088DE6B8 / 0x088DEC74 / 0x088DF188 / 0x088E36EC / 0x088DDAEC / 0x088F84BC / 0x089D4CA4 / 0x089DA7F0 / 0x089DB780 / 0x08834298 / 0x08853F3C / 0x08857008 / 0x0885708C / 0x08880A30 / 0x0889D694 / 0x088ECAA8 / 0x088ECB2C / 0x088ECBB0 / 0x088ECC38 / 0x088885D4 / 0x08888548 / 0x08888828 / 0x088983D0 / 0x08878FC0 / 0x08877AD4 / 0x08878244 | (0.135.0, `network/state.c`, `network/menu.c`, `fighter/cpu_scripts.c`, `fighter/state.c`, `task/ending.c`, `object/object_steps.c`, 0.230.0) the ad-hoc link 0x09523740's events into +16 (0 data +4 bit 0; 1 joined bit 1, +190 = 1; 2 left bit 2; 3 bit 3); its thread +0 ended (free threadinfo, wait, terminate, delete) unless +188; sceNetAdhocMatchingSelectTarget (+140 = 2, 0x80410810 counts as sent; else the first error into +4); the session 0x09523920's members agreeing (+38, +39 + n); a box's text record (+13 set, +14 clear, word +4 rounded up past 32, +12 = 4); an object set from its owner (+121 / +122, +346 from +194, +80, +11 - +14, +38, +16 / +20; owner +228, +536 up); parts from 0x08AB6758 / 6B10 / 6C80 until a record's +2 reaches +119; a fighter's +348 counting while bits 4 - 9 of 0x08E75BAC / BD8 (by side) are up (+346 0x7F / 1, +350); animation by the owner's height (+22 < 65, 0x08A165A8 pairs); +148 = 11, +156 = 0x08A16962 after +82; a list-3 kind 5 type 8 at intro stage 4 unless layout 3's fighter is the CPU; placed at the owner's point (routine table +40 by frame kind +296 -> +9, type, GAME +59 bit 0), facing turned; falling from (0x174, 0) at -1.5 with a random one of 0x08A29870's first two; animations 0x08A3F748 / 74C by the level byte 0x08B03F8C from 0 - 3; three box settings before step 0x088888B4; 2 for a CPU against characters 40 (layout not 0) / 41 (BATTLE +66 = 1); script branches on the opponent's +73 / +78 and on an object out (+536, +228; part 9 to routine 1); a script count +490 / +506 against +508 (part 6) |
| 0x088D08E8 / 0x08961884 / 0x0884FACC / 0x08881104 / 0x0888A954 / 0x088B932C / 0x089D9A80 / 0x088FC37C / 0x088E4044 / 0x0886346C / 0x0882DE3C / 0x088DEFD8 / 0x088DEDE4 / 0x088DC6A0 / 0x088EC7D0 / 0x088EC8DC / 0x088ECFB8 / 0x088ED04C / 0x088EB808 / 0x0886D34C / 0x0882D82C / 0x0882D8C4 / 0x089A2AF0 | (0.136.0, `network/state.c`, `network/menu.c`, `hud/menu_screen.c`, `fighter/state.c`, `fighter/trail.c`, `task/fight_round.c`, `task/ending.c`, `object/object_steps.c`, 0.230.0) pool 7 (0x09513F70) run by kind from 0x08A3CB30 with GAME +66 counting 16 down; moved and drawn on alternate frames by the owner's side; placed by the camera 0x092E88A0's scroll times k / 16 (0x092E5F78 +112) plus +112 / +120 / +116 / +124; sliding by twice +96 to 0xB80000; a box with colours 0 / 0 / 0xC0 (+128 up); pause values 0 - 2 by game_pause_value_ud from 0x08E75BA0 + 0x2C n; an ending object with the camera layer 0x092E8940 +18 / +22 from 0x0951F950 +314 / +318; frames 16 (types 1 / 4) or 15; four 20-byte text records at 0x092DF930 for 0x08A05834 +20's 128-byte strings (x + 0x33, y + 0x68); fighter pairs 1 / 2 or 3 with GAME +137 and step 1 / part 6; fade levels 0x60 by layout (0x08A0F1B4) and slots 0x38 / 0x15 / 0x0F / 0x1A, 0x092E1220 and 0x08E75C44; the ad-hoc thread ended plus the caller's threadinfo freed (+189 cleared in one); members by MAC in 0x09523720's list under its semaphore; the network menu's option texts (0x08B03F8A +0 / +1 / +5 / +6 -> 0x08A015A4 - B0, B4 - BC, 1624 / 1628, 161C / 1620, rows of 0x08A3EA34) and row +129 / +130 by NET +0; button strength +194 / +552 by +366 (144 / 96) from heavy / medium presses; fighters 3 / 4's trails with counters 0x09523C9C / 9A (round 128); steps by +7 from 0x08A9D4BC / C4 / CC by +192 / +193 (+696) |
| 0x0882D648 / 0x0882D6C0 / 0x0882DB10 / 0x0882DD5C / 0x0884F918 / 0x0884F97C / 0x0884FC9C / 0x089D4D20 / 0x08856F00 / 0x089D9B10 / 0x089DA6A8 / 0x089DA74C / 0x088EB8F8 / 0x088D60D0 / 0x088E06D0 / 0x088DD84C / 0x088E307C / 0x088DCA5C | (0.137.0, `fighter/trail.c`, `task/fight_round.c`, `object/object_steps.c`, `task/ending.c`, `network/menu.c`, `network/state.c`, 0.231.0) trails of fighters 1 / 3 / 4 and 1 / 2 / 3 from 0x09523CA8 (0x480 apart); fades 0x80 (slots 0x38 - 0x3D) and 0x60 (0 - 7, 0x40 - 0x4F, 0x15, 0x0F, 0x1B, 0x38 runs) with 0x092E1220 / 0x08E75C44; objects placed by the camera at 14 / 16 after +82 (+124 bit 16 flipping) or +130 (+120 by +96, turning at 481); type from facing with 0x08A15388 +44; +138 down into +82; part 5 at intro stage 5 then parts from 0x08A16F7C; ending objects setting / moving the camera layers 0x092E88A0 / 0x092E8940 from / with the ending cameras 0x0951F950 (+162 / +166 / +164, +312 / +314 / +318); the network menu head row (texts 0x08A3F698, lit by NET +46) and +129 / +93 off row 3; a network fighter record (+22 from +1173, +0 / +2 / +5 / +8 / +11 from +438 / +338 / +386 / +376 / +439, eight random bytes); a list's items unmarked then cleared; a record released (slot +15 in 0x09523C20, +4); the message panel after 181 frames (+30) with a kind-20 text; a target's +144 / +152 / +140 under 0x09523728's semaphore |
| 0x088DD8AC / 0x088E12FC / 0x088E0B04 / 0x088E13AC / 0x088E09AC / 0x088E11C0 / 0x088DC0E0 / 0x088EB6E4 / 0x088218C4 / 0x088F1528 / 0x0887CB3C / 0x0884F7FC / 0x08833068 / 0x0887EBA4 / 0x08880B84 / 0x08853070 / 0x08859418 / 0x08908CD0 / 0x088F5B9C / 0x08933420 / 0x088FC514 / 0x08887E00 / 0x088807D8 / 0x0882B9BC / 0x0886C164 / 0x0887773C / 0x0888722C / 0x0889D2AC / 0x08905614 / 0x0887456C | (0.139.0, `fighter/buttons.c`, `fighter/character_setups.c`, `fighter/counters.c`, `fighter/cpu_scripts.c`, `hud/fighter_labels.c`, `network/state.c`, `object/effect_steps.c`, `object/lists.c`, `object/screen_pieces.c`, `task/fight_round.c`, 0.227.0) a record released with its +0 into *out or 0x08B02EA8; the list 0x095236D4 and a record's lists (+0x1C / +0x10, or +0 / +12 with data +24 / +28) emptied or taken (item +12 / +4 out, 0x81001000 when empty) under the semaphore at 0x08A3EB88; the heap's blocks marked 0x1AE49CF0 unlinked under 0x08B02EA4 (base 0x08B02EA0, 64 KB); a network menu row's start (texts 0x08A3F650 + 12 * +92); objects queued by layer +9 into 0x092E28A0 / 0x092E2928 (counts 0x092E2898 / 0x092E2920) unless BATTLE +36 without +72; script by health then +82 count-down to routine 1; three kind-3 objects kept lowest first at 0x08B02690 when pool 32 has 3 free; +0x70 - +0x82 and +96 from 0x08A15458 by +3; a network clock at +141 / +142 / +143 (to 99); objects of kind 6 every 16 / 8 frames by +73 (0x08A244FE); 2 or 3 kind-0xA objects at a fighter's side; an animation (0x08A15F18) when camera layer 0 reaches 1281 / 14337; targets by BATTLE +56; objects following a fighter's picture (+296 +10) with tables 0x08A51888 / 0x08A43F8C / 0x08A6C0F8 / 0x08A45700; a slide (+104 on +6), wait for BATTLE +18, slide (+108 on +10); an effect on its owner (animation 0x33 + 2 * +78); pads named by +53 pressing 0x83F0; a fighter free to start a move (+4 / +5 / +6, +251, +262, +135, +542, +643, +80, +702, +792 bits); a script command waiting on the opponent's height (+132, +22, +100); a count at +426 as two digits (buffer *0x08A25A48) or the text 0x089FEF64; an object thrown from its owner (0x08A2AB88, flipped by 0x08A2ABC8); a fighter's table from 0x08A53774 with lists 0x08A53810 and a kind-5 follower; both fighters lose one (+112) to routine 1, or routine 2 |
| 0x088F5B50 / 0x088FC4C8 / 0x089333D4 / 0x08908DF4 / 0x0896162C / 0x088FC7F4 / 0x088FC034 / 0x0884E5A0 / 0x0881EBCC / 0x088F2138 / 0x088F601C / 0x0892F4A8 / 0x0886C08C / 0x0883680C / 0x0889D830 / 0x089A53A8 / 0x088E9DD8 / 0x088DD8F4 / 0x088DD418 / 0x088E3CD8 / 0x088DECF4 | (0.140.0, `fighter/character_setups.c`, `fighter/counters.c`, `fighter/round_setup.c`, `network/state.c`, `object/effect_steps.c`, `select/battle_display.c`, `task/fight_round.c`, `task/fight_screens.c`, 0.227.0) objects started from a fighter (+24, +338, +12 - +14) then following its picture; objects placed on their owner (+88) offset by +100 (kept at 0x08B03F94, turned round facing right) / +108 with animation 0x08A518E8, or at its +132 height (animations 0x08A84534 / 0x08A84538, the second facing turned and 0x80 / 0x20 off); a follower stepping layout records while +82 counts down (+32 / +34, type 2 by its record's bit 7, else the owner's +4 word 0x010007xx / 0x0107xxxx); types 1 / 4 falling to 16 below +132; +78 turned by 8 toward the nearer of fighters 1 / 2 (0 / 8 / 16 / 24 past -128 / 0 / 128); the highest of three heights unless a fighter's +579 (then camera_height_by_pair of the other two); fighters' tables from 0x08A45328 / 0x08A49504 / 0x08A6D9A0 (lists 0x08A453C4 / 0x08A495A0 / 0x08A6DA3C, kinds 1 / 2 / 0xD) with a kind-N follower (+40), +86 = +337; a fighter's reset (+125 / +126 / +778, BATTLE +84 / +36 / +13 / +14, GAME +38, +251); CPU levels +375 by BATTLE +56 (0x18 / 8, others the growing value 0x09524A68 >> 3 & 0x1F); rows of 6 at 0x08A297EC by character (0x08A2AC6C words, 0x08ACCABC bytes, +77); an object's lists 0x08A9C3C8 / C3D8 / C524 / C42C and speed by +346 from 0x08A9D770; the frame by screen (routines 0x08A3F310 by GAME +4; mode 6, +145, battle +23, the three object lists, fight effects, end of frame); released records taken off 0x08B02EA8 and +148 cleared down 0x09523720 (lock +8) and the session's members (+232); a session member by count (NET +12 against +228 while waiting for the host); the network message box (+8 kind 8, +12 text 0x08A013C8, +16 list text, +24 / +25); the network thread (0x09523740: name 0x08A01308, entry 0x088DEA78, +188 / +189, result +4) |
| 0x0881EAE0 / 0x0884E420 / 0x0889D7B8 / 0x089DDBD0 / 0x08852A7C / 0x088348F8 / 0x088812AC / 0x088739CC / 0x0886BF84 / 0x0886C6EC / 0x0887BED0 / 0x088E348C / 0x088DE924 | (0.141.0, `fighter/counters.c`, `fighter/cpu_scripts.c`, `fighter/hit_check.c`, `hud/bar_numbers.c`, `network/state.c`, `object/effect_steps.c`, `task/ending.c`, `task/fight_round.c`, 0.227.0) the highest height of fighters 1 / 2 / 4; an object counting +82 down to its animation (0x08A150CC by +3) then turning toward the nearer fighter every +74 frames; a rows object (place 0x164, animation 0x08A29880, -0x10000 up); a row object's start (+92 - 16: colour from 0x08AB6F4A, shades through the jump table 0x08A018E0); an object drifting by +96 until x < -192 (animation 0x08A15F24 by +3, freed by record_free_5); the fight frame's objects (routine by 0x0950FF40 from 0x08A0F954, called with a2 = 0x0950FF40 and a3 = the routine as the original leaves them; 32 records of 0x94 at 0x092E2B88 by +90 / +91 / +92; each fighter's slot marks); the gauge's digits (BATTLE +92 record +346 * 10 >> 7 and +348, 13 rows of 0x08A29888 from 0x08A24B28 / 0x08A24B14); two boxes overlapping (x, y, half sizes at +0 / +2 / +4 / +6, x turned by +11); a fighter's reset when free (routine 1 / 1 / 2 / 0, +73, fighter_may_start) and by its gauge +366 (0x30 / 0x90 / 0x48 by ISM); a CPU script command's special by ISM (+488, +366 48 / 0x90 / 72, +482 / +483, +506, +194, +356 of the battle record, V-ISM activation by +491: +548 / +662 / +664 / +270); network members' +0xD4 state 1 -> 2 and NET_STATE +24 / +30 / +33 / +36 / +37 / +42; the network thread's loop (0x09523740 +20 / +190, 1 s waits, ad hoc state) |
| 0x088811C8 / 0x08881240 / 0x0887C978 / 0x08853CC0 / 0x089CD800 / 0x08831B68 / 0x08888F00 / 0x088DF2F4 / 0x088DEB60 / 0x088DEEC4 / 0x088DEA18 | (0.142.0, `hud/bar_numbers.c`, `object/effect_steps.c`, `stage/objects.c`, `task/fight_round.c`, `network/state.c`, 0.227.0) the gauge's digits object (setup kind 0 at 0x8C, rows 0x08A29888 kept at 0x092E3E98, animation 0x08A29A24; each frame 0xA000 down while GAME +69 >= 0 and +42); a follower stepping layout records until its owner's +4 / +5 / +6 no longer match +100; an object thrown (-0x15000 / 0x7000, pulls 0 / -0x800, animation by +3 from 0x08A165A8) with a kind 0x4F / 7 shadow; an object moving to its target (+112 / +114) after a timer's +2 reaches +120; round markers (list 3 kind 1 / 4 +124, kind 0xE / 6 +92) for a record's fighters +136 / +140 (one, the human, in a network battle); a row's shades by +102; an 8-character name from a MAC address (hex digits of the first three bytes' sum, then bytes 3 - 5); the network threads 0x08A012F0 (entry 0x088DFC34) and 0x08A0131C (entry 0x088DEAC4) started with 0x09523740 +24 and an optional name; the network thread's entry (its loop, then ad hoc control's handler +12 removed and sceNetAdhocctlTerm / sceNetAdhocTerm / sceNetTerm, +193 / +192 / +191) |
| 0x088DEA78 / 0x088DC18C / 0x089E0324 / 0x088D0C08 / 0x088366D8 / 0x08826424 / 0x088A4B30 | (0.143.0, `network/state.c`, `hud/round_banner.c`, `hud/icon_row.c`, `fighter/handicaps.c`, `task/fight_round.c`, 0.227.0) the network thread's outer entry (0x09523740 +188 / +4, then sceNetFreeThreadinfo and sceKernelExitThread); the heap's allocation under 0x08B02EA4 (first run of free blocks 0x1AE49CF0 holding size + 8 rounded to 4, merged as it goes, split past 8 bytes, marked 0x1AE49CF1, data at +8); a screen's banner by kind (0x09525E00 / 0x09525E04, kind at 0x09358C4E, jump table 0x08A01D20 for kinds below 19, list-3 kind 0xD types kind + 0x10 / 0x17, GAME +93 / +94); a picture by slot (the owner's record copied by copy_record_8, pictures 0x08A3CC78, slot table 0x08A058A0 of 20 bytes, the owner's +3 bit per slot); CPU levels for a versus fight (0x10, the side behind on +374 raised by 0x08A0F9F0's random step, an entry's +4 through 0x08A0FA00 for a CPU playing a saved entry); a round's end by record (+5 / +79 / +63 / +70 / +56, the game's +50 / +57, fighters' +336 / +424 / +337 / +373); 17 kind-0x47 objects from the triples 0x08A2B9FF with three fighters by layout, then a list-3 kind 0xA |
| 0x088D0D64 / 0x088D09A8 / 0x08836624 / 0x0889844C / 0x088A1BA4 / 0x08834150 / 0x088DF5B4 / 0x088E0CC8 | (0.144.0, `hud/icon_row.c`, `fighter/handicaps.c`, `fighter/palettes.c`, `task/fight_round.c`, `network/state.c`, 0.228.0) pictures by type and slot (types 1 - 7 / 9 - 15 / 17 - 23 slots 0 - 2 with the owner's byte; 24 / 25 drawn; then game_option_remove_kind 0 unless 0x0950FF4A is 3); a picture object's start (0x08A3CB40: 8 bytes a type, picture / x / y / layer; slots from 0x08A058A0, pictures 0x08A3CC78); CPU levels for a fight (0x09524A6A 0x280 / 0x780 by GAME +137; by layout, versus for GAME +57 3, else 0x10); a CPU's character swapped against its opponent's (0x15 / 0x21 / 0x23 / 0x1E / 0x28 / 0x29, BATTLE +56 / +66, GAME +114 / +146; 0x25 counts as 0x15; becomes 0xA); colours picked again while two of the same character (0x15 / 0x25 alike) share +376, 15 times at most; a hold counter (+350 frames, +346 ticks of 0x7F, +348 rounds, +340 on at the end, the side bit off the game's +42; text 0x08A0F8C8 by +348 at 0x78 / 0x150); the network scan's results (+16 bits 3 / 0, +20 5 / 6, block +184 from heap_alloc, sceNetAdhocctlGetScanInfo); a 16-byte item added to a record's list +0x10 under the network lock |
| 0x088289A4 / 0x0882D998 / 0x0881E8B0 / 0x088EBEF8 / 0x08852DB0 | (0.145.0, `task/fight_round.c`, `network/menu.c`, `stage/objects.c`, 0.228.0) each fighter's pause check on screen 3 (unless the game's +89 / +93, the battle's +14), then on a pause 0x0950FF40 cleared, the fighters' kind 0 call and in mode 2 0x0950FF60 +0 - +3 / +21 / +22 cleared; +135 cleared; the fighters' +237 into a record's +37 with +38 fading the layout (kind 9 with 0x12C for those flagged) or the fade reset; the edges of three fighters (x -/+ half width +232, lowest / highest) unless one has +579 (then camera_span_by_pair of the other two); a network menu item's start placed by type through the jump table 0x08A01630 (x 0xC0 / 0x110 / type * 16 - 0x90, y 0xF0 less 0x08A3EA34's row byte +3, 11 bytes by NET +47); four kind-0x48 objects from a row of the x table copied from 0x08A15FBC (0x48 bytes, 4 halfwords a row, 0xFFFF ends), random x / y, -0x18 or -0xA by camera x 4864 - 12288 |
| 0x0881E728 / 0x08874224 / 0x088DE734 / 0x089DDCD4 | (0.146.0, `task/fight_round.c`, `fighter/hit_check.c`, `network/state.c`, `hud/round_banner.c`, 0.228.0) the camera edges of fighters 1 - 3; the hit checks: each hitter (0x09517700, count 0x095177C0, last first) against each hittable (0x09517760, count 0x095177C1) not itself, both running, not +270, not kind 0x17 / 0x22, with a box number at +256's first byte (boxes at +208, 8 bytes), the first overlap running the hitter's step by +255; ad hoc matching for modes 1 - 3 (sceNetAdhocMatchingInit 0x8000, Create with port 0x22B, 0x800, 5 s / 10 s / 3 / 0.5 s and the handlers 0x088DE664 / 0x088DE680 / 0x088DE69C on the stack, id at 0x09523748, Start 0x10 / 0x2000 / 0x10 / 0 with the option); a banner's fade by +92 - 16 through the jump table 0x08A01930 (+136 up / down by 8 or 6, GAME +93 / +94, 0x09525E00 / 0x09525E04, +124) |
| 0x089DD9F0 / 0x088DF10C / 0x08834FF0 / 0x089DDEEC | (0.147.0, `hud/round_banner.c`, `network/state.c`, `hud/menu_screen.c`, `hud/scroll_list.c`, 0.228.0) a row object's step by +92 below 16 and +128 (panel_by_type_6f20 / turn_then_free_with_parent, row_start_by_92 / banner_fade_step); ad hoc matching in a thread record's mode (+24) with the data's +0x88, then sceNetAdhocctlGetParameter into +0x1C, the matching ended on a failure; the pause menu's texts (title 0x089FE360 / 0x089FE36C / 0x089FE378 by the game's +89 bits at 0x90, 0x58; rows 0x08A0F96C, 12 bytes: text, font, x, y, lit 3 / 9 by the record's +8; the confirm question 0x08A0F960 with byte 9 = 0x9C and answers 0x089FE384 / 0x089FE388); a text scroller (+20 speed, +24 x / +28 y 16.16, +40 the first line; lines from 0x08AB7378, 0xFFFF ends, drawn from 0x08AB6F60: colour, x, text; 18 at 16-pixel steps, font 7, x + 0x110 less the speed's slope) |
| 0x089DDEC4 / 0x0882DB4C / 0x088ECD14 | (0.148.0, `hud/scroll_list.c`, `task/fight_round.c`, `network/menu.c`, 0.228.0) a text scroller's start (+4 = 1, +40 / +1 cleared, run once); on unpausing, with BATTLE +37 slot 0x19 faded full and 8-slot runs from 0 / 0x40 / 0x48 for the fighters flagged at +237 by layout BATTLE +56 (else fade_reset); the network menu's status line at x 0xC0 by 0x08B03F8D (0 - 7 through the jump table 0x08A016D0: texts 0x08A015DC + 8 n; 129 0x08A015CC; 130 0x08A015D4), y from 0x08A3EA34's row byte +4 |
| 0x088EBC84 / 0x0885414C / 0x08896B8C | (0.149.0, `network/menu.c`, `stage/objects.c`, `select/cursor.c`, 0.228.0) a network menu row's step (rows 0 - 3: panel +132 = 0x08A3F650 + 12 n from 0x08A3F6DC / 0x08A3F6FA / 0x08A3F5F0 / 0x08A3F6E6 / 0x08A3F6F0 when NET +46 changes, shade 0x60 / 0xFF, the chosen one 2 bigger; row 5 its kind 0x82 / 1 marker at +124; then +129 / +93 by net_menu_on_row 2); a critter wandering a stage (+116 wait, +76 / +77, +112 direction, +96 / +100 / +104 / +108, ground y 64, edges 1120 / 160, animations 0x08A165A8 / 0x08A165AC); the select grid's 36 cells (game_select_barred: cell 0xFF in 0x08A26F60 by 0x08A26FCE, picture from 0x08A27020 on +4 or +688 of 0x08A28418 by 0x08A2708C) and the entry rows (0x09523454, 0x3C an entry, 0xD0 a side; slots 0x08A26FC2; +286 0x27 or from 0x08A27080), or the saved entries 0x09358528 / 0x0935887C cleared with NET +35 or the screen's +184 |
| 0x0882A5B8 / 0x08867060 | (0.150.0, `task/fight_round.c`, `fighter/cpu_scripts.c`, 0.228.0) a round's results (0x09523C88: +0 time bonus 100 x value_by_55, +4 vital 100 x the winner's health (layout 3 the pair's average, 0 below 0, 0x90 counts 300; with the game's +137 plus +108 x 5 / 60 and 200 for stage 1 - 6 at 0x09517E09), +8 the level from fighter_level_by_9, +12 the highest combo +357 by layout / side) added to the winner's score (+392 = +352 - +396) and kept in the side's +784 record +36, the game's +8 / +20; a fighter's +772 by matchups (lists 0x08A21778 by character, opponent / value pairs ending at bit 7, values through 0x08A1988A human / 0x08A19890 CPU) or 0 / 3 / 8 in the special cases (GAME +74 / +137 / +114 / +146, BATTLE +56 / +79 / +5 / +159, 0x09517E2A) |
| 0x08892A98 / 0x0889783C / 0x08898C6C | (0.151.0, `object/ranking.c`, `hud/fighter_labels.c`, 0.228.0) a fighter's ranking records after name_entry_step: unless the time (+350 / +346) runs on before +463 = 4 (then name_panel_texts), GAME +82, +341 / +347 / +459, name_replace, and its letters (+456 - +458 through 0x08A26DC0) into the score table (1 + ISM, 6 for an entry) at +460 and the versus table (4 + ISM, 7) at +461 (+462 the better), places under 38; with BATTLE +79 only the other modes' tables at 0x08A07268 (160 a mode, 16 an entry, places under 10); the fight's name plates (kind 0xE, pairs at 0x08A27361: type / fighter, -1 ends, bit 7 only from set 3 on) for the fighters by set (layout, + 3 in modes 0xD / 0x13 / 0x11 and specials; +411 bit 5, the game's +57), one for fighter 4 when the first has +411 bit 5, then the VS backdrop; a name plate's start (display side, places 0x08A2A136 / heights 0x08A2A13E / 0x08A2A144 / 0x08A2A13A by side, speeds -0x196900 / 0x19600, animation 0x08A2773C; waits for BATTLE +81 or GAME +20 = 3) |
| 0x088BD4A0 | (0.152.0, `object/ranking.c`, 0.228.0) a ranking row's cells (6 bytes: x, y -12, glyph) from entry *0x09525DE8 + 20 n (n = +10): into 0x08A3848C + 84 n the place (rank + 0x87, suffix 0x9A + n for the first three else 0x9D; two digits + 0x63 from 10th), the name's letters (index_in_3af8c + 0x6D at -0x68 + 16 i) with shadows into 0x08A392CC + 18 n at y -10 (a kind-0x22 type-4 object at +104 / +48), then the score's 7 digits (+0, leading zeros left out, from -0x28) or for entry kinds 3 and up (+14) the count +12 and 0x9E; the last cell marked with bit 15, a kind-0x22 type-5 object at +108 / +40 |
| 0x088BCDD8 / 0x08875FB8 | (0.153.0, `object/ranking.c`, `fighter/hit_check.c`, 0.228.0) a ranking row's start (the entry's new flag +15 into +121, placed from its layer's camera +0xE0 / +0x104 sliding -0x80000, the face kind 0x23 / 1 with its ISM plate list-3 kind 0xB / (+14 mod 3) + 1 linked both ways, the box kind 0x23 / 9, its cells, +156 0x08A3848C, animation 0x08A39234 by row, a new first place 0x180 right); two fighters' bodies pushed apart (box +220 by +256's byte 3, 8 bytes x / y / half width / half height; not with +135, health below 0 or +282; both +648 on; walls +238 1 / 2, air +712 / +73; the overlap << 16 on +16, half each when both free or both in the air; the case of A at a wall alone compares its side with 1, as a delay slot leaves it) |
| 0x088BD158 / 0x08873D5C | (0.154.0, `object/ranking.c`, `fighter/hit_check.c`, 0.228.0) the first ranking row's start (GAME +10 = 0xFF78); the fighters pushed apart in pairs by layout BATTLE +56 (0: 1 / 2, or 2 / 1 with fighter 1's +653, cleared on both; 1: 1 with 3 and 4; 2: 2 with 3 and 4; 3: 1 and 2 with 3; +648 cleared on each pair first) |
| 0x088ED1C8 | (0.155.0, `network/menu.c`, 0.228.0) a network menu item's step: the status bytes 0x08B03F8A +0 - +8 from GAME +47 / +77 / +46 / (+118 1 0x81, 2 0x82, else +48 & 0xF) / 0x09523C00 empty / +119 / +156 / NET +265 / +266, or with NET +263 from 0x09523C00 +2 - +8; off the chosen row (NET +47) hidden and stepping (+4 -1 on later rows, +1 on row 0); on it, unless its type (+3) through the jump table 0x08A016F0 names an option byte of 0x08A3EA34 (11 a row) that is 0, or is 20 / 25, its routine from 0x08A3F7A8 by type (a1 = type, a2 = 1), drawn while +1 |
| 0x088158A4 | (0.156.0, `gfx/picture_lists.c`, 0.228.0) the fighters of the layout (BATTLE +56: 0 fighters 1 / 2, 1 1 / 3 / 4, 2 2 / 3 / 4, 3 1 / 2 / 3) matched against a list of three characters (s16 each, fighter_character_for_display): for row k each fighter not yet taken gets by its side (+337 * 4) row k of 0x092D9EC0 / 0x092D9ED0 / 0x092D9EE0 into 0x08E75AD8 / 0x092D9D40 / 0x092D9E00, k into 0x092E89E8 and into 0x09358BD0 + 4 i; returns the taken bits with 0x10 / 0x100 / 0x1000 per row |
| 0x0888FF38 | (0.157.0, `object/batch_steps28.c`) the fight HUD's stun gauges (layout 0 only): shades at +0xF4 +36 - +51 (8, or 0x10 when not halted or paused); per fighter 1 / 2 (not +313, not +792 & 0x820010) cells +0x6B4 / +0xCF4 (full: +556, + 0x59 for side 1), +0x634 / +0xC74 (bar: +556 - +557 + 0x110 / 0xB2, hidden below 273 / 179), mark +0x734 / +0xD74 (blink 0xB9 / 0xB8 / 0xB7 or 0x5B / 0x5A / 0x59 by HUD +9 when the bar is under 17); hit flash timer HUD +26 / +46 (0xFBC8 at 0x20 / 0x2C, 0x30 on +698 with +599); palette words 0x092E14FC / 0x092E153C from 0x092DFB9C / 0x092DFBDC (0xFFFF with HUD +6 bit 1), 0x092E12D8 = 1 when changed |
| 0x0888F9D4 | (0.158.0, `object/batch_steps29.c`) the fight HUD's pop-up cells (not in mode 2): side 1 fighter HUD +12, cells +0x334 / +0x374 / +0x3B4, timer +28 (cell, count, value), kinds 0xC - 0xE; side 2 fighter HUD +32, cells +0x974 / +0x9B4 / +0x9F4, timer +48, kinds 0x25 - 0x27; a waiting cell (0xF3) set off by +378 / +379 / +380 (while the other fighter has +309 only the first, by the last set, +378 not 4): colour 0x83, value from 0x08A26DA0 by k & 0xF (+10 bit 6, +20 bit 5), shown 0xF5 / 0xF4; when the timer runs out the cell (HUD + 0x34 + 64 n) takes the value, coloured 0x82 for 205 - 207 and 0x81 for 207 - 212 |
| 0x088CFCCC | (0.159.0, `object/batch_steps30.c`) a row object's setup (state 0 of the step at 0x088CF564): +128 counts up; +93 = 1, +55 = 6, +136 = 0xFF, +98 = 0xFF, +56 / +1 / +3 / +12 / +24 and the shades +36 - +51 cleared, +94 cleared unless kind 0 / 0xB / 0xE; then by kind +92 (0 - 16, table 0x08A000D0) its place +6 / +10, size +14 / +26, shades and flags; kind 1 takes x from 0x08A3CA60 by the game's +6, kind 12 moves y up 32 a step by +96, kinds 14 / 16 have two looks by +94 / +96 |
| 0x0888F0EC | (0.160.0, `hud/health_bars.c`, 0.228.0) the fight HUD's health bars (a leaf): who each side shows by BATTLE +56 (0 fighters 0x092E3EA0 / 0x092E4338; 1 / 2 a fighter and its partner +92, else 0x092E47D0; 3 0x092E47D0 and its partner, else 0x092E3EA0, the side by BATTLE +136's +337; markers +694 / +2294 from 0x08A26D40 by +337), into HUD +12 / +32; health +112 into +20 / +40, the red part +22 / +42 dropping 1 every fourth frame (+24 / +44, not while GAME +89 / +145) and never below health, both held to 0 - 0x90; bars +0x1B4 / +0x1F4 (x 0xB0 - length) and +0x7F4 / +0x834, positions +752 / +816 / +2352 / +2416 from 0x08A26D76 / 0x08A26D4C by +338; colours from 0x08A26CA8 by HUD +16 / +36 (0x39E under 43 health), bright, or dimmed with BATTLE +37 or GAME +89 / +145 |
| (328 small functions) | (0.164.0, `object/batch_tiny1.c`, `object/batch_tiny2.c`, `object/batch_tiny3.c`) the first functions the fighter scenarios made ready, 2 - 8 instructions: empty handlers and fixed answers (many per character), counters on +4 / +5 / +9 / +17 / +128, one-call wrappers (0x088231C8, 0x088233BC, 0x088219B0 animate, 0x088215C4 draw, 0x088764A8 and others; frame and return address kept), places moved by their speeds (x +16 by +96 / +104, y +20 by +100 / +108), fighters' +117 / +698 marks, the network session's getters (0x09523820 +4 / +172 / +228 / +232 / +236) small table reads, animations from tables (0x08A24F80, 0x08A53DF0, 0x08A6129C, 0x08A6F05C), falls with a pull, and owners' links (+40 / +44 / +228) cleared before an object is freed (0x08A0E264, 0x08A0F3D2, 0x08A0F604, 0x08A22D30, 0x08A2AB84, 0x08A2B35C, 0x08A302A8, 0x08A3E960, 0x08A5837C) |
| (22 small functions) | (0.166.0, `object/batch_tiny4.c`) wrappers that step a counter or take a value first (animations from 0x08A53DF0 / 0x08A6129C / 0x08AAE47C), an owner's count of its objects (+536) going down with +228 cleared at 0, objects moved on both axes by their speeds |
| (32 small functions) | (0.166.0, `object/batch_tiny5.c`, now in `gfx/palettes.c`, `object/effect_steps.c` and `fighter/move_ticks.c`) 0x0880AEA8 the palette copy (a3 slot into 0x092DF980 + 32 a slot, t0 x 16 colours, then 0x092E0980 = 1); objects set up from their fighter (+24, +3 character, +12 - +14); moves with a height test (+22 against +132); dispatchers with a field set first; a new list-0x24 object with its owner at +88 (0x089B2A64) |
| (30 small functions) | (0.166.0, `object/batch_tiny6.c`, now in `gfx/palettes.c`, `object/effect_steps.c` and `fighter/move_ticks.c`) palettes loaded through 0x0880AEA8 (0x08A03C00 into slots 0x15 on; 0x08A328B8 into 0x20; the fighters' palettes at 0x092D9E00 +32 / +52), objects moved the way they face (+11), set up from their owner (+88) or fighter, owners' links (+40 - +48) and counts (+536, +502), a fighter nudged by its held direction (+362), the CPU's routine by held directions (0x08A70A40), a value by health from 0x08A8AA9C |
| (22 small functions) | (0.166.0, `object/batch_tiny7.c`) four whole-frame step dispatchers (tables 0x08A245D8, 0x08A516D8, 0x08A766F4, 0x08AA3D68); palette loads through 0x088969BC (0x101; a x 24 + b x 4 + 0x148); 16 colours 0x092EEDC0 -> 0x092E0160; set-ups from a fighter (+86, +164 too); a new list-0x3A object linked at its owner's +48; a throw towards a place (0x089BB148) |
| (23 small functions) | (0.166.0, `object/effect_steps.c`, `fighter/palettes.c`, `fighter/cpu_counter.c`, 0.220.0) moves with stops (by facing, by +78), objects at their owner's place moved by +112 / +114, a fighter's palette by +657 / +376 from its routine table's +132, the CPU's script count +506, steps held while BATTLE +37 is set (tables 0x08AAA320 / 330 / 340), values by health (0x08A4732C, 0x08A6D0AC), new list-0x33 objects linked at the owner's +40 |
| (25 small functions) | (0.166.0, `fighter/commands.c`, `fighter/move_starts.c`, `object/effect_steps.c`, `gfx/palettes.c`, `network/state.c`, 0.220.0) two-button checks on +760 (LK + HP or LP + HK; MK + HP or MP + HK), a fighter's state reset at a move's start (+6 = 7 / 8), x speeds from per-move rows (0x08A95808, 0x08A9C034) mirrored by facing, nudges (0x08A58518, 0x08A762C4), palettes from 0x08A2C7A8, set-ups from an owner, targets of character 0x1E / 0x1F (+600) |
| (22 small functions) | (0.166.0, `object/batch_tiny10.c`, now in `object/effect_steps.c`, `fighter/specials.c`, `fighter/palettes.c`, `fighter/cpu_counter.c`, `gfx/palettes.c` and `network/state.c`) a move's strength +194 (0 - 2) from the punches / kicks pressed or released (0x0886DB94 / 0x0886DBE8), palettes by colour from the routine table's +132 / +136, the CPU's script step (0x0887A8B0), the script reader's next entry (0x0891DD1C: 8-byte entries, +6 the step), texture palettes by pairs (0x088199CC), owners' links cleared before freeing, new list-0x30 / 0x31 objects, session checks (0x088D59A0, 0x088E3F44) |
| (22 small functions) | (0.166.0, `object/batch_tiny11.c`, now in `fighter/move_ticks.c`, `fighter/palettes.c`, `network/state.c` and `object/effect_steps.c`) steps that run only while GAME +40 is clear (tables 0x08A2ABF4 / AC4C / AC5C / ACD0, else 0x0889DB2C), while BATTLE +42 is clear, while an object matches its owner (+338 / +139); a one-colour palette built on the stack (0x08870140); nudges by held directions; blinking by +139 / +140; the network record's count (0x088D6E74: restarts at 0x08A3EABC / 0x08A3EB14) |
| (22 small functions) | (0.166.0, `object/batch_tiny12.c`) hit marks +117 chosen by guarding (+696: 0x088717E8 / 0x08871808, else 3 / 4 / 6 / 7 and 0x08871A84), the flash palette (0x0886F194: slots 0 / 1 white through 0x08870140), two-button checks on pressed or released, steps held by GAME +40 / BATTLE +37 / +42 or an owner's character, a new list-0x37 object, the network state at 0x095236CC |
| (20 small functions) | (0.166.0, `object/batch_tiny13.c`, now in `task/fight_screens.c`, `fighter/cpu_counter.c`, `fighter/specials.c`, `fighter/step_choosers.c`, `fighter/move_ticks.c`, `fighter/palettes.c`, `hud/bar_numbers.c` and `object/effect_steps.c`) 0x0880D62C the four fighters' extra pictures each frame (0x0880D68C; not while BATTLE +36 or 0x08E7602C), a record's frame calls (0x08893D94), steps from one of two tables (by +3, +430, the CPU flag +373), the CPU's script choices by guarding / +536 / +228, speeds from 16-byte rows (0x08A5853C), set-ups from an owner, a palette by n + 5 x colour - 24 |
| (20 small functions) | (0.166.0, `object/batch_tiny14.c`, now in `fighter/specials.c`, `fighter/hit_check.c` and `object/effect_steps.c`) moves started when 0x0886BF84 allows (step 1.0.7.0, then 0x089439DC or the punch's strength), objects set up from a fighter (0x0887CC00; INGRID 0x29 gets 0x089CCEC0's linked object), a wobble by counts +0x5E / +0x5F, a range check against character 0x1B (0x0898155C), the palette at 0x08ACCD34 for kind 2 (0x08847C90), steps held by BATTLE +42 |
| (10 functions) | (0.166.0, `select/battle_display.c`, `hud/menu_screen.c`, `gfx/palettes.c`, `input/pad.c`, `fighter/hit_check.c`, `fighter/cpu_scripts.c`) the select / VS screens' objects arriving (0x0889EB40 / EF94 / F76C: at once with BATTLE +81, else by 0x0889CEA4 / CE64, then their bit 1 << +3 / +10 in GAME +20), 0x0880B74C the palettes uploaded each frame (0x092DF980 -> 0x092E12E0, 0x800 colours, flags 0x092E0980 / 0x092E12D8), the three pad records at 0x08E75BA0 reset (0x08804ECC), a name panel set up from its source (0x088A02EC), palettes by GAME +17 (0x088B1B00) |
| (10 functions) | (0.166.0, `fighter/cpu_scripts.c`, `fighter/palettes.c`, `hud/menu_screen.c`, `select/battle_display.c`, `object/intro_steps.c`) a mirror match's second colour (0x08824164: same character by 0x08830334, 0x15 and 0x25 as one, then the other's +376 moves on 0 - 5), palettes by side from 0x092D9E00 (0x0886EE28), palette cycling (0x088AD7CC, 0x088AFFE0), palettes from a frame list (0x0889FCCC), the select screen's name panels (0x088A01BC), the ticker's move (0x088B1810), an intro object (0x08858C5C), the CPU's script choices |
| (8 functions) | (0.166.0, `select/battle_display.c`, `fighter/palettes.c`, `hud/menu_screen.c`, `task/fight_round.c`, `fighter/cpu_scripts.c`) a team's colour clash check over its three fighters (0x08824200), frame-list palettes started / counted (0x0889FC34 / FC84, lists 0x08A2AF04 by BATTLE +102), an ENTRY's panel (0x088CE89C: records 0x354 bytes at 0x09519588, places 0x08A3C9DC, palettes 0x08ACC480), Survival's objects (0x08881CF0), two palette sets of a fighter (0x0886F5D8), the CPU's script choices |
| (8 functions) | (0.166.0, `select/battle_display.c`, `object/entry_screen.c`, `hud/menu_screen.c`, `object/intro_steps.c`, `gfx/textures.c`, `fighter/hit_check.c`) the select screen's ISM box (0x0889AD44: y from 0x08A2A9DC by the fighter's +386, blink frames at +0x52 / +0x53, palette 0x138 + 4 x (ISM + 1) + frame into slot 0x14 + side), an ENTRY panel's set-up (0x088CE834), a panel growing to 160 (0x088888E8), the intro's name plates (0x08858BA0), the ticker's step (0x088B174C), a texture record freed (0x089E06BC: 24-byte records at 0x08B0C334, count 0x08ACCD84), hit marks by the opponent's state (0x088715C0 / 0x08871730) |
| (7 functions) | (0.166.0, `select/battle_display.c`, `gfx/textures.c`, `hud/menu_screen.c`, `fighter/hit_check.c`) the ISM box's steps (0x0889ACFC / AC50 / ACA4), a texture set freed (0x089E157C: +4 entries of 12 bytes, the record at +8), the mode's title panel (0x088B58D8: picture 0x18 + 0x08A37790[GAME +114]), a hit taken (0x08871358: blocked unless +73 / the hit record's +72, else +117 = the hit's +13 and its routine from 0x08A21DCC) |
| (6 functions) | (0.166.0, `gfx/textures.c`, `select/screen.c`, `select/battle_display.c`, `fighter/cpu_scripts.c`) textures freed when a screen is left (0x08813744: sets 0x08A054C0 / 0x08A05048; 0x088AC618: 0x09358408; 0x0881369C: 0x60 - 0x62 with the slot-30 picture list / tile set / palette entries; 0x08813770: the select screen's 0xA0 - 0xC3, 0x90 - 0x93, 0xD0 - 0xDA), a VS portrait's set-up (0x0889CAF8), the CPU's script choices |
| (6 functions) | (0.166.0, `select/battle_display.c`, `hud/round_banner.c`, `hud/menu_screen.c`, `select/screen.c`, `fighter/hit.c`, 0.232.0) the VS screen's name (0x0889E8E4: its GAME +20 bit after +82 frames, palette lists at +0x60 / +0x68) and portrait (0x0889E9F8: x 0x78 / 0x108 by side, moved on at GAME +20 high byte 2), the intro banner (0x08854D28: palette 0x63C + 0x08A16B34[stage], animation 0x08A16A90 by BATTLE +63), the ticker's palette cycle (0x088B1C3C), the select screen's textures freed on the way in (0x088139CC), a hit's reaction by kind and +722 / +724 (0x08871420) |
| (5 functions) | (0.166.0, `fighter/fighter_frame.c`, `select/screen.c`, `hud/menu_screen.c`, `object/object_steps.c`) the fighters' drawing order into 0x092E22E8 / EC (0x0886D764: by +135 / +261, else the frames' records' +7), slot 29's picture list / tile set / palettes allocated (0x08814670: 0x4400 / 0x2F400 / 0x400 bytes, held at 0x08A055EC - F4) and freed with slot 13's (0x08814574), a ticker object's start (0x088B15F4), an intro object shaking its owner (0x088589FC, offsets 0x08A1759C) |
| (5 functions) | (0.166.0, `select/screen.c`, `select/battle_display.c`, `object/effect_steps.c`, `fighter/cpu_scripts.c`) the select screen's start (0x088CC73C: GAME +2 on, slot 29, 0x08B02E70 cleared), its twelve portrait frames (0x08881BEC: list 0xD, types 0x08A24C04, y 0x08A24C10, the last tied to BATTLE +112's fighter), the VS name plate (0x0885893C), a fighter's three effect objects (0x0887CE20: lists 0x08A22DE0, kinds 0x08A22DF8), the CPU's script checks (0x0887AF50) |
| (4 functions) | (0.166.0, `select/battle_display.c`, `task/mode_menu.c`, `hud/menu_screen.c`, `hud/strips.c`, 0.232.0) the VS portrait's other half (0x0889EC8C: steps 0x08A2B158 by +10, side 1's slide-in from 0x1F0), a vs panel's speeds from 16-byte rows (0x088ACEEC: 0x08A2CB78 / 0x08A2CBD8), a ticker picture with eight palettes (0x088AFB30), the two black side bands drawn each frame (0x0880A930: flat vertices at 0x08AD92F0, x from the floats at 0x08E75A04 / 0x08E759E8) |
| (4 functions) | (0.166.0, `hud/health_bars.c`, `task/fight_round.c`, `select/battle_display.c`, `select/screen.c`) the fight HUD's frame (0x0888D788: its 54 cells' shades 0x40 / 0xFF, then 0x0888F0EC, 0x0888D8BC, 0x0888F9D4, 0x0888FF38, 0x0888D924, 0x0888DA7C), the music's pace by the clock / the player's health / BATTLE +13 (0x08836F24, through 0x08836E60), the VS mode banner (0x0889F4C8: animations 0x08A283EC), slot 8's lists put back on the select screen (0x08814134) |
| (4 functions) | (0.166.0, `select/screen.c`, `select/battle_display.c`, `hud/round_banner.c`, `hud/menu_screen.c`) leaving the select screen (0x08814260: slot 8 back, wait on 0x08E7606C with 0x088054F0, 0x08E75C4C = -1), the VS stage name (0x0889E7B0: rows 0x08A2B120), the intro's second banner (0x088555BC: animations 0x12 / 0x13 by BATTLE +76 / +13, else a resting one with a list-5 object), a mode screen's tickers reset (0x088ABE98: 0x08B027B0 / E0 / 0x08B02810, four list-0x35 objects, palettes 0x08A32BD8) |
| (3 functions) | (0.166.0, `hud/menu_screen.c`, `select/screen.c`) OPTION MODE's screen (0x0884644C: palettes 0x08A13128 / 0x08ACCCD4 into slots 0 - 2, 0xD - 0x11, kind 6 also 0x08ACCD34, steps 0x08A1326C by +3) and the mode screens (0x088CDFE0: palettes 0x08A3C6A8 for kinds under 19, steps 0x08A3C8CC), the select screen's chosen fighter's portrait (0x08813AC4: archive 0x90 + character, 0x13 / 0x25 as 0x11 / 0x15, colours from 0x0932DE00 / 0x0932E080) |
| (3 functions) | (0.166.0, `select/screen.c`, `select/battle_display.c`) the select portrait cleared (0x08895B6C: 0x08813AC4 (-1, 0), BATTLE +82 = 2), leaving the select screen for the human side's fighter's own pictures (0x08814D94: slot 26 put back, archive by +338 from 0x08A03500, waits for the loader), the VS screen's fighter name plate (0x088985B0: by side and CPU, pictures 0x0889844C / 0x088983D0 / 0x0889693C / 0x0889858C) |
| (4 functions) | (0.166.0, `select/screen.c`, `input/pad.c`, `task/mode_menu.c`, 0.232.0) a pad's buttons each frame (0x08804F50: held through the masks at 0x08A02DF4, pressed / released, auto-repeat by +40 / +41), the select portrait's timer (0x08895B34), two mode-screen set-ups (0x088AD00C: rows of 0x08A2CBE4 / 0x08A2CC14, palette 0x08A31718; 0x088AD89C: palette 0x08A31758, animations 0x08A2CE68 / 0x08A2D044) |
| (4 functions) | (0.166.0, `select/vs_slots.c`, `select/battle_display.c`, `task/mode_menu.c`, `fighter/hit_check.c`, 0.232.0) a fighter's figures for the select / VS screens (0x0886CE24: rows at 0x09358468 / 0x093584C8, the highest of three 0x0886CF78 figures), the VS portrait kept to its fighter (0x0889B3B4: palette 0x0889697C, animations 0x08A27A50), a select slot's pictures loaded (0x08813538: archive from 0x08A03680, tile area 0x092DB240 + 2 KB x slot), a mode screen's flashing palette (0x088AFE7C: 0x08A30718, 28 steps, slot 0x1F) |
| (4 functions) | (0.166.0, `select/battle_display.c`, `fighter/hit_check.c`) the VS portrait's steps (0x0889B344 / 0x0889B254 / 0x0889B2AC, each then 0x0889B3B4) and a fighter's twelve figures (0x0886CD5C: chains of 10-byte steps, 0x0886CE24 for n = 11 - 0) |
| (4 functions) | (0.166.0, `fighter/state.c`, `hud/menu_screen.c`, `select/screen.c`) a fighter's start on the fight (0x088711F0: entry wait +586, entry steps 0x08A21C4C / 0x08A21D0C by the player's +13), the main menu's set-up (0x088A9BF0: tickers reset, list-0x31 / 0x36 objects for two players, palettes 0x08A31758 / 0x08A329D8) and title (0x088AFD14: y by GAME +10, palette 0x08A321F8 / 0x08A34158, animations 0x08A2EBA0 / 0x08A2ED04), the select screen's background loaded (0x08813D04: buffer at 0x08A0581C, 256 colours into 0x092E0180) |
| (4 functions) | (0.166.0, `hud/menu_screen.c`, `task/fight_round.c`, `select/battle_display.c`, `fighter/palettes.c`, 0.232.0) a menu cursor's pulsing shade (0x088889A0: 0x40 - 0xA0 by 2, state 0x0950FF4A, rows 0x08A261BC), whether a character may be picked (0x0882F024: the taken list 0x09517988, 4 / 0x12 and 6 / 0x14, 0x08831798), the VS fighter banner's set-up (0x088FBE4C: tables 0x08A49410 - 0x08A49460), the VS fighters' colours (0x0881304C: slots 0 / 0x40 / 0x48, 8 x 256 bytes for character 0x29, else 5 x 160) |
| (4 functions) | (0.166.0, `task/fight_round.c`, `select/battle_display.c`, `task/mode_menu.c`, 0.232.0) the CPU's opponent picks (0x0882EEE8: random mod 42 against 0x08A0EA24's lists; 0x0882EF74: 11-byte chance rows from 0x08A0ECC0), the VS screen's start (0x088965E4: characters 0x092E89DC to 0x08E75C48, fighters' colours by the line-up +56, VS palettes into slot 0x38), a mode screen's panel set-up (0x088AF3E0: palettes 0x08A35100 / 0x08A35180 into slot 0x20) |
| (3 functions) | (0.166.0, `select/screen.c`) the select screen's list 18 buffers made and loaded (0x08814ED8: 0x2000 / 0x16C00 / 0x800, kept at 0x08A055F8), a list's buffers freed (0x08812DDC: lists 13 / 18 from 0x08A055DC, else 0x089E157C), the VS stage background loaded (0x08813818: 0x092E89F8, archive from 0x08A03200, palettes into slot 0x38) |
| (3 functions) | (0.166.0, `select/screen.c`, `select/battle_display.c`) the select portraits freed (0x08814320: list 13, textures 0x70 + n under 0x08A05074), the select screen's big portrait kept to its fighter (0x0889D074: animations 0x08A296C0, palettes 0x538 + 6 x character + colour, 0x63A / 0x63B), the VS fighter picture's set-up (0x0889F924: rows 0x08A2B2C8, banner animation 0x08A283EC) |
| (3 functions) | (0.166.0, `select/battle_display.c`) the select screen big portrait's steps (0x0889AAC0 / 0x0889AA6C / 0x0889AA10, each then 0x0889D074) |
| (4 functions) | (0.166.0, `select/screen.c`, `fighter/fighter_frame.c`, `select/battle_display.c`, 0.232.0) leaving the select screen (0x0882B824: for good, 0x08805564 (2); 0x088280A0: on to the fight at 0x092E510F bit 7), the fighters' drawing order (0x0886D944: 0x0886D860 swaps, frame rows' +7, written to 0x092E22E8), the VS name plate's steps (0x088986F4: slide in, follow BATTLE +18, slide out) |
| (4 functions) | (0.166.0, `fighter/fighter_frame.c`, `task/fight_pictures.c`, `select/screen.c`, `hud/menu_screen.c`, 0.232.0) the fighters' drawing order by the line-up (0x0886D874: BATTLE +56), the fight's common pictures (0x08813F44: lists 9 / 7 / 17 / 24, archives 0x15 / 1 / 2 / 0x1A, textures 0x20 - 0x2B), the select portrait buffers (0x08814384: 0x400 / 0x5400 / 0x800, archive 0xC0 + character), a menu's set-up (0x088AA4AC: GAME +22 from +94 and 0x0951CE52, list-0x33 / 0x36 objects, palettes 0x08A31898 / 0x08A32BD8 / 0x08A32A18) |
| (3 functions) | (0.166.0, `select/screen.c`) the select screen after a pick (0x0882B260: 0x08821F58, 0x0888D5B0 / 0x0881CE4C, next portrait buffers, archive 4, 0x08892018), the select common lists loaded (0x08813E70: lists 5 / 6 / 16 / 28, archives 0 / 3 / 0x1C), back to the select start (0x0882781C: step 4 or 3) |
| (3 functions) | (0.166.0, `task/fight_round.c`, `select/battle_display.c`) the arcade route's ten opponents (0x0882ECD0: stage kinds 0x08A0ED68 into 0x095179B0, opponents into 0x09517988: rival 0x08A0E7D8, bosses 0x08A0E784 / 0x08A0E7AE, CPU picks), the VS screen's objects (0x0889DBE4: list-0x12 / list-1 objects, stage palettes 0x68D + 4 x BATTLE +102), the fighters' select-slot pictures (0x08815D60: 0x088158A4, 0x08813538, +416's +192 / +196) |
| (3 functions) | (0.166.0, `select/battle_display.c`, `hud/menu_screen.c`) the VS start with its sparkle (0x08827E38: 0x0889DBE4, a list-1 object, pictures at 0x08A0583C's word), a mode screen's set-up by the mode (0x088AC974: +77 from 0x0951CE52, jump table 0x089FF6A0 for +78, palettes 0x08A35100 / 0x08A35180), a menu icon jittering in its box (0x088AEAA4: boxes 0x08A2E5C8, animations 0x08A2E59C) |
| (2 functions) | (0.166.0, `fighter/palettes.c`, `select/battle_display.c`) a fighter's palette by its kind (0x088702C8: +593 0 - 5, +416's +128, GAME +59 bit 0, slots +13 / +13 + 1), three fighters' select-slot pictures (0x08815F9C: used slots by 0x08A05874) |
| (2 functions) | (0.166.0, `select/battle_display.c`) the VS fighter name banner (0x08898F5C: y 0x35 / 0x3D, palette 0x145 + colour or 0x147, animations 0x08A27730), a select fighter picture's set-up by the match (0x08898988: rows 0x08A2A126, picture 0x1B + 8 x +10, palette 0x0889697C) |
| (1 function) | (0.166.0, `hud/menu_screen.c`) another mode screen's set-up by the mode (0x088AC654: jump tables 0x089FF5F0 / 0x089FF628, palettes from 0x08A35058, 0x08A316D8 / 0x08A30718) |
| (2 functions) | (0.166.0, `select/battle_display.c`, `hud/health_bars.c`) three fighters' select slots shown (0x088131E0: 0x08815F9C, 0x08812FCC), the fight HUD's super gauge (0x08891354: cells from 0x092E51C0, MAX 0x157 / 0x158, marks 0x322 / 0x323, level 0x324, digits 0x30E - 0x321, palette from PALS +64 into slot 0xF / 0x11) |
| (8 functions) | (0.166.0, `object/batch_tiny15.c`, now in `network/state.c`, `task/mode_menu.c`, `fighter/specials.c` and `object/effect_steps.c`) the pads and a counter block reset (0x088E2304), effect step dispatchers by character (0x089338D0, 0x08988934, 0x089B8454) or flag (0x0896F940), a list-0x2F effect made (0x089BE80C), an object's start (0x0893D7C0), the portraits freed before 0x088325DC (0x089DE244) |
| (8 functions) | (0.166.0, `object/batch_tiny16.c`, now in `task/mode_menu.c`, `hud/menu_screen.c` and `object/effect_steps.c`) the main menu's frame (0x08893E40), back to the menus (0x088A9440), a menu overlay (0x088B118C), effect step dispatchers (0x089BEF64, 0x089C6084, 0x089CBCD8, 0x089CC254), an owned object's step choice (0x088BD844) |
| (8 functions) | (0.166.0, `object/batch_tiny17.c`, now in `hud/menu_screen.c`, `fighter/move_ticks.c`, `fighter/partners.c`, `fighter/specials.c` and `network/state.c`) a menu overlay's moves (0x088B110C / 0x088B0EA0 / 0x088B0FF0), an owned object's step choice (0x088BD930), a fighter's lookups (0x088D35D0 under a line, 0x088D4144 flagged other, 0x088DF7BC last live entry), an object's start (0x08909CBC) |
| (8 functions) | (0.166.0, `object/batch_tiny18.c`, now in `fighter/specials.c`, `network/state.c` and `object/effect_steps.c`) a list lookup with fallbacks (0x088DC018), fighter objects' starts (0x08909EB0, 0x089100E8, 0x089435D8), an object's pictures (0x0891CCEC: 0x08A6455C / 0x08A6457C), effect steps (0x08923A44, 0x0893A514, 0x0893AA44) |
| (8 functions) | (0.166.0, `object/batch_tiny19.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts (0x08943644, 0x089436B0, 0x08984128), effect steps (0x0896FBE8, 0x0896FF9C landing, 0x0897041C blink, 0x08980B5C rise), steps from a row (0x089A45C8: 0x08A9D684) |
| (8 functions) | (0.166.0, `object/batch_tiny20.c`, now in `object/effect_steps.c`, `fighter/specials.c` and `fighter/move_ticks.c`) effects taking their owner's place and looks (0x0891D610: rows 0x08A6463E; 0x089247DC; 0x0893B604), an effect's step or removal (0x089C3BEC), a list-0x37 effect made (0x089CC7A4), objects' starts (0x088F2FF0, 0x08901B0C), an x aim (0x0893E040: 0x08A7447C) |
| (8 functions) | (0.166.0, `object/batch_tiny21.c`, now in `fighter/rushes_and_charges.c`, `fighter/commands.c`, `hud/menu_screen.c`, `network/state.c` and `object/effect_steps.c`) effects made, followed and ended (0x089CC718, 0x089CB1E8, 0x089CC4D4), a slowing slide (0x0898B0F0), a timer step (0x08868878), a menu overlay's step (0x088B0C20: 0x08A2FBB8), a child object's step (0x088BDAB8: 0x08A3AFD8), the smallest value over a list (0x088E114C) |
| (8 functions) | (0.166.0, `object/batch_tiny22.c`, now in `fighter/specials.c`, `fighter/move_ticks.c` and `object/effect_steps.c`) effect makers and followers (0x089C5DD8, 0x089CAC7C, 0x08904DFC, 0x0891CD58: rows 0x08A645A8), a slide (0x0898B0C8), fighter objects' starts (0x088F7DC4, 0x08909924, 0x08909B68) |
| (8 functions) | (0.166.0, `object/batch_tiny23.c`, now in `fighter/specials.c` and `object/effect_steps.c`) an effect maker's timer (0x089CA064), fighter objects' starts (0x08920EB4, 0x0896341C, 0x08973910, 0x08973984, 0x08973AF8), an effect's bounce off (0x08941B7C) and set-up (0x089717D4: animations 0x08A8CBAC) |
| (8 functions) | (0.166.0, `object/batch_tiny24.c`, now in `fighter/specials.c`, `fighter/round_setup.c` and `object/effect_steps.c`) fighter objects' starts (0x089840B4, 0x0899F084, 0x088F74B8), effects set up from owners (0x089B387C, 0x089C4398), the three team blocks on (0x089DE9F0: 0x0951F950), an effect's play-then-step (0x088F5A68), a launch (0x0891E1D0) |
| (8 functions) | (0.166.0, `object/batch_tiny25.c`, now in `fighter/palettes.c`, `fighter/hit.c` and `object/effect_steps.c`) effects landing, stepping and set up from owners (0x0893A580, 0x0893AC34, 0x08965F9C, 0x089718C4, 0x08980D9C, 0x089B3A04), a fighter's 39-word picture table (0x0898920C: 0x08A954F4), guard / hit level marks (0x088D4094) |
| (8 functions) | (0.166.0, `object/batch_tiny26.c`, now in `network/state.c` and `object/effect_steps.c`) list entry lookups (0x088E1280, 0x088E32F0), effects taking their owner's place (0x088F38E4, 0x08930930), effects playing once (0x0892897C, 0x08965EA4), a countdown step (0x08968850: 0x08A8B8C8), six effects at random (0x0896F498: sides 0x08A8E014) |
| (7 functions) | (0.166.0, `object/batch_tiny27.c`, now in `object/effect_steps.c`, `task/mode_menu.c` and `fighter/specials.c`) effect steps (0x0896F8C4: 0x08A8E054; 0x089B3554), a thrown effect (0x08980E14), marker effects following a fighter's box flags (0x089BE714 / 0x089BE790), leaving a screen for good (0x089DF164), an object's start (0x088EEEE4) |
| (7 functions) | (0.166.0, `object/batch_tiny28.c`, now in `task/fight_screens.c` and `fighter/specials.c`) a screen's timed exit (0x089DF0F8), fighter objects' starts (0x08901B7C, 0x08901CC4, 0x08906350, 0x08910154, 0x08914CB8, 0x08918D20) |
| (7 functions) | (0.166.0, `object/batch_tiny29.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts (0x08918DA0, 0x08920B34, 0x0892AD04, 0x08935064), trail effects every few frames (0x0891DD70 / 0x0891DDF0 / 0x0891DE70: list 0x28 types 0 - 2) |
| (7 functions) | (0.166.0, `object/batch_tiny30.c`, now in `fighter/specials.c` and `object/effect_steps.c`) effects made from or copying their owner (0x08936DD8, 0x089426E4, 0x089A25A0: list 0x43), fighter objects' starts (0x08962EA8, 0x089735A0, 0x0898EAC4, 0x0899F0F8) |
| (7 functions) | (0.166.0, `object/batch_tiny31.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts (0x089A32D8, 0x089A3358, 0x089B0BD4, 0x089B0C54, 0x0890645C), a blinking wait for a level (0x089DB868), an effect's timer by kind (0x0887F2C4: 0x08A24598) |
| (6 functions) | (0.166.0, `object/batch_tiny32.c`, now in `object/effect_steps.c`, `fighter/specials.c` and `fighter/move_ticks.c`) fighter objects' starts (0x0890FF18, 0x089101D4, 0x08918E20, 0x08918EA4), a fading effect's timer (0x0890D8C8), a hold timer (0x089112B8: 0x08A5AE10) |
| (19 functions) | (`object/batch_starts1.c`, now in `fighter/specials.c` and `object/effect_steps.c`) 17 fighter objects' starts of one shape (0x0886BF84, the start values, then 0x0886DB94 / 0x0886DBE8; found by a pattern script), a wait on a row's +2 (0x089DB7FC), an effect playing once (0x0891CC30) |
| (7 functions) | (`object/batch_tiny33.c`, now in `object/effect_steps.c`) effects following and copying their owners (0x08981120, 0x0899CFD0: 0x08A98E78, 0x089B78FC: 0x08AA7250), a box-flag marker (0x089B2C10), a list-5 effect (0x0887E664), effects placed by tables (0x0887FBE8: 0x08A24698, 0x088804E0: 0x08A24840 / 0x08A248E8) |
| (10 functions) | (`object/batch_starts2.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts (0x0898A1F8, 0x0898A344, 0x0898A3CC, 0x0898A454: START_S1 macros, written by a pattern script), effect steps (0x08904D14, 0x0891DB50: 0x08A64842 / 0x08A6129C, 0x08970374, 0x08980AA4: 0x08A92898, 0x089B34CC), a fighter's two chained effects moved (0x089A8524: 0x08A9E914) |
| (8 functions) | (`object/batch_tiny34.c`, now in `fighter/specials.c` and `object/effect_steps.c`) effects placed by their timer or owner (0x0887E560, 0x0887F75C, 0x0887F894, 0x08880340), fighter objects' starts (0x08918CCC, 0x08983F74, 0x089063D0), an effect on its owner's place (0x089CCF94) |
| (8 functions) | (`object/batch_tiny35.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts (0x088FD448, 0x0893D9C4, 0x0895CB48 with a full gauge, 0x0898A4DC), an effect copying its owner (0x0891EE94), effects' steps and landing (0x08981250, 0x089812DC: 0x08A928FC, 0x08987938) |
| (8 functions) | (`object/batch_tiny36.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts (0x089A33D8, 0x08920918, 0x089209A8, 0x0893048C), effects tied to owners (0x089CCC28, 0x08903620), effects playing once (0x08900B2C, 0x08933288) |
| (8 functions) | (`object/batch_tiny37.c`, now in `select/vs_slots.c`, `fighter/specials.c`, `fighter/move_starts.c` and `object/effect_steps.c`) effects set up from owners (0x089CCF3C, 0x089CCAC0), fighter objects' starts by count and character (0x0893D964, 0x08920AB0, 0x08949310), the VS fighters' slots and colours (0x08813268), a fighter's move choice (0x0887AB34), a trail effect (0x08937790) |
| (8 functions) | (`object/batch_tiny38.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts (0x089493A0, 0x0895C82C, 0x0895C940, 0x0898A040, 0x0899B394), effects made at a fighter (0x0896F568: list 0x27, 0x089789AC: list 0x16, 0x089814CC: list 0x1C) |
| (8 functions) | (`object/batch_tiny39.c`, now in `object/effect_steps.c`, `fighter/specials.c`, `fighter/palettes.c` and `fighter/hit_check.c`) an effect on its fighter's box flag (0x089A8B74: 0x08A9D968), fighter objects' starts (0x089B0CD4, 0x089B0D64), an effect's tables (0x089B2B38), three fighters' picture tables (0x089B7660, 0x089BDE60, 0x089CA194), a range check (0x088D3BEC) |
| (8 functions) | (`object/batch_tiny40.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts and super moves with a full gauge (0x088EF33C, 0x088F3194, 0x089494D4, 0x089674D8, 0x0896C4F8), a range check (0x088D4110), an effect launched from a row (0x0891DFE0: 0x08A648E4) and its flight (0x08941BF0) |
| (8 functions) | (`object/batch_tiny41.c`, now in `fighter/specials.c`, `gfx/textures.c`, `hud/menu_screen.c` and `object/effect_steps.c`) fighter objects' starts and a super move (0x0896C58C, 0x0899EEC4, 0x089A60A4, 0x08914DEC, 0x08926100), an effect step by character (0x089B43C4: 0x08AA6FF4 - 0x08AA7014), the select screen's textures freed (0x088152B0), a menu cursor's move (0x088ABBA4) |
| (8 functions) | (`object/batch_tiny42.c`, now in `fighter/specials.c`, `fighter/palettes.c` and `object/effect_steps.c`) fighter objects' starts and super moves (0x08934FCC, 0x08935598, 0x08983E64, 0x089B0FF4), a fighter's picture table and list-0x24 helper (0x0899DB50: 0x08A9BD84), an effect set up from its owner (0x089A2220), box-flag markers following their fighter (0x089BE570 / 0x089BE608) |
| (8 functions) | (`object/batch_tiny43.c`, now in `fighter/specials.c`, `fighter/palettes.c` and `object/effect_steps.c`) fighter objects' starts (0x08934F70, 0x088FD578), effects set up from owners and tables (0x08917B44, 0x08940F0C, 0x08947DB0, 0x08980CDC: 0x08A928B4), a blinking step (0x0891C6F4: 0x08A64530), a fighter's picture table and helper (0x08961AA8: 0x08A8A6F8) |
| (8 functions) | (`object/batch_tiny44.c`, now in `fighter/specials.c`, `fighter/move_starts.c` and `object/effect_steps.c`) effects landing and bouncing (0x089811B4, 0x08970B68), effects made at a fighter (0x089A8A18: list 0x83, 0x089A26D8: list 0x43), an effect's timed restart (0x08876520), a super move (0x0890FDF0), an effect from its owner (0x089242F4: 0x08A66F0C), a fighter's move flags (0x0887B0DC) |
| (6 functions) | (`object/batch_tiny45.c`, now in `object/effect_steps.c`, `fighter/palettes.c` and `fighter/specials.c`) effects' timed restarts (0x0899D520, 0x088FC120), a fighter's picture table and list-0x83 effect (0x089A57B4: 0x08A9E62C), an effect timer's steps (0x0887F7F0), fighter objects' starts by count (0x088F3060, 0x088FD4D4) |
| (8 functions) | (`object/batch_tiny46.c`, now in `fighter/specials.c` and `object/effect_steps.c`) effects rising, bouncing and restarting (0x0890D3F4, 0x08933184, 0x089882C0), fighter objects' starts (0x0892AC60, 0x0892FE1C, 0x08949430), an effect at its fighter by side (0x08987894: 0x08A92D7C / 80), an effect held by its owner's move (0x0899D47C) |
| (7 functions) | (`object/batch_tiny47.c`, now in `fighter/specials.c` and `object/effect_steps.c`) fighter objects' starts (0x089A3234, 0x0893DA50, 0x0893DAF8, 0x0897C2EC), an effect's tables from its owner (0x08904EDC), effects' countdowns and timed restarts (0x089330DC, 0x08965DA8) |
| (7 functions) | (`object/batch_tiny48.c`, now in `fighter/specials.c`, `fighter/commands.c`, `network/state.c` and `object/effect_steps.c`) a fighter object's start (0x0899B424), effects set up on their owner (0x089A8C38, 0x089BE4C8), an effect landing and sliding (0x089C42BC), a fighter's inputs in (0x08863D70), a list entry's call (0x088E0DB8), an effect following its owner's move (0x0891D2A0) |
| (8 functions) | (`object/batch_tiny49.c`, now in `network/state.c`, `fighter/specials.c`, `fighter/palettes.c` and `object/effect_steps.c`) a sum over list entries (0x088E0E64), fighter objects' starts (0x0894984C, 0x08901D44), effects playing once (0x0899D590), a marker's start (0x089BE41C), a light's flicker (0x08858158), a fighter's shade palettes (0x0886F684), a spark at random (0x0890D498) |
| (7 functions) | (`object/batch_tiny50.c`, now in `fighter/specials.c`, `fighter/commands.c`, `fighter/palettes.c` and `object/effect_steps.c`) effects set up from owners (0x0890D57C: 0x08A584D0, 0x089CB28C: 0x08AB5FD4), a fighter's picture table and list-8 helper (0x08914344), an effect's frame palette (0x08924210: 0x08A6569C), fighter objects' starts (0x089B0DF4, 0x088F7710), a direction-input step (0x088690EC) |
| (7 functions) | (`object/batch_tiny51.c`, now in `fighter/commands.c`, `fighter/specials.c`, `fighter/palettes.c`, `gfx/textures.c` and `object/effect_steps.c`) a direction-input step's start (0x08869094), effects set up from owners (0x089240F4, 0x0898899C), a fighter's picture table and list-0xB helper (0x0892484C: 0x08A6A20C), a drifting object (0x089A04D8), the select screen's list-39 textures freed (0x08815644), a fighter object's start (0x088EEF64) |
| (7 functions) | (`object/batch_tiny52.c`, now in `object/effect_steps.c`, `fighter/specials.c` and `fighter/palettes.c`) an effect beside its owner (0x088F1C48), two list-8 effects either side (0x088F1DBC), a random launch (0x089133E8: rows 0x08A5AFC8), fighter objects' starts (0x08926198, 0x08962F28), a fighter's picture table and list-0x10 helper (0x08942764: 0x08A763EC), an effect's two-stage end (0x089A2338) |
| (7 functions) | (`object/batch_tiny53.c`, now in `fighter/specials.c`, `hud/menu_screen.c` and `object/effect_steps.c`) an effect's two-stage end (0x089A2434), a list-0x43 effect scattered round its owner (0x089A2620: offsets 0x08A9C19C), an object following its owner's level (0x089B7B14), a blinking countdown (0x0885835C), a list-7 helper (0x0887FC70), a mode's frame (0x088B2F2C: 0x08B0284C), a fighter object's start (0x088EF01C) |
| (7 functions) | (`object/batch_tiny54.c`, now in `fighter/specials.c`, `hud/menu_screen.c` and `object/effect_steps.c`) fighter objects' starts (0x08901DF4, 0x08926250, 0x08962FE0), a menu's step with its sound and dispatch (0x088AB6BC: table 0x08A2C730), effects counting down (0x0891C918, 0x0891E71C), an effect following its owner's level (0x0893B508: animations 0x08A6F05C) |
| (7 functions) | (`object/batch_tiny55.c`, now in `object/effect_steps.c`, `fighter/move_ticks.c`, `fighter/step_choosers.c` and `fighter/specials.c`) a falling effect's landing (0x0896FCD4), two fighters' step dispatches by their +192 / +193 flags (0x08972834: tables 0x08A8FF4C..; 0x089B86E8: 0x08AAA018..), a fighter object's start (0x0897C11C), an effect following its owner's step (0x0892414C), a helper copied from its fighter (0x08963B64), a fighter's attack-strength pick (0x08974620) |
| (6 functions) | (`object/batch_tiny56.c`, now in `fighter/specials.c`, `fighter/palettes.c`, `network/state.c` and `object/effect_steps.c`) whether a fighter may start a move (0x0886C508), a 24-byte record kept once per slot (0x088E51DC: 0x09523980), a fighter's picture table and list-0x19 helper (0x0896A964: 0x08A8DB74), an effect set up from its owner (0x089BEA34), a fighter's two-check start (0x0886C2B4), a fighter's list-0x2C helper (0x089C4CFC) |
| (7 functions) | (`object/batch_tiny57.c`, now in `fighter/palettes.c`, `gfx/palettes.c` and `object/effect_steps.c`) an object following its owner's level (0x089CCD1C), a sliding effect (0x08940AC8), a CPU fighter's list-0x21 helper (0x0897D3E8), an effect set up above its owner (0x089BE8F4), a palette list's colours copied (0x089E0254: lists 0x09358BE0 +288 into 0x092DF980), an effect tied to its fighter's step (0x088803DC), a fighter's picture table and list-3 helper (0x088FC974: 0x08A4B88C) |
| (6 functions) | (`object/batch_tiny58.c`, now in `fighter/palettes.c` and `object/effect_steps.c`) effects following their owners or their owners' step and level (0x08917BE0, 0x08924624, 0x08940FDC, 0x089660FC: animations 0x08A861B0), fighters' picture tables with their helpers (0x0899A86C: 0x08A9ACCC; 0x08971FE4: 0x08A8FE6C) |
| (6 functions) | (`object/batch_tiny59.c`, now in `object/effect_steps.c` and `hud/menu_screen.c`) effects following their owners' level or step (0x089A20D8: animations 0x08A9B060; 0x089C59D8), a level object handing its owner's +48 pointer over (0x089CCDE8), two screen objects set up (0x088455D0; 0x08818D28: tables 0x08A07860..0x08A078B4), a list-0x29 effect jittered round its owner (0x0891ED28: offsets 0x08A64914) |
| (6 functions) | (`object/batch_tiny60.c`, now in `object/effect_steps.c`) a rising effect waiting on its owner (0x08988A50), an effect ahead of its owner during its move (0x089B38F0), a fighter's list-0x32 helper (0x089C3B0C), a thrown effect's start (0x0893A3FC), bouncing effects and their start (0x08970C08, 0x08971638: animations 0x08A8C90C) |
| (6 functions) | (`object/batch_tiny61.c`, now in `object/effect_steps.c`) after-images spread behind an object (0x088FABB8: offsets 0x08A49880), a thrown object's launch from its character's table (0x089BD068: +708), an effect with its kind's handlers (0x0891DEF0: 0x08A64884 / 0x08A648B4), CPU fighters' list-0x2D / list-9 helpers (0x089CB748, 0x0891CDFC), a projectile's start (0x088F5940: speeds 0x08A45608) |
| (5 functions) | (`object/batch_tiny62.c`, now in `fighter/palettes.c`, `object/effect_steps.c`, `fighter/step_choosers.c` and `hud/menu_screen.c`) a fighter's picture table and list-0xA helper (0x0891F6E8: 0x08A66B90), a projectile's start (0x089409A0: speeds 0x08A7460C), a fighter's step dispatch by its +192 / +193 flags (0x089BF93C: tables 0x08AB14DC..), two screens' seven palettes loaded (0x088B33A4, 0x088B37C8) |
| (5 functions) | (`object/batch_tiny63.c`, now in `object/effect_steps.c` and `fighter/palettes.c`) a projectile's start (0x0891C5CC: speeds 0x08A64520), an effect following its owner's level (0x08971E7C), a fighter copy's start (0x0891D080), a fighter's picture table and list-0xE helper (0x089337D4: 0x08A7057C), an effect on its owner during its move (0x089B3AF8) |
| (5 functions) | (`object/batch_tiny64.c`, now in `gfx/textures.c`, `fighter/palettes.c` and `object/effect_steps.c`) fighters' picture tables with their list-9 / list-4 helpers (0x08917FE0: 0x08A64238; 0x08900DF4: 0x08A51384), an effect on its fighter by its level (0x08981C50: animations 0x08A90CF0), the select screen's list-35 textures and kept buffers freed (0x08815374), an effect copied from its owner's motion (0x089C41B8) |
| (4 functions) | (`object/batch_tiny65.c`, now in `fighter/specials.c`, `fighter/commands.c` and `object/effect_steps.c`) a fighter object's start keeping its last inputs (0x0899F178: +0x388 into +0x378 / +0x380), a fighter's buttons as a byte (0x088678B0: pads at 0x08E75BA0), a list-0x3B effect kept inside the screen (0x08937820), a projectile's start (0x08923900: speeds 0x08A66E98) |
| (5 functions) | (`object/batch_tiny66.c`, now in `hud/bar_numbers.c`, `fighter/hit_check.c` and `object/effect_steps.c`) an effect riding its owner's move (0x089BEAFC), a fighter's three gauge pieces set up (0x0887CC68: 0x08B02690..98), a random-launch object's start (0x0891324C), a sparkle effect thrown off a fighter (0x08987FA4: offsets 0x08A947D4), two boxes' overlap (0x08873AD8) |
| (4 functions) | (`object/batch_tiny67.c`, now in `object/effect_steps.c`, `fighter/move_starts.c`, `fighter/palettes.c` and `hud/menu_screen.c`) a falling effect landing with a list-0x12 helper (0x08988364), whether a fighter may start a move (0x0886C5D0), a fighter's two palettes for a mode (0x0886EFEC: PALS bank by side), a menu screen's frame (0x088B0084) |
| (4 functions) | (`object/batch_tiny68.c`, now in `fighter/palettes.c`, `fighter/step_choosers.c`, `hud/bar_numbers.c` and `object/effect_steps.c`) a projectile's start (0x08904B78: speeds 0x08A516C4), a fighter's picture table with its character-0x1F partner by mode (0x08993844: 0x08A96A24, +600), a number shown as three cells (0x0885823C: x table 0x08A17268), a fighter's step dispatch by its flags (0x0897AFA4: tables 0x08A924D0..) |
| (4 functions) | (`object/batch_tiny69.c`, now in `fighter/palettes.c`, `hud/bar_numbers.c`, `network/state.c` and `object/effect_steps.c`) a fighter's palettes from its picture table for a mode (0x0886EEC8), a fighter's three gauge marks set up (0x0887D020: 0x08A22E14..24), a list-4 spark made at an offset (0x088D3724), the match settings taken from the network block (0x088D6564: 0x09523C00) |
| (4 functions) | (`object/batch_tiny70.c`, now in `network/state.c` and `object/effect_steps.c`) a fighter's +1172 looked up by pad (0x088E9EB0), effects following their owners' levels (0x08905070: animations 0x08A4C1EC / 0x08A4C4EC / 0x08A4C3F8; 0x08978E70: 0x08A8E920), a fighter copy's countdown (0x0891D17C) |
| (4 functions) | (`object/batch_tiny71.c`, now in `hud/menu_screen.c`, `gfx/palettes.c` and `object/effect_steps.c`) a menu item's press with its sounds (0x088AC0E8), a projectile's start (0x0890093C: speeds 0x08A4BC60), a palette animation step (0x089CD120: lines from 0x092DF980), a select portrait's colours (0x088BC520: entries 0x09525DE8, colours 0x09335A00) |
| (3 functions) | (`object/batch_tiny72.c`, now in `object/effect_steps.c`, `stage/objects.c` and `hud/menu_screen.c`) a projectile's start (0x08932F78: speeds 0x08A6DCFC), a stage object's palette rows (0x0887EDD8: 0x08A24528 / 0x08A2450E / 0x08A24540), a screen's all-items-pressed check (0x088B349C) |
| (3 functions) | (`object/batch_tiny73.c`, now in `fighter/palettes.c`, `network/state.c` and `object/effect_steps.c`) a fighter's picture table with a list-0x46 helper on a button pair (0x0893BA20: 0x08A74290), an effect shown while its owner has a level (0x089C440C), the three pads' inputs fed on a link beat (0x088E29A0: records 0x08E75C28 into 0x08E75BA0) |
| (3 functions) | (`object/batch_tiny74.c`, now in `object/effect_steps.c`) a fighter's four list-0x15 helpers (0x0890E6C0), a random spot round an object by its kind (0x0891DBD8: steps 0x08A64854 / 0x08A64874), a level effect scattered round its owner (0x089CB33C) |
| (3 functions) | (`object/batch_tiny75.c`, now in `gfx/textures.c`, `fighter/palettes.c` and `object/effect_steps.c`) the select screen's list-39 buffers made and palette lines 4 - 0xC faded in (0x08815478), a fighter's picture table with its list-0x1C / 0x1B helpers (0x0897A0E8: 0x08A9234C), an effect thrown up off its owner (0x089A8CE0) |
| (3 functions) | (`object/batch_tiny76.c`, now in `hud/menu_screen.c`, `gfx/textures.c` and `fighter/palettes.c`) a menu's state reset with its palettes (0x088AB29C: cursors 0x08B027B0..0x08B02810), a select screen page's buffers and palette (0x0881515C: list 34), a fighter's picture table with two list-0x15 helpers on a button pair (0x089AFDB0: 0x08AA3ADC) |
| (3 functions) | (`object/batch_tiny77.c`, now in `object/effect_steps.c`, `hud/menu_screen.c` and `fighter/hit_check.c`) a blinking marker over its owner (0x0891E380), a screen's eleven palettes (0x088B3C34), an attacker's hit box against a fighter's body box (0x089701B0: boxes 0x08A8BA70) |
| (2 functions) | (`object/batch_tiny78.c`, now in `object/effect_steps.c`) a fighter's flash effect with its picture parts reset (0x08987BCC: offsets 0x08A9478C), two list-0x29 effects either side of an object (0x0891EA80) |
| (2 functions) | (`object/batch_tiny79.c`, now in `object/effect_steps.c`) a projectile's start from its strength's tables (0x0899D2E0: 0x08A9AF48..0x08A9AF78), a fighter copy stepping through pictures while its owner's move lasts (0x08966710) |
| (2 functions) | (`object/batch_tiny80.c`, now in `object/effect_steps.c`) two falling-object starts sharing one picture set (0x0896FA6C with a list-0x27 shadow; 0x0896F73C: offsets 0x08A8E03C) |
| (2 functions) | (`object/batch_tiny81.c`, now in `fighter/palettes.c` and `task/fight_screens.c`) a mode screen's start with its sounds and five list-0x9A objects (0x08832C5C: records 0x09519588 into 0x0951CAD0), a fighter's palette for its colour mode (0x0886F238: +593) |
| (2 functions) | (`object/batch_tiny82.c`, now in `fighter/hit_check.c` and `hud/menu_screen.c`) a menu screen's countdown with its five list-0x7D objects (0x088B38F8), two fighters' push boxes kept apart (0x08876304: +256 frame's +3 entry of +220) |
| (2 functions) | (`object/batch_tiny83.c`, now in `hud/menu_screen.c` and `object/effect_steps.c`) a menu's state reset with six list-0x34 objects (0x088AAADC), a level effect blinking on its owner (0x0891D448: animations 0x08A60C70) |
| (2 functions) | (`object/batch_tiny84.c`, now in `object/effect_steps.c`) a projectile's start through a shared speed block (0x08982D04: rows 0x08A92BA0, block 0x08B0400C), a fighter's picture parts all reset (0x089C393C) |
| (2 functions) | (`object/batch_tiny85.c`, now in `hud/menu_screen.c`) two menus' state resets with their objects and palettes (0x088A9FD4: eight list-0x32 objects; 0x088AAED8: list-0x34 / 0x36 objects) |
| (2 functions) | (`object/batch_tiny86.c`, now in `object/effect_steps.c` and `hud/bar_numbers.c`) an effect sliding in from the screen edge and pushing its owner (0x08979F0C), a fighter's two list-0x17 gauge helpers (0x0891F508: stocks 0x095176F0 / F1) |
| (2 functions) | (`object/batch_tiny87.c`, now in `fighter/move_ticks.c` and `hud/bar_numbers.c`) a fighter's list-9 helpers, a second one for the CPU (0x0891F0C4), a fighter's three gauge pieces by its colour mode (0x0887D348) |
| (2 functions) | (`object/batch_tiny88.c`, now in `hud/bar_numbers.c` and `hud/menu_screen.c`) a fighter's three gauge pieces by its colour mode (0x0887D144), a menu cursor's start (0x088ADFB4: rows 0x08A2E138, x 0x08A2E118 / 0x08A2E128) |
| (2 functions) | (`object/batch_tiny89.c`, now in `hud/menu_screen.c` and `task/fight_screens.c`) a menu page's reset with its list-0x7E objects (0x088AB4B8: cursors 0x08B027C8..0x08B02828), the VS screen's start with the chosen character's music (0x08814B88: records 0x08A05AA8, music 0x08A03140 +384) |
| (2 functions) | (`object/batch_tiny90.c`, now in `hud/menu_screen.c`) a menu's reset with eight list-0x37 objects and six palettes (0x088ACBB4), a select portrait's start with its character's palette (0x088AE73C: 0x08A35058, jump table 0x089FF6D8) |
| (1 function) | (`object/batch_text91.c`) a 2D text line drawer: each character an 8 x 16 quad from the font sheet through the screen scale / offset floats (0x08812284: pen 0x08AD9320, colours 0x08AE03B8) |
| (1 function) | (`object/batch_tiny92.c`, now in `hud/menu_screen.c`) a select screen background's start: place and palette by page, its list-0x23 pieces (0x088AE2E8: 0x08A2E150 / 0x08A2E170, palettes 0x08A2DB30 / 0x08A2DB50) |
| (8 functions) | (`object/batch_tiny93.c`, now in `gfx/textures.c`, `fighter/commands.c` and `object/effect_steps.c`) the select textures freed around 0x088D7EA0 (0x08815348), sparks at a place (0x088D3968, 0x088D39D0), a fighter's buttons step (0x08867BF0), effects set up from owners before their level step (0x089B3AB8, 0x08905024, 0x089A2070), a gauge flash (0x0887CD7C) |
| (8 functions) | (`object/batch_tiny94.c`, now in `hud/strips.c`, `gfx/textures.c`, `fighter/specials.c` and `object/effect_steps.c`) the four text lines drawn each frame (0x0880F278: lines 0x092DF930), the select portrait's colours copied (0x088155C0), level objects tied to their owner's +139 (0x089B7A2C, 0x089CCB20, 0x089CCBA4), fighters' move / super starts (0x088F7684, 0x089A6138, 0x08973880) |
| (8 functions) | (`object/batch_tiny95.c`, now in `fighter/specials.c`, `fighter/palettes.c`, `hud/menu_screen.c` and `object/effect_steps.c`) a fighter's picture table with its parts reset and a list-0x32 helper (0x089C33E4: 0x08AB16DC), fighters' move / super starts (0x0897C088, 0x088F3228, 0x088F7C30, 0x0893D720, 0x0896327C), a level effect's start (0x089CC984), a menu screen's ten list-0x7D objects (0x088B36CC) |
| (8 functions) | (`object/batch_tiny96.c`, now in `fighter/specials.c` and `object/effect_steps.c`) level effects' starts (0x089CCA20, 0x089B7980), fighters' move starts on the ground or in the air (0x08994314, 0x088EF288, 0x089631C8, 0x0892AD84, 0x0893014C), an effect on its fighter by level (0x08981B98) |
| (6 functions) | (`object/batch_tiny97.c`, now in `fighter/specials.c`, `fighter/round_setup.c` and `object/effect_steps.c`) a palette animation's start from its timer's lists (0x089CD05C), fighters' move starts (0x08901BFC, 0x0895C6D8, 0x089944C0, 0x088F7CD0), a round-start object (0x0887E884) |
| (4 functions) | (`object/batch_tiny98.c`, now in `hud/round_banner.c`, `hud/menu_screen.c`, `stage/objects.c` and `object/effect_steps.c`) a falling banner's start (0x088552C0), a fighter's list-0x2D / 0x2E helper (0x089CB650), a stage object's palette cycle (0x0887EF10), a select background's begin (0x088ADD54) |
| (1 function) | (`hud/health_bars.c`) the HUD's super gauge colours each frame: level flash row (0xE - 0x16 by 0x092E51C8) into line 0xF / 0x11, the bar's tint lit / dimmed (0x08890440: bars 0x092E55B4 / 0x092E5BF4) |
| (7 functions) | (`object/batch_tiny100.c`, now in `fighter/round_setup.c`, `fighter/commands.c`, `stage/objects.c`, `network/state.c`, `hud/menu_screen.c` and `object/effect_steps.c`) wrappers and step pickers (0x0887E84C, 0x08867C84, 0x0887E9EC, 0x089B3A7C, 0x089CD01C), the network match's start records (0x088D67C4), a menu screen with list-0x7D objects (0x088B3144) |
| (2 functions) | (`object/batch_tiny101.c`, now in `fighter/hit_check.c`) an object's push boxes kept apart from the other side's fighters (0x08874934), an attacker's hit box tested against every fighter (0x08970008) |
| (2 functions) | (`object/batch_tiny102.c`, now in `object/effect_steps.c` and `fighter/commands.c`) a three-part effect cycling its parts (0x0891D99C), a fighter's command-input step matching its held buttons (0x08867EA8) |
| (1 function) | (`object/batch_tiny103.c`, now in `hud/menu_screen.c`) a menu item's frame: palette flash, slide, when it is drawn by the menu state, the option arrow's place, moving on (0x088AEECC) |
| (4 functions) | (`object/batch_tiny104.c`, now in `fighter/commands.c` and `object/effect_steps.c`) two command-input steps for a held direction (0x0886954C, 0x088695E0), two thrown objects knocked away by a hit (0x0896FD94: rows 0x08A8E0A0; 0x0896FE94: 0x08A8E0D0) |
| (1 function) | (`object/batch_tiny105.c`, now in `object/effect_steps.c`) a projectile's frame: build-up by strength (0x08A64544), flight, owner cancel, trail sparks, push boxes (0x0891C790) |
| (1 function) | (`object/batch_parts106.c`) a fighter's picture parts set up for characters 0x11 / 0x13 and the shared ones (0x0894E548) |
| (2 functions) | (`object/batch_tiny107.c`, now in `object/effect_steps.c` and `fighter/move_starts.c`) an effect on its fighter by level or during its move (0x0899D054: animations 0x08A98E78), a fighter's change into character 0x11 / 0x13 (0x0894CC44) |
| (1 function) | (`object/batch_rect108.c`) a flat-coloured rectangle drawer through the screen scale / offset floats (0x0880E788: quad 0x08AD9388, colours 0x08AD9398) |
| (2 functions) | (`object/batch_tiny109.c`, now in `fighter/palettes.c` and `hud/strips.c`) a fighter's picture table for characters 0x11 / 0x13 with a list-0x11 helper (0x089486C4: 0x08A78F98), a pulsing rectangle (0x088D6D74) |
| (1 function) | (`stage/stage_start110.c`) a stage's start: handlers table (0x08A0FDC8 +288..), colours, state cleared, its entry (0x08AB74B0) and two lists resolved into 0x08B04334 / 0x08B08334 (0x089DF21C) |
| (1 function) | (`stage/stage_load111.c`) the fight's stage load: old stage textures freed, stage number picked (0x09358BE0, hidden-boss / special-character cases, jump table 0x089FE030), buffers handed over, music and palette lines faded in (0x088162FC) |
| (1 function) | (`hud/health_bars.c`) the HUD's super gauge each frame: stock flags, three 48-unit segments (HUD 0x092E51C0 +0x534.. / +0xB74..) with the super's flash (counter 0x08B02712 + side) and dimming, the colour row (0x0889086C) |
| (3 functions) | (`network/link.c`) a link socket closed (0x088DF6D4), the link's peer state under its semaphore (0x088E0EF4: 0x095236C0, sema 0x08A3EB88), a link socket flushed (0x088DFB68) |
| (3 functions) | (`network/link.c`) a link's handshake packet wait (0x088E2D78: word 0x1CE14355), the peer list emptied (0x088DC328: 0x09523720), the link's peers reset (0x088E0B9C) |
| (1 function) | (`network/link.c`) the link's send: PTP or PDP by the socket's kind (0x088DF910) |
| (1 function) | (`network/link.c`) the link's input exchange each frame: peers' input words gathered, frame check, fed to the three pads (records 0x08E75C28, pads 0x08E75BA0) (0x088E233C) |
| (5 functions) | (`network/state.c`, 0.232.0) a link socket closed / flushed by id (0x088DF754, 0x088DFC10), the peer list shut down (0x088DC42C), a peer's state by id (0x088E0F98), the handshake sent (0x088E2E9C) |
| (2 functions) | (`network/link.c`) the link session torn down (0x088DCD40: 0x09523820), the link's outgoing queue sent (0x088E1518: 0x095236E0) |
| (2 functions) | (`network/link.c`) the link's worker thread stopped (0x088E1D88), the link's broadcast resent on a timer (0x088E1938: 0x095236E0) |
| (2 functions) | (`network/link.c`) the link's worker thread started (0x088E1BC8), a PTP server socket stepped through listen / accept / handshake (0x088DFEF4) |
| (4 functions) | (`network/link.c`) the link's worker stopped by clearing a busy flag (0x088E0C48 / 0x088E1444), every socket closed (0x088DF778), the worker started once (0x088E0AC0) |
| (1 function) | (`network/link.c`) the link's start-up handshake stepped (0x088E3798: three magic words, then every peer counted) |
| (2 functions) | (`object/batch_net123.c`) a peer's queued packets merged, sent and split back onto the resend queue (0x088E1EF8), and its split entry |
| (4 functions) | (`network/state.c`, 0.232.0) the link shut down from its worker (0x088E1EC4), the per-frame round of peer sends (0x088E087C), the link session left / joined (0x088E2F80 / 0x088E336C: 0x09523920) |
| (5 functions) | (`network/state.c`, 0.232.0) the link joined from a task (0x08824404 / 0x08893DF4), the game leaving it (0x088E35B8), a peer's goodbye counted (0x088E3014), the network shut down (0x088D78BC) |
| (1 function) | (`network/room.c`) the network's disconnect stepped each frame (0x088D7614) |
| (4 functions) | (`object/batch_sound127.c`) a sound cue queued: its chain of entries turned into sound-ring commands (0x0880A0BC: lists at 0x092DA0F0 +160), and its three loop entries |
| (2 functions) | (`object/batch_sound128.c`) a sound cue queued plainly (0x0887C4CC) and from an object, by side and screen position (0x0887C408) |
| (1 function) | (`object/batch_dmg129.c`) the current hit's damage taken off a fighter's vitality and added to the combo damage (0x088729C4) |
| (11 functions) | (`object/batch_sound130.c`) an object's fixed sound cues from its side and plain menu cues |
| (13 functions) | (`fighter/meter.c`, `sound/cues.c`) the super-gauge fill and its ready cue (0x08825908), menu steps that play a cue as they move on, a random announcer cue (0x0887C680) |
| (8 functions) | (`sound/cues.c`, `fighter/meter.c`) a fighter's taunt voice, menu cursor cues, hit voices by attack (0x0887DFB8: 0x08A2436C), the super gauge's change (0x0886CBFC) |
| (7 functions) | (`sound/cues.c`) a voice looked up by key (0x088D2E54: 0x08A3E798), effects spawned with their cue, a state's voice list (0x088D2C8C: 0x08A3E6D8), a three-way menu toggle, a stage step's voice |
| (6 functions) | (`sound/cues.c`) a menu's blinking cursor with its choice cue, an effect at a random offset with its cue, an animation frame's sound, the cues of being hit |
| (5 functions) | (`object/batch_anim135.c`) a fighter's animation step applied (0x08861900 and three copies) and the super gauges filled after a hit (0x0882581C) |
| (8 functions) | (`object/batch_anim136.c`) a fighter's animation picked from its three lists, a part's animation set, a one-off cue set, menu cursors that step on |
| (7 functions) | (`select/battle_display.c`, `fighter/hit_check.c`, `object/animation.c`) menu cursor steps and confirms, the gauges after a hit (0x08825520), a fighter's animation jump (0x08904248) |
| (6 functions) | (`object/batch_anim138.c`) animation frame timers (0x088D3DD8 / 0x08861BE8), a move picked with its cancel data (0x08861674), menu confirms |
| (6 functions) | (`object/batch_anim139.c`) the fighter animation tick (0x08861848, the most called), a move from a list, hit checks with their cues, a hit spark's start, a burst effect's end |
| (17 functions) | (`object/batch_moves140.c`, now in `fighter/move_ticks.c`) small move steps: the animation ticked or a move picked as a character's move moves on |
| (21 functions) | (`object/batch_moves141.c`, now in `fighter/move_ticks.c`) small move steps: moves picked as a step begins, the animation ticked with the step moved on by +77 / +75 |
| (14 functions) | (`object/batch_moves142.c`, now in `fighter/move_ticks.c`) small move steps: the animation ticked with the step moved on by +77 / +76 / +75 or a timer, moves picked with a height |
| (18 functions) | (`object/batch_moves143.c`, now in `fighter/move_ticks.c`) move steps: the animation ticked with the step moved on by frame flags, speeds or a helper; moves picked as steps begin |
| (18 functions) | (`object/batch_moves144.c`, now in `fighter/move_ticks.c`) move steps: the animation ticked around frame flags, falls and timers; landings and moves picked as steps begin |
| (20 functions) | (`object/batch_moves145.c`, now in `fighter/move_ticks.c`) move steps: back to standing when the animation ends, landings, moves started on frame flags or timers |
| (20 functions) | (`object/batch_moves146.c`, now in `fighter/move_ticks.c`) move steps: back to standing when the animation ends, landings, jumps with their speeds, moves started with a cue |
| (22 functions) | (`object/batch_moves147.c`, now in `fighter/move_ticks.c`) move steps: dispatchers, jumps and knock-backs with their speeds, landings with a cue, moves started when an animation ends |
| (22 functions) | (`object/batch_moves148.c`) move steps: landings and knock-downs, the fighter step by kind (0x0885D164: 0x08A1926C), moves picked by strength or a threshold, recoveries |
| (22 functions) | (`object/batch_moves149.c`, now in `fighter/knockdown.c` and `fighter/move_ticks.c`) move steps: knock-downs and their landings, throws with their speeds, timed recoveries, the part animation's end test (0x088D3EC0) |
| (22 functions) | (`object/batch_parts150.c`) steps of the characters that use the part animation: moved on by frame flags with voices, speeds and helpers, back to standing when it ends |
| (22 functions) | (`object/batch_moves151.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: a part character's teleport (0x089BF27C: 0x08AB147C), recoveries and slides, landings with a cue, jumps with their speeds |
| (22 functions) | (`object/batch_moves152.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: landings, jumps with speeds by strength, the standing step's start (0x08859E14), effects spawned on a frame flag, recoveries |
| (20 functions) | (`object/batch_moves153.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: the walk (0x08861E30: 0x08A1959C), landings and jumps with speeds by strength, an effect spawned with a step, per-strength move picks |
| (20 functions) | (`object/batch_moves154.c`) move steps: jumps and dashes with speeds by strength, landings, the move start that clears the hit state (0x088646CC), part-character counters |
| (20 functions) | (`object/batch_moves155.c`) move steps: the round's move start (0x0886469C), jumps with four speeds by strength, landings with a cue, timed charges and slides |
| (25 functions) | (`object/batch_round156.c`, now in `fighter/move_ticks.c`) the commonest move step: standing again (0x0886469C) once the animation ends, else ticked (21 copies and 4 relatives) |
| (50 functions) | (`object/batch_round157.c`) end-of-move steps in eight repeating shapes: standing again once the animation ends (some after 0x0886A530), else 0x0886DB2C and ticked |
| (18 functions) | (`object/batch_round158.c`) end-of-move steps that release the opponent or turn round, and a hold that drifts with the held direction (0x08944018) |
| (18 functions) | (`object/batch_round159.c`, now in `fighter/move_ends.c`) end-of-move steps that clear flags, release the opponent or play a cue; a part character's dash steps (0x089C1FDC) |
| (16 functions) | (`object/batch_round160.c`, now in `fighter/move_ends.c`) end-of-move steps: landings that stand up with a cue, timed endings that face the opponent, frame-flag steps |
| (16 functions) | (`object/batch_moves161.c`) move steps: landings into the next move, a combo chain by strength (0x089178BC: 0x08A60054), throws placed beside the opponent, speeds by strength |
| (14 functions) | (`object/batch_moves162.c`, now in `fighter/move_ticks.c`) move steps: the recovery step with its timer (0x088EF90C), knock-down landings by weight (0x0885C514: 0x08A191E0), jumps with their speeds, a chain wait |
| (12 functions) | (`object/batch_moves163.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: jumps with four speeds by strength, landings with a cue, the timed recovery step, a projectile on a frame flag (0x089612D0), a timed multi-hit |
| (12 functions) | (`object/batch_moves164.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: slides and falls into the next move, a part character's teleport landing and stance, a bounce that lifts the opponent (0x0890AA58) |
| (11 functions) | (`object/batch_moves165.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: landings into the next move, launches placed by side or facing, the round's crouching start (0x08864740), part-character flag steps |
| (21 functions) | (`object/batch_crouch166.c`) end-of-move steps that go back to crouching (0x08864740), in five repeating shapes and six singles |
| (10 functions) | (`object/batch_crouch167.c`) end-of-move steps back to crouching after 0x0886A530, a release, a turn or a wait |
| (10 functions) | (`object/batch_moves168.c`) move steps: endings that stand or crouch by a flag, slides that stop themselves, a flying slide (0x0892776C), moves picked by charge or lock |
| (10 functions) | (`object/batch_moves169.c`) move steps: jumps and dashes from frame flags (x by strength, 0x0892C3BC), landings with a cue or voice, part-character flag steps |
| (10 functions) | (`object/batch_moves170.c`, now in `fighter/landings.c`, `fighter/move_ends.c` and `fighter/move_ticks.c`) move steps: falls that land into a move, a dash that marks its start (0x08916878), a held opponent's puppet (0x0893E414), the timed recovery, per-charge picks |
| (10 functions) | (`object/batch_moves171.c`) move steps: landings with a slide, frame-flag jumps and dashes by strength with a cue, a timed slide (0x089A2DE4), part-character arrivals |
| (9 functions) | (`object/batch_moves172.c`) move steps: the guard stance start (0x08861EDC), air slides until landing, an effect on a frame flag, a pull toward the opponent (0x08937424) |
| (9 functions) | (`object/batch_moves173.c`) move steps: landings into the next move, the knock-out check after a hit (0x0885D21C), the block stance start (0x0887709C), part-character timers |
| (9 functions) | (`object/batch_moves174.c`, now in `fighter/move_ticks.c`) move steps: the KO check's entry, flights that land into a move, a lunge that marks its reach, a throw cut by the opponent's state, a stance voice |
| (8 functions) | (`object/batch_moves175.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: landings into a move, a slide into move 0xE, a part arrival, a mode-7 step table with a side-flag timer (0x088EDA28), jumps by strength |
| (8 functions) | (`object/batch_moves176.c`) move steps: a glide, landings into a move by strength, a stop-or-creep pair, a part hop, a lift on a frame flag, a side-shifted jump with a cue |
| (8 functions) | (`object/batch_moves177.c`) move steps: landings with a cue, a hop on a frame flag, a landing that turns or cues by the mark, a wait into the fall stance, timed rises by strength |
| (8 functions) | (`object/batch_moves178.c`) move steps: the stand-or-step check by +771 (0x0885F79C), a part landing with a bank cue, jumps by strength, a rise that sets a charge, a hold beside another object |
| (8 functions) | (`object/batch_moves179.c`, now in `fighter/move_ticks.c`) move steps: a flag that spawns a pair of effects, jumps by strength, a leap scaled by the gap to the opponent, a charged-input jump, a rise that marks a cancel |
| (8 functions) | (`object/batch_moves180.c`) move steps: shifted jumps by strength, a slide into a move, landings, an afterimage copied from the fighter, the landing after a hit (0x0885DD48) |
| (8 functions) | (`object/batch_moves181.c`) move steps: a stance follow-up pick, a dash that marks its start, a hop that may turn, landings into a move, a guard pick, a shadow spawned in the fighter's place |
| (8 functions) | (`object/batch_moves182.c`, now in `fighter/move_ticks.c`) move steps: the shadow entry, a chase on the opponent's state, a landing with a knock-down cue, a creep step, a throw start check, counted part hits that release a hold, a dash start |
| (8 functions) | (`object/batch_moves183.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: a flight that lands crouching (0x0892B5C0), landings with a cue, a held opponent's puppet, a dash start, a creep landing, a turn-or-timer dash, a projectile pair at full meter |
| (8 functions) | (`object/batch_moves184.c`, now in `fighter/move_ticks.c`) move steps: a slide that grabs a standing opponent, a timed step with a recovery, a projectile pair, slides and hops by strength, a guard dash stop, a rise that marks a cancel |
| (8 functions) | (`object/batch_moves185.c`, now in `fighter/knockdown.c` and `fighter/move_ticks.c`) move steps: a creep into the guard dash, a bounce into a second hop, creep landings, a held-button release, a rise with a one-time move, the knocked-out start (0x08863208) |
| (8 functions) | (`object/batch_moves186.c`) steps after a hit: get-up checks that knock out a fighter with no life left, the throw-hold pose (0x0886E17C), rises with a hit cue, a landing that sets the match slow-down |
| (8 functions) | (`object/batch_moves187.c`, now in `fighter/landings.c`, `fighter/move_ticks.c` and `fighter/special_steps.c`) move steps: a throw step table that keeps the opponent posed, a once-only landing follow-up, a throw slide placed by side, a puppet with hit data, landings, a jump with a guard pick |
| (8 functions) | (`object/batch_moves188.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) move steps: jumps by strength, a guard dash stop, a counted flight with a cue, a leap at the opponent, landings, the jump-start pick by guard direction (0x0885AA00) |
| (8 functions) | (`object/batch_moves189.c`, now in `fighter/move_ticks.c` and `fighter/knockdown.c`) move steps: a creep into the guard dash, an air slide landing, the bounce after a hit (0x0885E228), a landing that slows the match, a lunge to its mark, timed jumps with a guard pick, a part jump by strength |
| (8 functions) | (`object/batch_moves190.c`, now in `fighter/move_ticks.c` and `fighter/arrivals.c`) move steps: a part arrival by strength, an end that spawns a copy of the fighter, a slow hop, a wait landing, a flight with a cue, a charge counted by buttons held, a near-floor check, a drift |
| (8 functions) | (`object/batch_moves191.c`, now in `fighter/landings.c` and `fighter/move_ticks.c`) steps: a part effect's life check and homing, a frame-flag hop, a guard pick, a part dash, the guard stance start (0x088628EC), the round-end pose by life (0x08864284), a landing beside another object |
| (8 functions) | (`object/batch_moves192.c`, now in `fighter/move_ticks.c` and `fighter/knockdown.c`) steps: a near-floor landing by the opponent's state, a glide push, a creep by frame flags, the roll-out get-up (0x0885E2F0), the jump landing (0x0885B3C4), projectile pairs, a lunge to its mark |
| (8 functions) | (`object/batch_moves193.c`, now in `fighter/move_ticks.c`) steps: a part hold-to-charge, a landing that slows the match, a dash that casts an afterimage, a part arrival hop, the intro effect, the super-start flash (0x08880568), a carry that drops the opponent, a leap aimed at the opponent's height |
| (8 functions) | (`object/batch_moves194.c`, now in `hud/round_banner.c`, `fighter/move_ticks.c` and `hud/menu_screen.c`) steps: the menu countdown voice (0x08855DBC), the back-flip by jump table (0x0885B1A0), the win-pose pick by held button (0x08863504), throw holds that place either fighter, a wait landing, a part jump, a menu left / right cycle |
| (12 functions) | (`object/batch_moves195.c`) throw steps: the throw step table then the opponent placed (0x0886DDCC), air-throw tables, place picks by frame flag, and the menu item step table with its countdown voice (0x08854E00) |
| (8 functions) | (`object/batch_moves196.c`, now in `fighter/throws.c` and `hud/menu_screen.c`) throw steps: holds that launch on a frame flag, part throw hops / flights / dashes, a part grab that takes a new opponent (0x089BA358), a release hop, the menu cursor entry (0x08855384) |
| (8 functions) | (`object/batch_moves197.c`, now in `fighter/move_ticks.c` and `object/effect_steps.c`) steps: a throw slam that slows the match, a throw hold that turns both fighters, the stage-edge throw start (0x088F2210), a hop to a picked spot, guard dashes with a follow-up pick, a part shot start, a carry that rides another object |
| (7 functions) | (`object/batch_moves198.c`, now in `fighter/rushes_and_charges.c`, `fighter/fighter_frame.c`, `fighter/move_ticks.c`, `fighter/hit.c`, `hud/round_banner.c` and `hud/menu_screen.c`) steps: a part dash hop, the round-start banner (0x08880F70), the dizzy get-up (0x0885E3D8), a leap aimed by distance, a projectile pair, the combo-count voice (0x088801F8), the menu left / right / confirm pad (0x0888BBB4) |
| (5 functions) | (`object/batch_moves199.c`, now in `network/state.c` and `fighter/move_ticks.c`) steps: the network session's next-slot search under its semaphore (0x088DC948), a throw start by the opponent's character (0x088EDC14), projectile, afterimage and copy spawns |
| (6 functions) | (`object/batch_moves200.c`, now in `object/effect_steps.c` and `fighter/move_ticks.c`) steps: the hit spark step table and its combo check (0x0887F380), a stage-10 knock-over throw start, a landing beside another object that nudges the opponent, stance hops into move 0x1C, a glide with a guard pick |
| (5 functions) | (`object/batch_moves201.c`, now in `fighter/move_ticks.c` and `hud/menu_screen.c`) steps: a lunge that flashes until its mark, a knock-up start by the opponent's character, a bounce that flips its guard, a hop / dash / land by flags, the options row with left / right / confirm / back (0x08834AC8) |
| (4 functions) | (`object/batch_moves202.c`, now in `fighter/move_ticks.c`) steps: a copy spawned on an end frame, a win-pose start with a stage-9 special (0x08900EFC), a lunge into a charge move, an intro that rides its partner (0x0898E608) |
| (4 functions) | (`object/batch_moves203.c`, now in `fighter/move_ticks.c` and `object/effect_steps.c`) steps: a part character's random pick of three follow-ups (0x089BEFCC), a timed part effect that stops and fades, a copy spawned on an end frame, a pair of glows on the fighter (0x089040B4) |
| (3 functions) | (`object/batch_moves204.c`, now in `fighter/move_ticks.c`) steps: a projectile pair with a voice by strength, the knock-down end that rolls or gets up (0x0885DE60), a jump that lands into move 0x22 by strength |
| (3 functions) | (`object/batch_moves205.c`, now in `object/effect_steps.c` and `fighter/move_ticks.c`) steps: a pickup its owner catches standing still (0x0898847C), a part shot start beside its owner, a projectile pair by strength |
| (3 functions) | (`object/batch_moves206.c`, now in `fighter/move_ticks.c`) steps: win-pose starts by the opponent's character with a coin toss (0x0895BF64) or late-round sparkles (0x08947614), a copy with two trailing glows (0x0899C3A0) |
| (3 functions) | (`object/batch_moves207.c`, now in `fighter/hit_check.c` and `fighter/move_ticks.c`) steps: the throw target search over the fighters (0x0886A890), a hop-and-land sequence with a voice, held-opponent puppets with an extra one at full meter |
| (3 functions) | (`object/batch_moves208.c`, now in `fighter/move_ticks.c` and `object/effect_steps.c`) steps: a part throw fall with bank cues by strength, a part shot launched from its owner's hand with its life by flight time (0x089CB974), a puppet with two trailing glows |
| (2 functions) | (`object/batch_moves209.c`, now in `fighter/special_steps.c` and `fighter/state.c`) the fighter's per-frame step by +6 with hit-stop and the locked-fighter path (0x08859C58), a mash-to-extend hop (0x0894A0B0) |
| (2 functions) | (`object/batch_moves210.c`, now in `fighter/rushes_and_charges.c`) steps: a held-button charge that releases into a rush (0x0896DB0C), a charge that spawns a spark pair and steps on into move 0x25 (0x0896E7E0) |
| (2 functions) | (`object/batch_moves211.c`, now in `fighter/move_ticks.c` and `task/option_mode.c`) steps: the win-pose picker by +692 with a walk toward a facing opponent (0x088ED874), a menu value stepped by left / right with key repeat (0x088CD120) |
| (2 functions) | (`object/batch_moves212.c`, now in `fighter/hit_check.c` and `task/option_mode.c`) steps: an options page stepping two values with left / right (0x088CC798), the throw check against one opponent by hit box (0x0893B674) |
| (2 functions) | (`object/batch_moves213.c`, now in `fighter/arrivals.c` and `fighter/move_ticks.c`) steps: an intro that drops in with a ring of eight sparks (0x08993C6C), a copy pair each set up by 0x089A3B6C |
| (2 functions) | (`object/batch_moves214.c`, now in `fighter/hit_sparks.c` and `fighter/arrivals.c`) steps: hit sparks spawned at an offset by strength (0x08880034), a summoned helper that rides in, waits, hops and lands (0x08972670) |
| (3 functions) | (`object/batch_moves215.c`, now in `fighter/meter.c` and `fighter/move_ticks.c`) the super meter gain with its team-mode paths (0x0886CA2C), two frame-flag steps that throw hit sparks |
| (12 functions) | (`object/batch_moves216.c`, now in `fighter/meter.c` and `fighter/move_starts.c`) special-move starts that charge the super meter by a fixed amount, and the meter's 16-bit entry (0x088D34F4) |
| (9 functions) | (`object/batch_moves217.c`) special-move starts with their meter change, one that spends 144 meter (0x088F096C) |
| (11 functions) | (`object/batch_moves218.c`, now in `fighter/move_starts.c`) special-move starts with their meter change, a throw count with meter (0x0895E460), a part two-way special |
| (11 functions) | (`object/batch_moves219.c`) special-move starts with their meter change |
| (12 functions) | (`object/batch_moves220.c`, now in `fighter/move_starts.c`) special-move starts with their meter change, the meter gain scaled by a per-character rate (0x0886D560) |
| (12 functions) | (`object/batch_moves221.c`) super starts that spend 144 meter at the character's rate, special starts with their meter change |
| (12 functions) | (`object/batch_moves222.c`, now in `fighter/move_starts.c`) special-move starts with their meter change: rush starts by guard / choice, a super that spends 144 meter, part starts |
| (10 functions) | (`object/batch_moves223.c`, now in `fighter/move_starts.c`) special-move starts with their meter change and launch speeds, a super with strength by distance (0x089C8CEC) |
| (9 functions) | (`object/batch_moves224.c`, now in `fighter/move_starts.c`) special-move starts with their meter change and launch speeds |
| (9 functions) | (`object/batch_moves225.c`) special-move starts with launch speeds, a leap at another object, a part start with its level by distance (0x089B87A8) |
| (8 functions) | (`object/batch_moves226.c`) special-move starts with launch speeds, and the meter award for a landed hit (0x08872410) |
| (8 functions) | (`object/batch_moves227.c`, now in `fighter/move_starts.c`) special-move starts with launch speeds, a rush that may switch to a locked air version (0x08993E28), the strength bump by distance or button (0x089A5AEC) |
| (8 functions) | (`object/batch_moves228.c`, now in `fighter/move_starts.c`) special-move starts with launch speeds, rush starts by guard and button |
| (8 functions) | (`object/batch_moves229.c`) special-move starts with launch speeds, a rush that turns into an air rush, part starts |
| (5 functions) | (`object/batch_moves230.c`) special-move starts with their meter change, a counted fifth use and a two-step special |
| (5 functions) | (`object/batch_moves231.c`, now in `fighter/meter.c` and `fighter/move_starts.c`) special-move starts by distance, button and part level, and the meter gain for a strength picked by distance |
| (20 functions) | (`object/batch_moves232.c`) special-move starts built on the meter gain by distance, with a fixed move or strength + base |
| (16 functions) | (`object/batch_moves233.c`) special-move starts on the meter gain by distance with their launch speeds and flags |
| (10 functions) | (`object/batch_moves234.c`, now in `fighter/move_starts.c`) special-move starts on the meter gain by distance with table or facing speeds |
| (4 functions) | (`object/batch_moves235.c`) special-move starts that start once then step through a handler table, and two with a rise or part flags |
| (3 functions) | (`object/batch_moves236.c`, now in `fighter/move_starts.c` and `fighter/special_steps.c`) a held special with a countdown and charge, and two special starts by button, distance and choice |
| (5 functions) | (`object/batch_moves237.c`, now in `fighter/special_steps.c`) special moves with later steps: strength handler tables, a three-step special, a leap to the opponent, a slide to a stop and a held release |
| (3 functions) | (`object/batch_moves238.c`) special moves with later steps: a dash that stops before reversing, a dash on frame flags and a start by button with a nudge |
| (2 functions) | (`object/batch_moves239.c`) a three-step special with a held count and a timed special picked by choice, unlock and button |
| (2 functions) | (`object/batch_moves240.c`) a chained special with a follow-up count and a special start by button with a hop |
| (3 functions) | (`object/batch_moves241.c`, now in `fighter/move_ticks.c`) a bouncing special, a held special that repeats on the button and a special that throws one or two projectiles |
| (4 functions) | (`object/batch_moves242.c`, now in `fighter/move_ticks.c`) specials that throw one or two projectiles on a frame flag (objects 0, 3, 7, 0xB) |
| (2 functions) | (`object/batch_moves243.c`, now in `fighter/move_ticks.c` and `fighter/hit_sparks.c`) an effect spawner after a cue and a hop-and-land special in seven steps |
| (24 functions) | (`object/batch_moves244.c`, now in `fighter/move_ticks.c`) special-move follow-ups that call the effect spawner on a frame flag |
| (14 functions) | (`object/batch_moves245.c`) more special-move follow-ups calling an effect on a frame flag |
| (10 functions) | (`object/batch_moves246.c`) special-move follow-ups calling the effect spawner with a count, a push or a second effect |
| (3 functions) | (`object/batch_moves247.c`, now in `fighter/move_ticks.c`) special-move steps that set +573 through 0x0886E294 and call the effect spawner |
| (2 functions) | (`object/batch_moves248.c`, now in `fighter/move_ticks.c`) a leap that hands over to 0x08921FD8 and a special that calls the effect spawner once per frame flag |
| (2 functions) | (`object/batch_moves249.c`) special-move steps that leap once ended and call the effect spawner on a frame flag |
| (3 functions) | (`object/batch_moves250.c`, now in `fighter/move_ticks.c`) special-move steps that set +573 after their effect: a dash, a throw of object 0x16 and a counted hop |
| (1 functions) | (`task/fight_round.c`) a three-item menu: cursor by the pad, picked on the button or a countdown, labels drawn by 0x0880A6CC |
| (1 functions) | (`task/fight_round.c`) a six-item menu: cursor by a pad with auto-repeat, picked or cancelled on the buttons |
| (2 functions) | (`object/batch_moves253.c`, now in `fighter/special_steps.c`) a mashed special and its start: presses past a level restart it at that strength, ended when its count runs out |
| (3 functions) | (`object/batch_moves254.c`, now in `fighter/knockdown.c`) a fighter's fall start, its fall (lies down on landing, or the recovery once allowed) and its knockdown-recovery start: state reset, then stay down or a short / long hop back by held direction, or for the computer by level, distance and random bits |
| (1 functions) | (`object/batch_moves255.c`, now in `fighter/special_steps.c`) a mashed hold throw: holds the opponent while a count runs, presses keep it going and change its strength |
| (1 functions) | (`task/fight_round.c`) a grid cursor: column and row moved by a pad's press or held repeat, wrapping round |
| (3 functions) | (`fighter/counters.c`, 0.225.0) the meter gain at strength 2 picked by distance and two special starts that use it with +81 |
| (75 functions) | (`object/batch_supers258.c`, helper `object/super_start.h`; now `fighter/supers.c` and `fighter/super_start.h`) super-combo starts: choice / distance / gauge checks, the super state, its number and the start through 0x0886D2EC / 0x0886D3E0 |
| (5 functions) | (`object/batch_moves259.c`, now in `fighter/move_starts.c`) the buttons-to-special check (allowed list, button bit, mode cue) and the attack step that ends or starts it |
| (16 functions) | (`object/batch_moves260.c`, now in `fighter/move_ticks.c`) characters' attack steps that are the shared one under their own address, and three with a step of their own first |
| (9 functions) | (`object/batch_moves261.c`, now in `fighter/move_starts.c`) normal-attack starts and steps around the shared attack step: face, meter, move by strength or distance; a hit counter; a stance table |
| (7 functions) | (`object/batch_moves262.c`, now in `fighter/move_starts.c`) normal-attack starts that pick their move by button or distance before the shared attack step |
| (2 functions) | (`task/fight_round.c`) a menu on the grid cursor and its start: pick / cancel counted with their cues, or the cursor moved; its column drawn by 0x0883A6E0 |
| (2 functions) | (`object/batch_moves264.c`) normal attacks with steps of their own around the shared attack step: a rush and a crouching attack with a push |
| (4 functions) | (`object/batch_moves265.c`, now in `fighter/move_starts.c`) normal attacks by stance with their own push step (one body at two addresses), a stance dispatcher and a charge use |
| (16 functions) | (`fighter/commands.c`, rewritten readably in 0.188.0) a fighter's command input check: the layout's command table entry, new presses merged into +760, else the command's checker; a button-set match; the alternate setting, the random input waits and the computer's direction timers |
| (27 functions) | (`fighter/commands.c`, rewritten readably in 0.188.0) command checks by number, the command check over six more checker tables, held-all-buttons checks (one pad or both), a command-9 state and the escape check |
| (38 functions) | (`fighter/specials.c`, rewritten readably in 0.188.0) special moves started from a command: command check, choice / busy test, condition, preparation, number, facing and start; command and held-button wrappers |
| (20 functions) | (`object/batch_pads269.c`) whether a pad pressed a menu button: per player slot, by the game's pad flags, the plain checks (menu buttons or bit 15); screens that move on or skip on a press |
| (4 functions) | (`object/batch_target270.c`) picking the opponent in two-on-one fights, and the ground / air throw checks |
| (33 functions) | (`object/batch_grabs271.c`) command throws: the throw checks with a move on a catch and another on a miss |
| (30 functions) | (`fighter/cancels.c`, `fighter/part_stick.c`, `fighter/move_starts.c`, `task/link_steps.c`, `object/effect_steps.c`, `fighter/handicaps.c`, rewritten readably) what was batch_misc272: cancels into a special or super and a special's input check, the second set of inputs some characters read, a few characters' attack starts and a lift, a linked pair's steps, effects that count down or follow their fighter, a list-driven picture spawn, a hit spark on a fighter, a held-then-dropped piece, and the computer's handicap in the timed modes |
| (20 functions) | (`fighter/hit_check.c`, rewritten readably in 0.189.0) the hit check: which sides a hit can land on, the hit applied to the result block, the attacker/defender pairing, a throw landing and its hit, a hit landing on the defender, a hit object landing, two hits clashing, hit / hurt box tests and the hit try |
| (20 functions) | (`object/batch_holds274.c`) throw holds: the step that lands a caught throw when the animation flags it, and the launches that follow |
| (10 functions) | (`object/batch_jumps275.c`) special jumps that end in the common lift once +123 is set, jumps steered by the part's stick, landing from a hit |
| (8 functions) | (`object/batch_input276.c`, now in `fighter/commands.c` and `fighter/hit.c`) command element steps (direction match, release, timed, held-button timers, a random wait, button elements) and a hit handler by the defender's reaction |
| (8 functions) | (`fighter/hit_pass.c`, rewritten readably in 0.189.0) the hit loops: fighter against fighter, each projectile against the fighters, hit against hit, all fighters' hits and clashes, the frame's hit pass, a projectile's flight |
| (3 functions) | (`fighter/round_setup.c`, rewritten readably in 0.190.0) round set-up: one-on-one and two-on-one rounds, the round's line-up, pairing, cpu choices and hit slots |
| (11 functions) | (`fighter/guard.c`, rewritten readably in 0.190.0) guard stun: the counter, the push-back, the shake and the stance while blocking; guard reactions, guard crushes, knock-up starts, the stand-up choice and stun recovery |
| (6 functions) | (`fighter/cpu_counter.c`, rewritten readably in 0.190.0) the cpu's counter-move choice: frames to the opponent's next hit, the answers that fit, the pick; cpu script steps that take it |
| (6 functions) | (`network/state.c`, 0.232.0) the wireless (ad-hoc) link's receive: PTP or PDP by the connection's kind, the sender's peer, the stream and datagram receive loops, the link thread |
| (28 functions) | (`fighter/rushes_and_charges.c`, `object/effect_steps.c`, `fighter/specials.c`, `fighter/free_steps.c`, rewritten readably) what was batch_steps282: dashes that throw sparks, back-steps with the computer's timings, a rush that stops at a wall, a held-and-released charge, effect script steps, a sliding piece, an arm piece, the air special and air super starts, and the two lying-down waits |
| (5 functions) | (`fighter/handicaps.c`, rewritten readably) the computer fighters' levels, the round's and the line-up's handicap set-up, and the lot the computers draw |
| (6 functions) | (`hud/bar_numbers.c`, rewritten readably) the hit counts each side shows, the score and fight number under the bars, which of them a bar shows, and a bar's row of icons |
| (3 functions) | (`task/fight_tune.c`, `hud/queued_pictures.c`, `fighter/cpu_block.c`, rewritten readably) the fight's tune, the fight's six queued pictures, and whether a coming attack would reach the fighter |
| (5 functions) | (`hud/scroll_list.c`, `hud/colour_cycler.c`, `gfx/textures.c`, `stage/layers_place.c`, rewritten readably) the rest of batch_roots283: a scrolling list's six entries, a colour-cycling object's colours, the bytes a texture's pixels take, and the stage's three layers placed from two sets of scroll records |
| (25 functions) | (`hud/scroll_list.c`, `hud/colour_cycler.c`, `hud/icon_row.c`, `fighter/cpu_block.c`, `fighter/handicaps.c`, `gfx/textures.c`, `task/fight_pictures.c`, rewritten readably) what batch_roots283 set free: the scrolling list's steps, the colour-cycling object's steps, a bar's icon row, whether there is something to block, the computers' lot by mode, the 2D library's texture copies, the sprite cells' and the fight screen's pictures, and the fight task's set-up step |
| (12 functions) | (`object/batch_engine285.c`, now `fighter/fighter_frame.c`) the fighter's own frame: the object's frame and running frame, the round start with the mode's handicaps and the side's numbers, the timers that count down every frame, the dizzy wait and the fall or knock-out it ends in |
| (15 functions) | (`fighter/free_steps.c` and `fighter/fight_reset.c`, rewritten readably) more of the fighter's engine: the taunt check and its tables, the jump back in, a cpu's counter start, the jump, fall, recovery, move-end, ground and block steps that try each way out in turn, two characters' change into each other, the fight's memory reset |
| (33 functions) | (`fighter/counters.c`, 0.225.0) the counter out of a block: the shared checks (paying for it, the move out of a guard, timings by buttons) and each character's counter (28) |
| (49 functions) | (`fighter/move_leaves.c`, `network/state.c`, `task/fight_round.c`, `object/object_steps.c`, 0.231.0) small leaves: state and step setters, step dispatchers, frames around one call, the link's list helpers, one frame of movement, a cpu's plan, two request records |
| (41 functions) | (`fighter/move_leaves.c`, `network/state.c`, `object/object_steps.c`, `task/fight_round.c`, 0.231.0) small leaves: move and step starts with their speeds and animations, cpu scripts by kind, a name compare, objects shown by a player's record, new objects for a move, a piece's place by its owner's frame, the fight task's sub-step |
| (19 functions) | (`fighter/counters.c`, `fighter/move_starts.c`, `fighter/character_setups.c`, `task/fight_round.c`, 0.225.0) character counter starts, move starts behind a command check, pieces and objects a move brings out, who is ahead on vitality |
| (16 functions) | (`fighter/move_starts.c`, `fighter/counters.c`, `task/ending.c`, 0.225.0) more move starts behind their checks, counter starts, leaps and run-ins, a call with +144 standing in for +112 |
| (14 functions) | (`fighter/counters.c`, `fighter/move_starts.c`, `task/fight_round.c`, 0.225.0) move starts behind their checks, a counter start, a fall onto the ground, the paid escape, the two play clocks |
| (13 functions) | (`fighter/move_starts.c`, 0.225.0) ten moves that need the guard bar broken (one shape), the stage pick stepping back through its list, a dive start, a move for choices of 0 or more |
| (12 functions) | (`fighter/move_starts.c`, `fighter/character_setups.c`, 0.226.0) more move starts behind their checks, the stage pick stepping on, a throw check, objects two moves bring out, a step by the opponent's height |
| (12 functions) | (`fighter/move_starts.c`, 0.226.0) moves that need the guard bar broken (a second shape), super starts for the choice 0 |
| (19 functions) | (`object/batch_steps296.c`, now in `fighter/step_choosers.c`, `fighter/commands.c`, `network/state.c` and `object/effect_steps.c`) steps the new leaves freed: choosers between two handlers, a falling attack's follow-ups, a leap start, an object that wanders across, the link's record for an address, a move's step by +192 |
| (10 functions) | (`object/batch_steps297.c`, now in `fighter/move_starts.c`, `network/state.c` and `object/effect_steps.c`) a grab out of a move, the link's time-outs, follow-ups by button, an object that follows its owner's move, a dive's step, two characters' guard moves, two heavy-move starts |
| (9 functions) | (`object/batch_steps298.c`, now in `object/effect_steps.c`, `fighter/move_starts.c`, `fighter/move_ticks.c` and `task/fight_screens.c`) five characters' pieces that follow their fighter's frame, a held projectile's release, a third guard move, a hop's step and landing, the fight task's step |
| (5 functions) | (`object/batch_steps299.c`, now in `network/state.c`, `fighter/move_ticks.c`, `fighter/move_starts.c`, `object/effect_steps.c` and `hud/bar_numbers.c`) a new entry for the link's list, a move's step with a dive, a fourth guard move, a sixth piece that follows its fighter, the mark beside a fighter |
| (4 functions) | (`object/batch_steps300.c`, now in `object/effect_steps.c`, `fighter/specials.c`, `fighter/move_starts.c` and `fighter/move_ticks.c`) a helper fighter's start, a super's start from the ground or the air, the throwing taunt, a dive kick's step with its throw |
| (4 functions) | (`object/batch_steps301.c`, now in `object/effect_steps.c`, `network/state.c` and `task/scripts.c`) a second helper fighter's start, a new entry in the link's table of peers, the piece that follows characters 17 and 19, the screen object serving the frame's requests |
| (2 functions) | (`object/batch_steps302.c`, now in `fighter/move_ticks.c`) an air move's way down with its attack and throw, the block's start |
| (3 functions) | (`object/batch_steps303.c`, now in `fighter/move_ticks.c`) two characters' helper fighters' starts, a forward dash that can turn into a move |
| (2 functions) | (`object/batch_steps304.c`, now in `fighter/move_ticks.c` and `fighter/arrivals.c`) a reaching grab's step, an entrance that walks in |
| (2 functions) | (`object/batch_steps305.c`, now in `fighter/move_ticks.c`) a second held projectile's release (by distance for the cpu), a rolling attack's step with its sparks |
| (7 functions) | (`object/batch_steps306.c`, now in `object/effect_steps.c`, `fighter/hit.c`, `fighter/step_choosers.c` and `network/state.c`) starts for a following piece, a move's object and the side mark, the taunt's wait, the block's first step, a chooser by the animation's flags, the link's entry for an address |
| (4 functions) | (`network/state.c`, 0.232.0) the link play's upper layers: the check that every peer answered alike, a message's send by kind, the thread that brings the wireless link up, and the settings exchange before a match |
| (20 functions) | (`object/batch_tiny308.c`, now in `network/state.c`, `fighter/move_ticks.c`, `fighter/step_choosers.c`, `fighter/specials.c`, `fighter/hit_check.c` and `fighter/move_starts.c`) small ones whose callees are all done: the link play's wait for every peer's answer and two of its wrappers, and moves' starts and steps that pass on to one of two others |
| (19 functions) | (`fighter/move_starts.c`, `object/object_steps.c`, `network/state.c`, 0.231.0) more small ones: moves' starts behind their checks, a few steps, the objects they make, and a link message's dispatch |
| (28 functions) | (`fighter/move_starts.c`, 0.231.0) moves' starts behind their checks: nineteen super moves of two shapes, and a few near them |
| (15 functions) | (`fighter/move_starts.c`, `task/fight_round.c`, `hud/menu_screen.c`, `object/object_steps.c`, 0.231.0) more small ones: the two boss partners' set-up, a cursor's moves, a table byte, the stored block, an object's copy, and more moves' starts and steps |
| (19 functions) | (`fighter/move_starts.c`, `task/fight_round.c`, `object/object_steps.c`, 0.231.0) more small ones: the next opponents out of a list, an object's steps, and more moves' starts and steps |
| (12 functions) | (`fighter/move_starts.c`, `task/fight_round.c`, `fighter/trail.c`, 0.231.0) more small ones: the two partners' downs in a two-on-one fight, a random opponent, a time written out as text, three trail objects, and more moves' starts and steps |
| (12 functions) | (`fighter/partners.c`, `task/fight_round.c`, `fighter/round_setup.c`, `object/ranking.c`, `network/state.c`, `object/effect_steps.c`, `fighter/move_starts.c`, 0.224.0) middle-sized ones: the two-on-one fight's first partner and its round's end, who leads on vitality, a list of opponents, a record's comparison, a link peer's removal, two follower pieces, a leap's start and a few moves' starts |
| (8 functions) | (`task/fight_round.c`, `hud/fighter_labels.c`, `fighter/guard.c`, `fighter/character_setups.c`, `object/ranking.c`, 0.224.0) middle-sized ones: who leads on vitality with a handicap, the combo count's text, how long a block's push lasts, a round's winner in the fights through a list of opponents, a result's place in a ranking, and three sets of objects |
| (1 functions) | (`network/link.c`) the link play's connection to one peer, a step at a time |
| (18 functions) | (`object/batch_inputs317.c`) the characters' move inputs, looked at every frame a fighter is free to act: eighteen characters' chains of checks, each a plain list |
| (15 functions) | (`object/batch_steps318.c`, now in `hud/menu_screen.c`, `hud/strips.c`, `fighter/step_choosers.c`, `fighter/move_ticks.c` and `object/effect_steps.c`) what the small ones set free: steps that pass on by kind, strength or chance, a grid menu's cursor and choice, and the combo and time texts |
| (11 functions) | (`object/batch_inputs319.c`) eleven more characters' move inputs, chains with a turn in them: another order for one form, an input counted instead of checked, or a start that takes a number |
| (10 functions) | (`object/batch_steps320.c`, now in `task/fight_round.c`, `network/state.c`, `object/effect_steps.c`, `fighter/move_starts.c`, `fighter/move_ticks.c` and `fighter/specials.c`) a round's start by the kind of fight, the link's incoming messages, two characters' follower pieces, and moves' starts |
| (8 functions) | (`object/batch_steps321.c`, now in `task/fight_round.c`, `hud/menu_screen.c`, `network/state.c` and `fighter/step_choosers.c`) the next opponent a list allows, a menu's own thread, the link's match-up steps, and moves' steps in the air and on the way down |
| (3 functions) | (`object/batch_steps322.c`, now in `fighter/move_starts.c`, `fighter/move_ticks.c` and `fighter/special_steps.c`) the block's second step, a character's punch move by its kind, and a held move's player side |
| (2 functions) | (`object/batch_steps323.c`, now in `task/fight_round.c` and `network/state.c`) a round's end for the winner (one on one, and the fights with partners), and the link play's own frame for a peer |
| (14 functions) | (`fighter/move_starts.c`, `task/fight_round.c`, 0.231.0) more small ones: who leads by the mode, a random partner, and moves' starts by the choice |
| (14 functions) | (`object/batch_steps325.c`, now in `fighter/step_choosers.c`, `fighter/specials.c`, `fighter/hit.c`, `network/state.c` and `object/effect_steps.c`) the link's work every frame, a throw's input for four characters, entrances and picks by who the opponent is, a hit landing, and a few moves' steps |
| (4 functions) | (`object/batch_inputs326.c`) four more characters' move inputs: three plain chains, and one whose starts answer the other way round |
| (6 functions) | (`fighter/partners.c`, `fighter/round_setup.c`, `network/state.c`, `fighter/step_choosers.c`, 0.224.0) a partner's wait before coming back, three random opponents, a fighter's stored block at a round's start, a link peer's node freed, and two moves' steps |
| (5 functions) | (`fighter/round_setup.c`, `object/ranking.c`, 0.224.0) four ways a list of opponents is made (at random, from a mode's table, in pairs, and in random pairs), and a result's place among a mode's ten best |
| (1 functions) | (`hud/status_display.c`) the run's own line on screen in the modes with a list of opponents: the time, and a row of marks or the number left |
| (7 functions) | (`object/batch_steps330.c`, now in `fighter/commands.c`, `fighter/move_ticks.c` and `task/fight_screens.c`) Seven steps the tiny pieces set free |
| (6 functions) | (`object/batch_mixed331.c`, now in `fighter/partners.c`, `fighter/round_setup.c`, `network/state.c` and `object/ranking.c`) Six mixed pieces around lists and links |
| (5 functions) | (`object/batch_steps332.c`, now in `task/fight_round.c`, `fighter/move_starts.c` and `network/state.c`) The round's judge and four steps beside it |
| (6 functions) | (`object/batch_steps333.c`, now in `task/fight_screens.c` and `task/scripts.c`) Next opponent by mode, the fight's frame and a script reader |
| (8 functions) | (`syslib/system.c`, `syslib/sound_calls.c`, `syslib/callbacks.c`) Library: event flag wrappers, sound tempo and two callback tables |
| (9 functions) | (`object/batch_steps335.c`, now in `task/fight_round.c`, `syslib/callbacks.c` and `object/effect_steps.c`) A fight's way out, a round's last frames and four callers of the callback tables |
| (3 functions) | (`object/batch_steps336.c`, now in `syslib/callbacks.c`, `task/fight_round.c` and `stage/objects.c`) The callback tables' reset, a round's last frames by kind, a screen piece's start |
| (13 functions) | (`syslib/draw2d.c`, `task/fight_screens.c`, `gfx/textures.c`, `syslib/system.c`, `syslib/sound_calls.c`) Library: fade colour, sound thread flags, entries given back, a callback by hand |
| (12 functions) | (`object/batch_tiny338.c`, now in `syslib/sound_calls.c`, `gfx/picture_lists.c`, `network/state.c`, `object/effect_steps.c` and `task/boot.c`) The game's doors to the sound thread's flags and the lists a screen loads |
| (9 functions) | (`object/batch_steps339.c`, now in `fighter/move_ticks.c`, `task/fight_screens.c`, `task/fight_network.c` and `task/fight_round.c`) Two characters' flashes, a screen's start, the fight's flash, the cpu's two choices |
| (12 functions) | (`object/batch_steps340.c`, now in `task/fight_round.c`, `task/title.c`, `task/fight_network.c` and `object/effect_steps.c`) A round's end by its screen, a pause's start and end, the attract mode's and the link's start |
| (4 functions) | (`object/batch_steps341.c`, now in `task/fight_round.c`, `hud/menu_screen.c` and `task/fight_network.c`) A round's winner marked, the pause menu's frame, the link's fighters set up again |
| (15 functions) | (`syslib/draw2d_draws.c`, `syslib/callbacks.c`, `syslib/sound_calls.c`, `save/dialog.c`) Library: the frame's pools, a strip drawn, the save dialog's small ends, memory stick check |
| (9 functions) | (`object/batch_mixed343.c`, now in `hud/strips.c`, `save/dialog.c`, `task/fight_screens.c` and `task/fight_network.c`) The strips drawn every frame, the save screen's small ends, the menus' frame by mode |
| (9 functions) | (`object/batch_save344.c`) The save screen's loop, a save's start, the link's step back into a fight |
| (10 functions) | (`save/dialog.c`, `sound/sequencer.c`, `syslib/tables.c`, `syslib/sound_calls.c`) A save from the save screen; library: the sound thread stopped and started, a record taken |
| (4 functions) | (`object/batch_mixed346.c`, now in `syslib/sound_calls.c`, `fighter/partners.c` and `task/fight_round.c`) A sound request by its kind, a pair made partners, the sound thread's restart |
| (10 functions) | (`object/batch_mixed347.c`, now in `save/dialog.c`, `task/fight_round.c` and `fighter/commands.c`) Callers of the hand-written pieces: the save screen's question, a fighter waiting and coming back, a challenger |
| (5 functions) | (`object/batch_mixed348.c`, now in `task/fight_round.c`, `task/title.c` and `fighter/partners.c`) The cpu's team, a fighter beaten, the attract mode's script, a partner called in |
| (1 functions) | (`network/lobby.c`) The link's menu of three questions |
| (3 functions) | (`object/batch_steps350.c`, now in `task/title.c`, `task/fight_round.c` and `fighter/step_choosers.c`) The attract mode's frame, a round's start once ready, a standing fighter's next move |
| (4 functions) | (`object/batch_steps351.c`, now in `fighter/step_choosers.c`) Four more of a fighter's choices of what to do next |
| (5 functions) | (`object/batch_steps352.c`, now in `fighter/step_choosers.c` and `task/title.c`) A fighter's walk and its choice, the attract mode's whole frame |
| (12 functions) | (`object/batch_text353.c`) Names drawn with the system's font, and the link's lines of players |
| (13 functions) | (`fighter/step_choosers.c`, `network/room.c`, `network/link.c`) The link: a room joined, lists under a semaphore, a port opened, a packet's record |
| (2 functions) | (`network/room.c`) The link: a room made, and the list of its players |
| (8 functions) | (`network/room.c`) The link: a room shown and waiting, kept names looked after, packets sent |
| (1 functions) | (`network/room.c`) The link's request to another player |
| (3 functions) | (`network/room.c`) The link: two small packets, the menu's frame while a room is shown |
| (42 functions) | (`syslib/frame_ends.c`) Library: the ends of longer routines and one-line leaves |
| (21 functions) | (`syslib/system.c`, `syslib/callbacks.c`, `syslib/sas.c`, `syslib/display_list.c`, `sound/voices.c`, `sound/sequencer.c`) Library: drawing list commands, callback tables cleared, an event flag polled |
| (27 functions) | (`syslib/sas.c`, `syslib/display_list.c`, `sound/sequencer.c`, `sound/voices.c`) Library: the sound voices behind their guard, drawing list commands, more ends |
| (14 functions) | (`syslib/display_list.c`, `syslib/sas.c`, `sound/voices.c`, `sound/sequencer.c`) Library: the frame's pools turned over, the sound core's output, a track's number |
| (10 functions) | (`save/dialog.c`, `syslib/display_list.c`, `syslib/sas.c`, `sound/sequencer.c`, `libc/softfloat.c`) Library: the memory stick's free room, the display's buffer, voice volumes and envelopes |
| (18 functions) | (`syslib/display_list.c`, `sound/voices.c`, `libc/softfloat.c`) Library: a sound bank's chunks, the scissor and texture commands, loops over the voices |
| (7 functions) | (`object/lists.c`, `syslib/tables.c`, `syslib/system.c`, `syslib/display_list.c`, `sound/voices.c`) The frame's start; library: system callbacks, the display's mode, a voice reset |
| (5 functions) | (`syslib/draw2d_draws.c`, `syslib/display_list.c`, `sound/sequencer.c`) Library: the frame's list run by layer, a primitive, a sequence started and reset |
| (15 functions) | (`syslib/display_list.c`, `sound/voices.c`, `libc/softfloat.c`) Library: drawing list commands for the list in use, a sound bank's entries, a volume's pan |
| (7 functions) | (`syslib/callbacks.c`, `syslib/display_list.c`, `sound/voices.c`) Library: the sound's voices set up and gathered, sound requests carried out, the drawing buffer |
| (8 functions) | (`syslib/display_list.c`, `sound/voices.c`, `libc/softfloat.c`) Library: the drawing state reset, a sound bank's instruments, a voice's hold, a note's start |
| (5 functions) | (`syslib/tables.c`, `syslib/display_list.c`, `sound/sequencer.c`, `sound/voices.c`) Library: a sound effect asked for, a drawing list finished, a sequence file opened, a voice let go |
| (9 functions) | (`syslib/display_list.c`, `sound/voices.c`, `sound/sequencer.c`) Library: the drawing hardware set up, voices let go or held by a mask, a sequence loaded, a note's pitch |
| (7 functions) | (`sound/voices.c`) Library: the voices kept up to date, notes let go and held, a voice taken, a note made ready |
| (4 functions) | (`syslib/display_list.c`, `sound/voices.c`, `syslib/tables.c`, `sound/sequencer.c`) Library: a drawing state switched, a sequence stopped, a record's sequence loaded |
| (10 functions) | (`libc/softfloat.c`, `syslib/draw2d.c`, `syslib/display_list.c`) Library: the leaves that work with floating point |
| (2 functions) | (`syslib/system.c`, `syslib/sas.c`) Library: the system's font opened, the sound core's voices made neutral |
| (7 functions) | (`syslib/display_list.c`, `sound/voices.c`, `syslib/sas.c`) Library: drawing states enabled and disabled, the viewport, the sound core's start |
| (1 functions) | (`sound/engine.c`) Library: the sound's loader callback |
| (9 functions) | (`syslib/draw2d_draws.c`, `syslib/callbacks.c`, `syslib/display_list.c`, `syslib/sas.c`) Library: records of the frame's list drawn, the fade, the screen and its background, music requests |
| (6 functions) | (`syslib/display_list.c`, `sound/sequencer.c`, `save/dialog.c`) Library: a drawing list handed over, the waits for drawing, the sequences made ready, the save dialog's step |
| (1 functions) | (`object/batch_save380.c`) The step of a save or load in progress, with what was read put in its place |
| (4 functions) | (`object/batch_save381.c`) The save screen's waits for the job, the card's check and its free space; all drawing waited for |
| (2 functions) | (`object/batch_save382.c`) The settings loaded at the start and saved by the game itself |
| (8 functions) | (`libc/softfloat.c`, `syslib/draw2d.c`) Library arithmetic: a float taken apart, a double put together, a float widened; the fade by it |
| (7 functions) | (`libc/softfloat.c`) Library arithmetic: a double taken apart, a whole number to a double and back |
| (5 functions) | (`libc/softfloat.c`) Library arithmetic: doubles divided, a double's sign turned |
| (8 functions) | (`libc/softfloat.c`) Library arithmetic: a float put together, a double narrowed |
| (1 functions) | (`object/batch_steps387.c`, now in `select/battle_display.c`) A marker set up by its kind, its places scaled |
| (3 functions) | (`object/batch_steps388.c`, now in `task/fade.c` and `object/effect_steps.c`) The marker's start and step, the frame's fade request |
| (2 functions) | (`syslib/sound_calls.c`, `syslib/system.c`) Library: the music stream's thread, a file read whole |
| (8 functions) | (`syslib/sas.c`, `sound/sequencer.c`, `syslib/sound_calls.c`) Library: the output channels reserved and let go, the sound system started, the music stream opened |
| (3 functions) | (`syslib/sound_calls.c`, `libc/string.c`) The game's sound started, the music stream's thread, a character read in the locale's encoding |
| (1 functions) | (`hud/status_display.c`) The fight's status display laid out |
| (4 functions) | (`task/program_start.c`) The module's entry, the heap's block asked of the system, the waits for the disc and the first load |
| (1 functions) | (`task/link_steps.c`) The link play's course picked |
| (3 functions) | (`object/batch_mixed395.c`, now in `syslib/heap.c` and `task/fight.c`) The heap's growing, two objects' starts that pick the link play's course |
| (3 functions) | (`syslib/display_list.c`) Library: a drawing list begun, the display set up at the start |
| (4 functions) | (`object/batch_frame397.c`) Each frame's drawing, the game's start, two of the link play's main loops |
| (2 functions) | (`libc/malloc.c`, `task/program_start.c`) Library: memory asked for, a routine noted for the program's end |
| (7 functions) | (`object/batch_train399.c`) Practice mode (no scenario runs it): numbers written as text and drawn, five checks of a fighter's settings |
| (2 functions) | (`object/batch_train400.c`) Practice mode (no scenario runs it): a fighter's numbers followed, the shortcut buttons turned into buttons |
| (1 functions) | (`object/batch_train401.c`) Practice mode (no scenario runs it): what a fighter set to act by itself does |
| (1 functions) | (`object/batch_train402.c`) Practice mode (no scenario runs it): the frame for a fighter, with recording and playing back |
| (2 functions) | (`object/batch_engine403.c`, now in `fighter/fighter_frame.c` (as it was)) The fighters' frame, a fight's frame that runs it |
| (2 functions) | (`object/batch_engine404.c`, now in `fighter/fighter_frame.c` (as it was)) The usual fight frame, a wait with a message that runs one |
| (7 functions) | (`libc/printf.c`) Library: sprintf, the choice of printing, the printing without floating point, output to a file |
| (4 functions) | (`syslib/sound_calls.c`, `syslib/system.c`) The music changed and read ahead, a module loaded from the disc |
| (7 functions) | (`object/batch_steps407.c`, now in `task/fight_screens.c` and `task/boot.c`) Seven steps that start music, the modules loaded at the start |
| (2 functions) | (`object/batch_steps408.c`, now in `network/menu.c` and `task/fight.c`) A fight's set-up, the link play's lobby set up |
| (2 functions) | (`object/batch_steps409.c`, now in `task/fight_round.c`) A pair's game started, a fight won |
| (2 functions) | (`network/lobby.c`) The lobby's list of players drawn (and its plain-name entry) |
| (2 functions) | (`task/fight_round.c`, `network/lobby.c`) The lobby's loop, a fight's step that sets it up |
| (5 functions) | (`hud/menu_pieces.c`) A menu screen's pieces: start, step and frame by kind |
| (2 functions) | (`sound/engine.c`) The queue of sound requests served |
| (5 functions) | (`syslib/display_list.c`) Library: the frame's text drawn, the screens swapped |
| (2 functions) | (`object/batch_steps415.c`, now in `task/fight_round.c`) A screen's wait for the player |
| (17 functions) | (`sound/voices.c`) Sound engine: a voice's settings set and read |
| (11 functions) | (`sound/voices.c`) Sound engine: a note started on a bank's program |
| (11 functions) | (`sound/voices.c`) Sound engine: a voice found for a new note |
| (1 functions) | (`sound/voices.c`) Sound engine: a voice given a new note's settings |
| (5 functions) | (`sound/sequencer.c`) Sound engine: a sequence's note on and pitch bend |
| (5 functions) | (`sound/sequencer.c`) Sound engine: a track's event read and carried out |
| (8 functions) | (`sound/sequencer.c`) Sound engine: the tick that plays sequences and moves voices |
| (3 functions) | (`sound/engine.c`) The sound's thread, memory for sound files |
| (2 functions) | (`object/batch_engine424.c`, now in `fighter/round_setup.c`) A round's set-up |
| (3 functions) | (`object/batch_mixed425.c`, now in `network/state.c` and `task/fight_screens.c`) A mode's start and first screen, the lobby's cursor pick |
| (1 functions) | (`network/lobby.c`) The lobby's pick screen |
| (8 functions) | (`task/program_start.c`) The main thread's start and the program's exit |
| (1 functions) | (`network/lobby.c`) The lobby's screen where a match is asked for and agreed |
| (2 functions) | (`task/link_steps.c`) The link game's screen before a fight |
| (3 functions) | (`network/lobby.c`) The game made ready once a link match is agreed |
| (6 functions) | (`object/batch_engine431.c`) What follows a fight, by the kind of game (with its step-goes-on entry) |
| (4 functions) | (`network/lobby.c`) The lobby's screens where the rules are set and shown |
| (5 functions) | (`libc/math.c`, `syslib/tables.c`) Library: a float to a float power, a voice's bend factor |
| (8 functions) | (`libc/math.c`) Library: a float's square root, a float scaled, one float's sign given to another |
| (9 functions) | (`libc/softfloat.c`) Doubles added, subtracted and rounded to a whole number |
| (11 functions) | (`libc/softfloat.c`) Library: doubles multiplied and compared |
| (569 functions) | (`object/batch_steps437.c`) Step dispatchers no scenario reaches: the handler for a step byte, half-word or signed byte from its table |
| (880 functions) | (`object/one_liners.c`) Character and object steps in 21 repeated shapes (a framed call, a field one up, a count, a step by a flag or sign, ...) |
| (594 functions) | (`object/batch_tails439.c`) Ends of routines and small character / object steps, by hand |
| (288 functions) | (`object/batch_tails440.c`) More small character and object steps, by hand |
| (167 functions) | (`object/small_routines.c`, 0.226.0) The smallest routines: fields set or read, routine ends, stops |
| (79 functions) | (`object/batch_shapes442.c`) Steps in nine more repeated shapes (a count at +82, a quiet round, tables of steps) |
| (223 functions) | (`object/batch_tails443.c`) Character and object steps, small searches, by hand |
| (164 functions) | (`object/batch_tails444.c`) More character and object steps, by hand |
| (188 functions) | (`object/batch_tails445.c`) Still more character and object steps, by hand |
| (192 functions) | (`object/batch_tails446.c`) And more character and object steps, by hand |
| (144 functions) | (`object/batch_tails447.c`) Yet more character and object steps, by hand |
| (92 functions) | (`object/batch_tails448.c`) Further character and object steps, by hand |
| (78 functions) | (`object/batch_tails449.c`) Longer character and object steps, by hand |
| (66 functions) | (`object/batch_tails450.c`) More longer character and object steps, by hand |
| (78 functions) | (`object/batch_tails451.c`) Still longer character and object steps no scenario reaches (land checks, waits on the round clock, slides to targets, blinks and shakes, routine ends) |
| (78 functions) | (`object/batch_tails452.c`) Still longer character and object steps no scenario reaches (landings, step tables, owner-driven steps, routine ends) |
| (72 functions) | (`object/batch_tails453.c`) Still longer character and object steps no scenario reaches (landings, owner-driven and round-flag steps, shakes and slides, routine ends) |
| (72 functions) | (`object/batch_tails454.c`) Still longer character and object steps no scenario reaches (start-of-move setups, owner-shown objects, landings, counters, routine ends) |
| (72 functions) | (`object/batch_tails455.c`) Still longer character and object steps no scenario reaches (landings, start-of-move setups, owner-chained objects, counters, routine ends) |
| (72 functions) | (`object/batch_tails456.c`) Still longer character and object steps no scenario reaches (landings, owner-shown and chained objects, counters and blinks, start-of-move setups) |
| (72 functions) | (`object/batch_tails457.c`) Still longer character and object steps no scenario reaches (start-of-move checks, step tables, slides and landings, menu and score ends) |
| (72 functions) | (`object/batch_tails458.c`) Longer character and object steps: landings, throw checks, spawns from owners, scripted hops (batch 458) |
| (72 functions) | (`object/batch_tails459.c`) Longer character and object steps: landings, dashes by table, spawns, script handlers, menu tails (batch 459) |
| (72 functions) | (`object/batch_tails460.c`) Longer character and object steps: throw starts, landings, menu row resets, flag checks, owner-linked objects (batch 460) |
| (72 functions) | (`object/batch_tails461.c`) Longer character and object steps: owner-riding objects, slot checks, counters, spawns with speed (batch 461) |
| (72 functions) | (`object/batch_tails462.c`) Longer character and object steps: throw starts by 194, landings, menu rows, sheet draws, owner-linked objects (batch 462) |
| (72 functions) | (`object/batch_tails463.c`) Longer character and object steps: dives and leaps by table, owner-step waits, menu inits, sine, flag clears (batch 463) |
| (72 functions) | (`object/batch_tails464.c`) Longer character steps: landings, leaps, shakes, palette loads, effect setups, menu and round helpers |
| (72 functions) | (`object/batch_tails465.c`) Longer character steps: leaps, landings, shakes, counters, spawns, effect setups, ADPCM and setup tails |
| (72 functions) | (`object/batch_tails466.c`) Longer character steps: shakes, arcs, throws, input tails, effect setups, spawns and round tails |
| (72 functions) | (`object/batch_tails467.c`) Longer character steps: holds, slides, effect setups, frame walks, palette loads and step tails |
| (72 functions) | (`object/batch_tails468.c`) Longer character steps: tries, leaps, landings, effect setups, menu tails, spawns and counters |
| (72 functions) | (`object/batch_tails469.c`) Longer character and object steps (batch 469): round tails, grab/landing bounces, trio key lookups, fades, specials and spawns |
| (72 functions) | (`object/batch_tails470.c`) Longer character and object steps (batch 470): specials with facing, landings and bounces, spawns, panels, text grid and script steps |
| (72 functions) | (`object/batch_tails471.c`) Longer character and object steps (batch 471): menu text tails, grab checks, specials with turns, holds, landings, glows and sprite lists |
| (72 functions) | (`object/batch_tails472.c`) Longer character and object steps (batch 472): bobs, owner placements, specials with facing, number text, mash counters, bank indexing and stage tails |
| (72 functions) | (`object/batch_tails473.c`) Longer character and object steps (batch 473): layer follows, menu cursors and texts, thrown and knockback steps, spawned children, intro phases and drop-ins |
| (72 functions) | (`object/batch_tails474.c`) Longer character and object steps (batch 474): throws and turns, knockbacks, CPU move picks, spawned children and sparks, menu windows and stun meter |
| (72 functions) | (`object/batch_tails475.c`) Longer character and object steps (batch 475): CPU picks and palettes, slides and hops, intro phases, spawned bursts and sparks, menus, record slots and pursuers |
| (72 functions) | (`object/batch_tails476.c`) Longer character and object steps (batch 476): select, versus and record screens, option and main menus, radar chart and gauge strip, tile map and grid cells, partner picks and round results |
| (72 functions) | (`object/batch_tails477.c`) Longer character and object steps (batch 477): grab and throw steps, CPU intros and move picks, select portraits and cursor panels, stats page, league standings and rankings, polygons and HUD texts |
| (13 functions) | (`object/batch_tails478.c`) Stats page lines, select portraits, league standings, versus round start, option rows, thrown pieces |
| (7 functions) | (`object/batch_tails479.c`) Grid cursor, corner counts, fighter palettes, background fliers, level gauges, training info and options |
| (78 functions) | (`object/batch_tails480.c`) Pause help box, training results, super gauges, system-call wrappers and small step wrappers |
| (90 functions) | (`object/batch_tails481.c`) Small step wrappers: state dispatchers, sound-then steps, system file reads |
| (82 functions) | (`object/batch_tails482.c`) Check-then steps, countdowns, screen frames, link thread stop, credits timers, state tables |
| (69 functions) | (`object/batch_tails483.c`) Move 0x2B/0x2F steps, palette loads, effect starts, slot checks, credits pages |
| (66 functions) | (`object/batch_tails484.c`) Move 0x2B/0x2F steps, stock checks, voice waits, worker thread stop, landing steps |
| (59 functions) | (`object/batch_tails485.c`) Fighter voices and drops, landings, jumps, owner hit checks, screen loop, link unlink |
| (40 functions) | (`object/batch_tails486.c`) Launch, landing and look steps, save screen loop, link message send, voice steps |
| (40 functions) | (`object/batch_tails487.c`) Save check state, push and bounce landings, range checks, effect frames, fighter look steps |
| (36 functions) | (`object/batch_tails488.c`) Out-of-play and timer steps, special moves while falling, stand steps, throw setups |
| (32 functions) | (`object/batch_tails489.c`) Game-side tails: out-by-76, sign-gone timers, until-count loops and menu steps |
| (35 functions) | (`object/batch_tails490.c`) Game-side tails: out-by-76/77 steps, until-count loops, launches and menu pages |
| (40 functions) | (`object/batch_tails491.c`) Game-side tails: until-count tables and steps, round-step switches, follow-parent, landings |
| (40 functions) | (`object/batch_tails492.c`) Game-side tails: fighter resets, grabs, landings, fades and until-step variants |
| (40 functions) | (`object/batch_tails493.c`) Game-side tails: fades, voice slots, fighter resets, I/O result steps, slides |
| (40 functions) | (`object/batch_tails494.c`) Game-side tails: target ranges, menu and dialog tails, landings, state tables |
| (39 functions) | (`object/batch_tails495.c`) Game-side tails: I/O size steps, parent copies, round reset, landings, until-waits |
| (35 functions) | (`object/batch_tails496.c`) Game-side tails: sink steps, fighter colours, slot lists, dashes, land-or-effects |
| (32 functions) | (`object/batch_tails497.c`) Game-side tails: step cycles, menu bit tails, text maps, I/O checks, partner checks |
| (29 functions) | (`object/batch_tails498.c`) Game-side tails: dialog loops, three-side setups, slot releases, near-owner counts |
| (25 functions) | (`object/batch_tails499.c`) Game-side tails: fades, side picks, hit steps, mode-pick tails, throws |
| (26 functions) | (`object/batch_tails500.c`) Game-side tails: hit counts, hops, turn-and-reset, landings, timers, holds, menu cursors |
| (18 functions) | (`object/batch_tails501.c`) Game-side tails: scroll loops, round starts, kind setups, side steps, air steps, spawns |
| (16 functions) | (`object/batch_tails502.c`) Game-side tails: side waits, drifts, parent follows, panel inits, hops, pushes, child setups, blinks |
| (15 functions) | (`object/batch_tails503.c`) Game-side tails: load waits, side flags, round screens, colour pulses, page steps, parent floors |
| (16 functions) | (`object/batch_tails504.c`) Game-side tails: guard resets, part inits, timed text, side orders, hit steps, entrances, step handlers |
| (17 functions) | (`object/batch_tails505.c`) Game-side tails: scene draws, side waits, turn-and-reset, owner follows, move picks, launches, throws |
| (17 functions) | (`object/batch_tails506.c`) Game-side tails: score entries, side confirms, bounces, grabs, dashes, knock-backs, turn-and-reset |
| (16 functions) | (`object/batch_tails507.c`) Game-side tails: scaled lines, mode ends, panel inits, air attacks, launches, landings, move checks |
| (13 functions) | (`object/batch_tails508.c`) Game-side tails: confirm toggles, selection steps, blinks, sparks, rebounds, entries, throws, air attacks |
| (13 functions) | (`object/batch_tails509.c`) Game-side tails: buffer loads, slot picks, menu cursors, side records, knock-aways, homing, orbits, commands |
| (14 functions) | (`object/batch_tails510.c`) Game-side tails: screen slot releases, option and choice screens, menu returns, text resets, strikes, camera follows |
| (13 functions) | (`object/batch_tails511.c`) Game-side tails: score panels, option pages, panel pulses, partners, launches, combo steps, trails, hop rows |
| (10 functions) | (`object/batch_tails512.c`) Game-side tails: side slots, debug dumps, yes/no screens, entries, level picks, landings, leaps, command checks |
| (5 functions) | (`object/batch_tails513.c`) landing dust, step moves, approach, round reset, side select reset |
| (7 functions) | (`object/batch_tails514.c`) ui item start, menu rows, mark hit, fall land, guard cycle, twin copies |
| (8 functions) | (`object/batch_tails515.c`) page intro, row pick, row table scroll, idle moves, child follow, colour row, unique slots, land recover |
| (6 functions) | (`object/batch_tails516.c`) jump arc, best slot, child drop, drift cue, cursor wrap, record copy |
| (11 functions) | (`object/batch_tails517.c`) row pair bias (and its slot search entry), cell glow, grab hold, turn pose, throw drop, child launch, best slot b, hop land |
| (6 functions) | (`object/batch_tails518.c`) three-row menu, side confirm, team marks, record erase, stat points, grab shake |
| (6 functions) | (`object/batch_tails519.c`) child shot, slide kick, dizzy mash, move kind ready, sprite quad, round result |
| (6 functions) | (`object/batch_tails520.c`) round sides, demo restart, ranking entry, stat edit start, name labels, hop arc |
| (6 functions) | (`object/batch_tails521.c`) leap grab, walk turn, yes/no menu, round wins, record list, sides from records |
| (4 functions) | (`object/batch_tails522.c`) leap kick, catch throw, special input checks, result screen |
| (4 functions) | (`object/batch_tails523.c`) stat editor draw, record save, stat cursor buy, hold effect |
| (2 functions) | (`object/batch_tails524.c`) bounce spark, get up pick |
| (3 functions) | (`object/batch_tails525.c`) record select setup, record info, record card |
| (2 functions) | (`object/batch_tails526.c`) training settings page, record list line |
| (2 functions) | (`object/batch_tails527.c`) team card, team ranking |
| (3 functions) | (`object/batch_tails528.c`) ranking reveal (and its landing cue entry), grid cursor |
| (2 functions) | (`object/batch_tails529.c`) round row setup, training main page |
| (8 functions) | (`object/batch_tails530.c`) menu and round-start tails (grid menu, three-row menu, round start) |
| (12 functions) | (`object/batch_tails529.c`) training main page tails |
| (83 functions) | (`object/batch_tails532.c`) small library tails and stubs (display-list commands and context, sound / sequence call ends, malloc, mbtowc) |
| (16 functions) | (`object/batch_tails533.c`) display-list commands (list memory and jumps, draw buffer, colour / stencil tests, masks, material, bone matrix), a channel clear and a pitch step |
| (12 functions) | (`object/batch_tails534.c`) tails of decompiled moves and library calls (three in a row, move 13 setup, get-up pick, drift and hop steps, malloc) |
| (5 functions) | (`object/batch_tails526.c`) training settings page and demo round restart tails (entered in batch_tails526.c / batch_tails520.c) |
| (31 functions) | (`object/batch_tails536.c`) record draw tails (texture bind), single-call wrappers and small library tails |
| (25 functions) | (`object/batch_tails537.c`) small wrappers (a routine then 0x08876678 / 0x08876744, step-on calls) and library calls (list state bit, channel word, sequence calls) |
| (30 functions) | (`object/batch_tails538.c`) step pickers by a flag, countdowns, wrappers and the sequence slot fields |
| (29 functions) | (`object/batch_tails539.c`) flag and countdown steps, step-on actions, pad checks, channel take, voice pairs and sequence slot fields |
| (91 functions) | (`object/batch_tails540.c`) fighter step routines (the +82 landing timers, hit actions, flag steps, child set-ups, effect set-ups), the channel and sequence slot fields, voices stop |
| (40 functions) | (`object/batch_tails541.c`) the checked voice / sequence library calls, step pickers, channel rest tails, list calls |
| (29 functions) | (`object/batch_tails542.c`) move starts, hit actions, limit checks, the io open's arguments, draw state set, channel steps |
| (24 functions) | (`object/batch_tails543.c`) landing timers, floor and turn steps, menu leave fade, channel played length / twin take, voice tables reset, pitch search, sequence track word |
| (22 functions) | (`object/batch_tails544.c`) file open state, menu next page, part limit and wait steps, hit actions, channel take check, voice start, sprintf |
| (20 functions) | (`object/batch_tails545.c`) throw check, effect set-ups and launches, hit launches, part limits, direction turn, channel step pair |
| (20 functions) | (`object/batch_tails546.c`) round state actions, grab checks, thrown start, check chains, count steps, falls, channel ring copy |
| (16 functions) | (`object/batch_tails547.c`) thrown starts, check chains, step 0/1 hit actions, part limits, channel stop, pitch octave search |
| (16 functions) | (`object/batch_tails548.c`) round row start, effect sway, ending screen start, camera hand-over, thrown starts, hit launches, knock-backs, channel scaled range, channels stop |
| (14 functions) | (`object/batch_tails549.c`) round side call, record slots store, move check chains, thrown starts, held pair step, draw buffer keep, list light |
| (12 functions) | (`object/batch_tails550.c`) file state next, effect launch wait, hop steps, move checks, held pair land, list light / 0x0E commands |
| (12 functions) | (`object/batch_tails551.c`) effect sway / launch turn, step hit actions, cycle step, move checks, thrown start by kind, rise ease, child frame offset, side enter, sequence slot release |
| (10 functions) | (`object/batch_tails552.c`) yes / no prompt, title object start, ending scene steps, step hit actions, slide steps, landing checks, round-flag checks, checked sequence release |
| (10 functions) | (`object/batch_tails553.c`) title object start, special pick, timer steps, thrown start by kind, braking slide, grab start, flag / check chain, hit turn, count shrink, bezier patch |
| (10 functions) | (`object/batch_tails554.c`) mode end release, hex text, three-row cursor, check chains, air hit bounce, throw hand-offs, bezier call, spline surface |
| (8 functions) | (`object/batch_tails555.c`) palette rows copy, check chains, launch steps, fall landing, special-move starts, spline call |
| (11 functions) | (`object/batch_tails556.c`) versus round result, ending scene steps, jump attack steps, timer hit, object begin, draw array n, copy image, sprite draw tail |
| (13 functions) | (`object/batch_tails557.c`) Slide-in, five-step move, guard choice, three jump attacks, object set memory size, list wrappers, sprite draw by kind, channel levels |
| (8 functions) | (`object/batch_tails558.c`) ADPCM encode step and block decode, move event bits, followers of a parent, thrown object, inline vertex strip, sprite draw tail |
| (5 functions) | (`object/batch_tails559.c`) Ending scene steps, inline sprite and strip by kind, voice block decode step, buffered write |
| (6 functions) | (`object/batch_tails560.c`) Sprite draw by flags and rect, empty buffered write, entry list release, turn set-up, timed effect cycle |
| (4 functions) | (`object/batch_tails561.c`) Turn start, 1P throw grab, +77 event moves, spark pair timer |
| (3 functions) | (`object/batch_tails562.c`) Effect landing drop, spark pair until, number digit grouping |
| (2 functions) | (`object/batch_tails563.c`) Hit reaction pick, guard crush recovery |
| (4 functions) | (`object/batch_tails564.c`) Special-input check chains (two fighters, one moved from batch 560), throw follow-up, round menu step |
| (2 functions) | (`object/batch_tails565.c`) Continue prompt, locale set |
| (2 functions) | (`object/batch_tails566.c`) Team turn set-up, memory card load steps |
| (6 functions) | (`object/batch_tails567.c`) Global setlocale, scene continue / prompt steps, game-over prompt and close, gallery page select |
| (2 functions) | (`object/batch_tails568.c`) Voice next ADPCM block, floor |
| (2 functions) | (`object/batch_tails569.c`) Round frame (clock and end), round results start |
| (1 functions) | (`object/batch_tails570.c`) Hit reaction pick with the crouch launch |
| (1 functions) | (`object/batch_tails571.c`) Memory card save menu |
| (1 functions) | (`object/batch_tails572.c`) Options screen with five entries |
| (1 functions) | (`object/batch_tails573.c`) GE matrix upload |
| (1 functions) | (`object/batch_tails574.c`) Team line-up screen set-up |
| (1 functions) | (`object/batch_tails575.c`) Team order screen |
| (3 functions) | (`object/batch_tails576.c`) Three-player colour select (and its second-order entry), matrix upload wrapper |
| (19 functions) | (`object/batch_tails577.c`) Boot branch pieces, loop and scale steps, list-context wrappers, image draw alpha variants, voice state query |
| (11 functions) | (`object/batch_tails578.c`) Sound library guarded entries, boot thread count, main loop entry, small screen and list wrappers, checked channel call |
| (5 functions) | (`object/batch_tails579.c`) Load-and-continue tails, ring push with callback, guarded sound call, sequence slot call |
| (5 functions) | (`object/batch_tails580.c`) Load and fade tail, light mask loop start, debug print begin and glyph loop, busy sequence mask |
| (4 functions) | (`object/batch_tails581.c`) Load step screen, ending state 9, display-list call and return |
| (3 functions) | (`object/batch_tails582.c`) Load step with fade, summoned helper start, voice volume step |
| (13 functions) | (`object/batch_tails583.c`) Text cell loop entries, load wait test, light / glyph / voice stop loops, display-list stall pieces |
| (4 functions) | (`object/batch_tails584.c`) Throw check pieces, channel set-up checks, voice sample fill loop |
| (4 functions) | (`object/batch_tails585.c`) Move check motion, throw check last part, hit-box walk, recovery timer |
| (14 functions) | (`object/batch_tails586.c`) System call wrappers: std handles, vblank wait, font shutdown, event flags, GE queue / break / continue, audio channel mode |
| (8 functions) | (`object/batch_tails587.c`) Boot descriptor handling, game exit, SAS pause and sustain wrappers |
| (8 functions) | (`object/batch_tails588.c`) Read descriptor handle, save data dialog starts, system callback removal, list system shutdown, audio volume / panned output, SAS mix |
| (5 functions) | (`object/batch_tails589.c`) Save data load, display list wait and enqueue, sound thread start and stop |
| (3 functions) | (`object/batch_tails590.c`) Sound thread pass, whole-file read, archive open and first read |
| (2 functions) | (`object/batch_tails591.c`) Whole-file load, sound bank load |
| (7 functions) | (`object/batch_tails592.c`) GE float commands and light words, mode screen handler, throw hold step, helper follow, libc exit handlers |
| (4 functions) | (`object/batch_tails593.c`) GE viewport x, light parameters and colours, fog |
| (5 functions) | (`object/batch_tails594.c`) Text cells put, load start wait, round end by mode, ending scene next, voice sound start |
| (4 functions) | (`object/batch_tails595.c`) Channel set-up, round start and its side-placing entry, load prompt answer |
| (4 functions) | (`object/batch_tails596.c`) Sound thread loop, volume mix step, push carry, sequence slot loop |
| (4 functions) | (`object/batch_tails597.c`) Sequence volume and pan set (with their voice-loop entries) |
| (4 functions) | (`object/batch_tails598.c`) Sequence expression and velocity scale (with their voice-loop entries) |
| (4 functions) | (`object/batch_tails599.c`) File read rest loop, continue prompt second page, SAS slot update loop, debug print colour formats |
| (3 functions) | (`object/batch_tails600.c`) Boot task loop, the game frame loop's two entries |
| (2 functions) | (`object/batch_tails601.c`) Summoned piece start, third fighter's hit reaction |
| (3 functions) | (`object/batch_tails602.c`) ADPCM block encoder (both entries, one moved from batch 601), 2P crouch hit reaction |
| (5 functions) | (`object/batch_tails603.c`) Sound bank release (both entries, loop moved from batch 595), voice mixer first and next voice (first moved from batch 602), volume ramp sample pair |
| (3 functions) | (`object/batch_tails604.c`) Demo, timed and results screen step machines |
| (2 functions) | (`object/batch_tails605.c`) Winners and ranking screen step machines |
| (1 functions) | (`object/batch_tails606.c`) Volume ramp step |
| (1 functions) | (`object/batch_tails608.c`) Voice stream block fetch |
| (1 functions) | (`object/batch_tails609.c`) Sound frame voice update (voice lists moved on, mixer set-up) |
| (2 functions) | (`object/batch_tails610.c`) Order screen (columns, own / cursor boxes) and its rows and cursor |
| (1 functions) | (`object/batch_tails611.c`) Tournament bracket draw (lines, growth, team names) |
| (1 functions) | (`object/batch_tails613.c`) Fighter record panel (title, number, record counts as digits) |
| (1 functions) | (`object/batch_tails614.c`) The second fighter record panel |
| (5 functions) | (`object/batch_tails615.c`) C library fmod (fdlibm) and its four ilogb loop entries |
| (1 functions) | (`object/batch_tails616.c`) C library log (fdlibm) through the soft-float calls |
| (1 functions) | (`object/batch_tails617.c`) C library log10 (fdlibm) |
| (1 functions) | (`object/batch_tails618.c`) C library printf double conversion |
| (2 functions) | (`object/batch_tails619.c`) Link vs and vs result screen step machines (jump-table steps) |
| (1 functions) | (`object/batch_tails620.c`) Boot logo scene step (jump-table steps, float animation) |
| (1 functions) | (`object/batch_tails621.c`) Boot logo scene set-up (display, files, models, objects) |
| (1 functions) | (`object/batch_tails622.c`) Option screen boxes (set-up by kind, record text, rows, choice flash, message box) |
| (1 functions) | (`object/batch_tails623.c`) Summoned piece look from the cursors (jump-table cases) |
| (1 functions) | (`object/batch_tails624.c`) Menu cursor gem draw (screen-space polygons) |
| (1 functions) | (`object/batch_tails625.c`) Records screen (modes, pages, eight-digit records) |
| (3 functions) | (`object/batch_tails626.c`) Time records screen (and its two mode entries) |
| (3 functions) | (`object/batch_tails629.c`) Save result wait, Yes / No question, NETWORK entry (were extension hooks; now wrapped) |
| (4 functions) | (`object/batch_tails630.c`) Player joins, player presses Start, input records, battle setup (were extension hooks; now wrapped) |
| (3 functions) | (`object/batch_tails631.c`) Select display task, list menu cursor, fighter new presses (were extension hooks; now wrapped) |
| (1 functions) | (`object/batch_tails632.c`) the pause BUTTON CONFIG green bar, wrapped (exsetting.c keeps it on our rows) |
| (1 functions) | (`object/batch_tails633.c`) a fighter's pad turned into game bits once a frame, wrapped (playercfg.c adds L2 / R2 and pad hand-offs) |
| (2 functions) | (`object/batch_tails634.c`) a mode cleared and an entry's ISM-Pluses, wrapped (cheats_unlocks.c runs them with its forced bits off) |
| (3 functions) | (`object/batch_tails635.c`) the text pass (96 text slots drawn glyph by glyph) with its two loop entries, wrapped (selectscreen.c draws after it) |
| (1 functions) | (`object/batch_tails636.c`) the other text pass (one layer's text slots drawn as sprites), wrapped: the last hook (selectscreen.c draws after it) |
| (1 functions) | (`libc/printf.c`) 0x089F5F94, an unreached instruction in vfiprintf (t7 to the frame, then the octal digits): vfiprintf is now a run from an entry |
| (1 functions) | (`loader/pac.c`) 0x08808910, an unreached instruction in pac_load's sound case: pac_load can resume there from the PSP code's registers |
| (2 functions) | (`object/batch_tails639.c`) the full vfprintf (floating point e f g E G, written through 0x089F3E94), register for register, with its unreached octal entry |
| (2 functions) | (`object/survival_ranking.c`) the SURVIVAL MODE RANKING screen (four pages of two lists: wins, times, points, names), the program's largest function, as lists drawn by shared row functions; with its unreached entry 0x088C4158 |
| (286 step dispatchers) | (0.166.0, `object/steps_fighters.c`) the step dispatchers the fighter scenarios reach, most of them characters' own move steps: run_step by a step byte (+3 - +7, +128, ...), half-word or signed byte (+194, +236, ...), and run_step_with (the owner +88 to the handler); one line each, matched to the translations' shape |

**The other dispatcher shapes** (0.62.0, `step.h`): 96 run the step and then one or two fixed routines on the
object (0x08821424; or 0x088219B0 then 0x088215C4, the animation and the drawing; s0 holds the object):
26 decompiled. 32 hand the handler the object's owner (the pointer at + 88) as its second argument: 11
decompiled.

## The loader

Decompiled in `src/core/loader/` (format: [PAC_FORMAT.md](PAC_FORMAT.md)).

| Address | What |
|---|---|
| 0x088075F8 | queue a load: name into the ring of 16 (names 0x08E86E20, 36 bytes each; next slot u8 0x08E76084); hangs if the slot is busy |
| 0x08807F18 / 0x08808010 | open data/<name> into a FileHandle (the first wakes the drive on 0x80210001; the second, the loader thread's, does not) |
| 0x088080D8 / 0x08808144 | read / close |
| 0x08808188 | path: sprintf "disc0:/PSP_GAME/USRDIR/usa/data/%s" (0x08A03740) |
| 0x08808424 | pac_load(n): archive n of the name table 0x08A03140, entry by entry to its destination |
| 0x0880775C / 0x0880777C | the loader thread: once a frame, one step of the first waiting request, by its state (`async.c`) |
| 0x08A03798 | the loader thread's state table: 0 open 0x08807810, 1 header done 0x08807894, 2 entry start 0x08808ED4, 3 chunk done 0x088094B8, 4 sound 0x08807988, 5 wait 0x08807A30, 6 finish 0x08807A80, 7 read header 0x08807C18, 8 retry open 0x08807DAC, 9 retry read 0x08807E7C; sound callback 0x08807A38 |
| 0x08E87060 / 0x08E76064 / 0x08E76030 | loader thread: current request / texture staging buffer / sound handle |
| 0x08E76088 | 16 LoadRequests, 216 bytes each (`loader.h`) |
| 0x08E87080 / 0x08E76E20 | archive header buffer (2 KB) / read buffer (32 KB) |
| 0x08A03788 | a file is open |
| 0x08E87940 + *0x08E87880 | the fighter heap: where fighter data goes, and how much is used |

Destination tables (by entry kind): textures 0x08A05530 (pages of 12-byte slots), palettes 0x08A0577C,
text 0x08A05834, 0x00020000 0x08A0584C, data 0x08A055DC, 0x01000000 0x08A0562C, 0x02000000
0x08A056D4, 0x08000000 0x08A05824, voice banks 0x08A0558C, fighter data 0x08E75AD8 / 0x092D9D40 /
0x092D9E00.

## Stages and the camera

See [STAGES.md](STAGES.md): stage numbers and names, the select screen's choice (0x08E759D1) and its
table (0x08A2B3E6), the stage being fought on (0x092E1228), the layers (0x092E8800, 0xA0 each; the
fighters' layer 0x092E88A0, limits 256 / 640 set at 0x0881ED74), the camera update (0x0881E1B4 and
0x0881E49C / 0x0881E4E4 clamping at +68 / +70).

### The background tile drawers (decompiled: src/core/stage/tiles.c)

A stage layer is a grid of square tiles from a tile map that wraps, one textured quad each (the quad
list 0x08B014DC: corners 0x08B014EC, texels 0x08B0150C; drawn by 0x089E1618 with the depth from
0x0880A3C4's table 0x08A03B10). A map word: bit 31 a tile to draw, bits 28-29 its flip, bit 30 the
blend, bits 8-15 the palette (0x089E0EA4), bits 0-7 its 16-texel cell.

| Address | What |
|---|---|
| 0x0881AB28 | 32-pixel tiles, 13 x 9 (WIDE NATIVE: 17 columns from 2 tiles left). a0 the layer (+3 kind: 5 a 16-wide map wrapping at 0xD00, 0xDA / 0xEE animated (+60 countdown of 6, +131 frame of 11), else 32 wide; +18 / +98 the scroll; +122 the depth column), a1 the map. Works out the grid record on its stack and draws it |
| 0x0881B268 | 16-pixel tiles, 25 columns (WIDE NATIVE: 31 from 3 tiles left) by the record's +62 rows. a0 a record in game memory, laid out as 0x0881AB28's (kind 0x85 animated by layer 0's record 0x092E8800 (+60 countdown, +131 frame) and the table 0x08A08AD8; 0x90 strips at +72 onwards) |
| 0x0881B7C8 | the third drawer (`tiles.c`, 0.99.0): 32-pixel tiles from a map 24 wide, wrapping down every 64 rows, the horizontal scroll wrapped into 0 - 767; called only by 0x0881A2C8 (from the ending task 0x089DE0E8's steps 0x089DE2C0 / 0x089DE390, when 0x0952F950 + 304 is set and the mode word at + 308 is 2); `arcade_ending_full` reaches it. WIDE NATIVE (0.120.0): no longer mirrored; an ending's scenes are cut at the 4:3 sides or drawn 1.25 times larger (`task/ending.c`, `extensions/scaled_endings.c`) |
| 0x0881A2C8 | the ending's layers (`task/ending.c`, 0.120.0): the quad list's descriptor and grey, then the fight's three layer records 0x092E8800 / 88A0 / 8940 (each turned on, +7, the first frame) drawn while their camera layer 0x0951F950 + 0 / 0x98 / 0x130 is set, by the ending's kind 0x09358BE0 + 308 (0: the picture 0x08819498, the sky 0x0881C0C8 + 0x0881A8E0, 0x0881AB28; 1: 0x08819300, 0x0881A8E0, 0x0881AB28; 2: 0x08819300, 0x0881A8E0, 0x0881B7C8), maps from 0x08A07918 (12 bytes by kind) |
| 0x089DE2C0 / 0x089DE390 | the ending task's steps (`task/ending.c`, 0.120.0): the step (frame count +6, script 0x089DF82C, its requests 0x089DF624, places 0x089DE444, timed 0x089DE7C0 / 0x089DE8A4, the object lists, camera layers 0x089DE52C, the layers 0x0881A2C8; a button moves the task on), and a draw-only step until GAME + 93 clears; the object is 0x09358BE0 |
| 0x089DE444 / 0x089DE4B4 / 0x089DE7C0 | the ending's layer places from its records +0xAA / +0xBC / +0xCE (18 bytes) into the camera layers; the timed fade-out object (+50, 0x180 x 0x30), 0x0887C708 (+54) and sound 0xB4 (+56) |

Paused (0x08E75969) or either fight flag 0x092E1237 / 0x092E124D stops their animation.

### The camera's frame (decompiled: src/core/stage/camera_frame.c)

| Address | What |
|---|---|
| 0x0881D1A8 | once a frame from 0x0881DF10: unless paused (GAME + 89, BATTLE + 15, GAME + 145) the fighters' layer 0x0881D244, the lean 0x0881D348, layer 0 0x0881D960, layer 2 0x0881DC6C, 0x0881EE84, 0x08819BBC; always the background 0x08819CFC |
| 0x0881ECA4 | places a camera layer at (x, y) by its mode +2 (0 layer 0, 1 the fighters' layer with limits 0x10 / 0x100 / 0x280, 2 layer 2); alignment masks 0x08A09468 |
| 0x0881D244 / 0x0881E1B4 | the fighters' layer: placed at (0x1C0, 0) the first frame, then follows the fighters (0x0881E320, 0x0881E538); +16 / +96 of layer 1 from +34 / +38 (BISON: +60 counts the sky's ripple) |
| 0x0881D348 | the screen's lean (0x092E5F78): +130 / +132 heights from 0x08A09268, frames 0x08A092BC by stage (0xFFFF none); each frame +28 = (layer 1's +32 less its +8) / +128, +112 = +28 × (+132 less +130) (SAGAT + 16 × +28, VEGA + 8 ×) |
| 0x0881D960 / 0x0881DC6C | layers 0 and 2: start from 0x08A08FC8, follow at rates 0x08A09118 (by stage, s16 x4) through 0x0881E058 / 0x0881E148; own drifts: ROLENTO and BATTLE1 - 4 layer 0, GUILE layer 2 (+80); ZANGIEF layer 2's 4 frames; layer 0's +155 off on VEGA / DHALSIM, layer 2's on for KEN, CHARLIE, SAGAT |
| 0x0881E0D8 | CHUN-LI's layer 2 and VEGA's layer 0: the fighters' layer's travel less the lean × rate |
| 0x0881D4D8 / 0x0881D588 / 0x0881D5F4 (0x0881D6EC, steps 0x08A093B0: 0x0881D768 ...) / 0x0881D8A8 | GEN's figure (0x08A0938E, random), VEGA's falling cage (sound 0x37), GUILE's train, KARIN 1's boat (0x08A093F8) |

### The stage's setup and animators (decompiled: src/core/stage/setup.c, animators.c)

| Address | What |
|---|---|
| 0x08819A20 | the stage's setup: 0x08815818, then 0x08A08A14[stage] (23 stages): palette animators (0x08823074: +8 script of {frames, +3, list, step}, +12 lists of {slot, source \| 0x80 last}, +16 source 0x092EEA00, +20 step) started by 0x0881F1FC, map animators (0x088230B4: +1 tile size, +8 / +10 x / y, +12 12-byte entries {+2, +3, map 0x08A08ABC[n], columns, rows, words}, +16 step) written by 0x08819A68, and palette slots 0xA3 - 0xC3 (0x089E1234) |
| 0x0881EEF4 / 0x0881EF38 / 0x0881EFB4 / 0x0881F01C / 0x0881F060 / 0x0881F0D0 / 0x0881F114 / 0x0881F148 | palette animators' steps: plain; held until 1 in 128; rotating slots 0xA3 + (0x0881F5D4, table 0x08A09480); random waits (0x0881F48C); BISON's (also the fighters' layer's frame); ZANGIEF's by layer 2's frame (0x0881F308); pairs (0x0881F3E4); HONDA's from the round's start, rewriting the map animator 0x095177C8 |
| 0x08819C2C / 0x08819C74 | map animators' steps: every +2 frames; KEN's crowd facing the nearer fighter within 48 px |
| 0x0881F6A0 / 0x0881F794 | the fighters' palettes for the layout (BATTLE + 56): 0x092D9E00[character] + colour × 160 (or × 256 for character 0x29), through 0x0880AEA8 |
| 0x0881CE4C / 0x0881CEF4 | the select / VS screens' backdrop: layers 1 / 2 set to fixed places, palette slots 0xE0 - 0xE5 and two from 0x08A08D08 |

### The stage's background and floor (decompiled: src/core/stage/background.c, floor.c)

| Address | What |
|---|---|
| 0x08819CFC | the background, once a frame (skipped while BATTLE + 23): sets the quad list's descriptor and its colour from the brightness 0x08E75C44, then draws by layer 1's +123 bits: layer 1 (2), the stage's own routine 0x088192C0 with layer 1 (8), layer 0 (1), layer 2 (4). The layer's kind (+3) picks the drawer; the first time (+7 = 0) it sets the kind from the stage (layer 0 + 0x70, 1 + 0xA0, 2 + 0xD0) instead. Layer 1: 0xAA / 0xBE 0x0881C0C8, 0xB5 / 0xC0 0x0881A8E0 (maps + 0x2400 / + 0x3400), else 0x0881BD28 (+ 0x2000). Layer 0: 0x7A / 0x8E 0x08819498, 0x90 0x0881C354, +155 set 0x0881A8E0, else 0x0881AB28. Layer 2: 0xE5 / 0xF0 0x0881AB28 (+ 0x4400 / + 0x5400), +155 0x0881A8E0, else 0x0881AB28 (+ 0x4000). Maps at 0x092E8A00 |
| 0x0881A8E0 | a 16-pixel layer 64 tiles wide: builds 0x0881B268's record (kind 0x85: 16 rows of 0x90 words; else 32 of 0x40); scrolls with the fighters' layer when +2 = 1 |
| 0x0881BD28 | layer 1's default 16-pixel drawer; kinds 0xA0 (RYU) / 0xA4 (CHUN-LI) draw the rows above a line (0x8F / 0xEF less the scroll and 0x40 / 0x70) lagging by the shake's +28 (× 8, or × the height difference + 2), then the rest with the fighters' layer: 0x0881B268 twice |
| 0x0881C354 | GUILE's layer 0: strips 16 words wide, 0xD0 a row, picked per 256 pixels of +18 by the table 0x08A08BDD; 0x0881B268's kind 0x90 |
| 0x08819498 | BISON's layer 0, a picture: one quad, layer rows 0x60 - 0xB0, x 0x200 - 0x300 less the fighters' layer's travel, palette 6, v 0 / 0x50 swapping every 8 frames (+60, +131) |
| 0x0881C0C8 | BISON's layer 1, the rippling sky: 3 columns of 256 × 160 one-pixel slices nudged by the wave table 0x08A08ADC (s8, 0x7F ends it) from +62; palette 7, then 8 after 256 rows |
| 0x0881C5A8 | the floor band (22 stages' own routine): 4 quads of 64 texels / 256 pixels from the layer's scroll, leaning with the shake (+28, +130 / +132); texture 0x08B0155C + frame |
| 0x088196DC / 0x0881C82C | CHARLIE's and the BISON stages' own routines: a band of their own (palette 1; palettes 4 + frame / 2 and the frame), then 0x0881C5A8 |

Draw depths, measured on every stage in the fight: layers 5, 9 and 13 (table 0x08A03B10 row 1), the floor 13; sprites (fighters, stage objects, HUD) take theirs from 0x08AE03B8 by their +24 (2, 4, ... 16, 17), the fighters 16. The 2D library keeps each frame's draws in submission order and sends them by depth 0 - 23 (0x089E4408), so equal depths keep their order: stage objects in sprite layer 0 (+9) at depth 16 are queued after the fighters and are the only stage art in front of them (STAGES.md lists them).

### The stage's objects (decompiled: src/core/stage/objects.c)

The pieces of a stage that move or animate but are not tile layers (Ryu's straw and rocks, Ken's crowd,
Guile's helicopter, Bison's storm and leaves...) are objects of pool 5 (0x09514B70, 16 objects of 0xC0,
`object_make_16`), run by lists.c's second list through the kind table 0x08A101F0 and drawn as sprites
(queue D, 0x0880C308). `python tools/stage_objects.py` lists every stage's records.

| Address | What |
|---|---|
| 0x0884AE40 | makes the stage's objects (from the fight's set-up and the screens that show a stage): one per 16-byte record of 0x08A143D8[stage] until the record with bit 7 of its first byte. A record: +0 kind (bits 0-6) and last (bit 7), +1 type, +2 layer (+9), +3 (+78), +4 camera (+14), +5 (+11), +6 / +8 x / y, +10 (+26), +12 (+24), +14 depth (+38). Then +164 = 0 on stages 0x06 / 0x09 / 0x18, else 1; +86 / +148 = 15 / 0 on 0x02, 06 - 09, 10, 14, 17, 18, 20, 22, 24, 29, else 4 / 7. BATTLE1 - 4 have none |
| 0x08A101F0 | u32[85]: the stage objects' routines by kind (+2); 0x0884B034 (kind 0) ... 0x0885498C (84). Their animation tables are by kind, picked by type (+3): 0x08A144A0 (kinds 0 - 2), 0x08A146A0 (3, 4) ... |
| kinds | The shapes most share (objects.c): *follow* (animated; drawn near the screen when +96 = 16 x +78 gives a margin; moves back with the fighters' layer at +100's rate in sixteenths, or fixed rates of 14 / 15 / 10, gated by +14 = 0 or +26 != 0), *plain*, *pause at the line* (step at +7: stops animating for a frame each time the fighters' layer crosses x +132), *swap at the line* (two looks in a block at +96: the record's and a fixed one, taken while the layer is past x +132), plus about thirty of their own: GUILE's helicopter (0x08852790, its steps by +5 0x0885303C), the things crossing its sky (0x08852B70, sent by 0x08852900 through 0x08852DB0), its three jumping pieces (0x08853500); BISON's storm (0x0884D3D4 / 0x088521D4) and falling leaves (0x0884D5F8 / 0x088523F8); BALROG's pacing figure (0x08850424) and the pieces it throws (0x08850084), its bobbing one (0x0885027C); FEI LONG's crowd that reacts to the fighters' +112 (0x088538A0); HONDA's figure that changes sides with the camera (0x08851004); KARIN's crossing car (0x08851EBC); and more |
| 0x08821044 | an object moved: x / y (+16 / +20) by their speeds (+96 / +100), the speeds by +104 / +108 (`object/motion.c`) |
