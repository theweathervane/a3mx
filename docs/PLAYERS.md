# Who plays which fighter

How a second or third pad gets into a game, mode by mode. Code: `src/extensions/hooks.c`
(`apply_local_players`, the select-screen join), `src/extensions/selectscreen.c` (JOIN / WAIT),
`src/extensions/playercfg.c` (whose buttons a fighter reads), `src/extensions/netplay.c` (network
modes).

## Who chose the mode (0.332.0)

Any pad, 1 to 8, can press Start, move the cursor and choose on the MODE MENU and its EX. MODE MENU page
(Dan, 9 Dec). The pad that chose the mode plays GAME OPTION's PLAYER SIDE (1P or 2P); the game's other
player slots go to the other pads, lowest number first, skipping that pad, and 2X DRAMATIC BATTLE's
fourth fighter to the next one. So with PLAYER SIDE 1P, pad 8 choosing Arcade plays 1P, pad 1 is 2P
(Start for a new challenger), pad 2 is 3P, and pad 3 the 2X fourth fighter. This holds until a mode is
chosen again. When pad 1 chooses, everything is as before. (Until 0.332.0 only pads 1 and 2 had the menu,
and pad 2 choosing played the side opposite PLAYER SIDE.) PRIORITY and joining with Start below work on
these slots as before; 1P - 4P PRIORITY are the fighter slots, not the pads, since only four fighters
are ever on screen. Each pad keeps its own buttons (P1 - P8 CONFIG,
[PLAYER_CONFIG.md](PLAYER_CONFIG.md)).

## In short

There are two separate ways a pad gets a fighter, and they don't depend on each other:

1. **Joining in (pressing Start).** Wherever a mode lets another player join, a plugged-in pad
   that presses Start becomes a **human player**, on its own side, exactly as a second player would
   on the PSP. This works **whatever EX. SETTING says**. Pads that don't press Start stay out, and
   the computer plays the fighters it would have played on a PSP.
2. **PRIORITY PLAYER (OPTION MODE > EX. SETTING).** This is only a way to **take over a fighter the
   computer would otherwise play**:
   - in modes where a pad *could* have joined but didn't (for example, it didn't press Start in
     Arcade, so the opponent is still the computer);
   - in modes where a pad *can't* join at all (World Tour, R.Dramatic Battle from the MODE MENU).

   A box a pad can join with Start on the select screen (every box in Free Battle, the partner in
   Survival Dramatic and Variable) is **never** taken over by PRIORITY: it stays the computer's until a
   pad presses Start, so Free Battle keeps its computer opponent with a second pad plugged in
   (issue #17).

With **1P / 2P / 3P PRIORITY all on COM** (the default), every mode plays as on a PSP, except that
pads 2 and 3 can still join wherever the mode allows it.

## EX. SETTING: PRIORITY and VIRTUAL PSPS (EX. GAME)

The PRIORITY rows say who has first claim on a fighter nobody started with or joined: the player on
that pad (PLAYER) or the computer (COM). Before 0.86.0 they were called JOIN-IN, with HUMAN / CPU;
`a3mx.cfg` still reads the old `p1_join_in=HUMAN` / `CPU` lines and writes `p1_priority=PLAYER` / `COM`.

| Row | Values (default first) | What it does |
|---|---|---|
| 1P PRIORITY | COM / PLAYER | Pad 1 (and the keyboard) takes over a computer fighter when it **didn't** start the mode (player 2 started it) |
| 2P PRIORITY | COM / PLAYER | Pad 2 takes over a computer fighter when it didn't start or join |
| 3P PRIORITY | COM / PLAYER | Pad 3 takes over a computer fighter when it didn't join. In 2X DRAMATIC BATTLE only by pressing Start in a fight: it then plays the first enemy. In FREE BATTLE+ every pad that didn't join takes its own box's fighter the same way, by pressing Start in the fight |
| 4P PRIORITY | COM / PLAYER | 2X DRAMATIC BATTLE and FREE BATTLE+ only. 2X DRAMATIC BATTLE: pad 4 presses Start in a fight to play the second enemy (the fourth fighter), with P4 CONFIG's buttons. Its Start pauses (titled 4P PAUSE) and pad 4 has the pause menu; its BUTTON CONFIG there is P4 CONFIG. FREE BATTLE+: pad 4 joins on the select screen like the others, or takes its box's fighter with Start in the fight |
| VIRTUAL PSPS | ON / OFF | The network modes: ON, NETWORK finds pads 2 and 3 (or the computer) as other PSPs on its wireless link, all on this PC; OFF leaves the network stubbed, as if no other PSP were found. Called COUCH CO-OP before 0.127.0 (`a3mx.cfg`: `virtual_psps`; the old `couch_coop` line is no longer read) |

A pad set to PLAYER that isn't plugged in changes nothing: the computer keeps the fighter. DEFAULT puts
the four PRIORITY rows back to COM and VIRTUAL PSPS to ON.

These rows are on EX. SETTING's first page, EX. GAME, after BOOT TO MODE MENU, MODE MENU SHORTCUT and
SHARED ENTRY POOL. The pages after it are EX. MODES and EX. DISPLAY; with **Cheats and Unlocks** (part of
Extra menus, always on) EX. UNLOCKS, EX. FIGHTERS 1 - 4, EX. WORLD TOUR and EX. EDIT MODE; and EX. ANTHOLOGY
last. L / R turn the page anywhere, and left / right on DEFAULT or EXIT; DEFAULT puts back only the page
on screen. Under the rows, a line or two says what the row under the cursor does.

When VIRTUAL PSPS is OFF, the MODE MENU's NETWORK tile is grey and can't be chosen (the network is a
stub then, and going in crashed the game).

## Cheats and Unlocks

EX. SETTING's EX. UNLOCKS, EX. FIGHTERS 1 - 4, EX. WORLD TOUR and EX. EDIT MODE pages.

In `a3mx.cfg` they are `[cheats and unlocks]`; every row is kept there.

**EX. UNLOCKS, the unlocks.** Every character is on the select screen from the start in MAX; these are the
rest. ON: unlocked now. OFF: as your save earned it. A forced unlock is never written into your save, so
OFF always goes back to what you really earned. All ON by default.

| Row | What it unlocks | Earned in the game by |
|---|---|---|
| SHIN AKUMA | SELECT held when choosing Akuma | beating Arcade |
| FINAL M.BISON | SELECT held when choosing M. Bison (Arcade, VS, Final Battle and two more) | beating Arcade |
| EX BALROG | SELECT held when choosing Balrog | beating Arcade |
| SHIN AKUMA BATTLE | L + R held when choosing FINAL BATTLE: Shin Akuma | beating Arcade |
| BATTLE VARIANTS | L + R held when choosing DRAMATIC, VARIABLE or R.DRAMATIC BATTLE | 100 wins in VS 100 KUMITE |
| EDIT MODE POINTS | 9999 points in EDIT MODE | the points add up from modes cleared (Survival's kinds, World Tour, Kumite, the variants ...) |
| ISM-PLUS | all 26 ISM-Pluses in EDIT MODE | the mode rewards |

(The first four are one flag in the game's save; the game is told to bar the ones that are OFF.)

**EX. FIGHTERS 1 - 4, the fighters** (one page a fighter from 0.312.0; two pages of two before). 1P and 2P are the fighters on the 1P and 2P sides, whoever plays them
(in Arcade 2P is the computer's fighter). In the fights of two against one (DRAMATIC, R.DRAMATIC and its
other versions, Free Battle's DRAMATIC and R.DRAMATIC, and World Tour's matches laid out the same way) 1P
and 2P are the first fighter on each side and 3P is the pair's second: 1P against a computer pair, 2P is
the pair's first fighter and 3P its partner; in Dramatic Battle 2P is the boss and 3P the partner. Every
other mode (VARIABLE, Survival, the team modes) keeps the game's fighter slots: 1P, 2P, 3P in order. 4P is 2X DRAMATIC BATTLE's and FREE BATTLE+'s fourth fighter
(the enemy pair's second; in FREE BATTLE+ the rows go by the fighters, 1P and 2P the starter's pair and 3P and 4P the other, whichever pads play them); the game's own modes have none, so there it does nothing. They act while a round is on, in every mode but the network battles, and never in
the attract mode's demos.

| Row | Values (default first) | What it does |
|---|---|---|
| 1P - 4P HEALTH | NORMAL, INFINITE, HALF, NONE | INFINITE back to full every frame; HALF never above half the round's full health; NONE never above 1, so one hit knocks out |
| 1P - 4P GUARD | NORMAL, INFINITE, HALF, NONE, OFF | the guard gauge: never damaged; at least half damaged; NONE one short of a crush, so the next guarded hit crushes; OFF no guard gauge at all, as before Alpha 3: never damaged (so no guard crush) and not drawn (1P's and 2P's gauge and GUARD label on the HUD are replaced by the plain ISM-coloured background bar CLASSIC fighters have) |
| 1P - 4P SUPER | NORMAL, INFINITE, LV1, LV2, LV3, NONE | the super gauge: full; held at that level; empty |
| 1P - 4P MASH DEFENSE | NORMAL, OFF | the game's damage reduction ([GitHub issue 16](https://github.com/theweathervane/a3mx/issues/16)). NORMAL, as the game has it: a person pressing any button as a hit lands, while the attacker isn't, takes less from it (half on a combo's first hit, down to a 32nd later on) and less stun, and flashes red. OFF: that fighter takes the hit in full, with no red flash. The computer never gets the cut, and Training's own DAMAGE REDUCTION setting still works as the game has it. `p1_mash` - `p4_mash` in `a3mx.cfg` |

**EX. WORLD TOUR and EX. EDIT MODE** (one page, EX. EXP, before 0.309.0). The two pages have the same
rows: EX. WORLD TOUR's act on the World Tour character, EX. EDIT MODE's on the character EDIT MODE is making.

| Row | Values (default first) | What it does |
|---|---|---|
| FINAL M.BISON | ON, OFF | ON: SELECT held on M. Bison when making a character makes a Final Bison, who plays by the boss's rules. Greyed and OFF while the Final Bison unlock is off (EX. UNLOCKS > FINAL M.BISON OFF and Arcade not cleared). OFF by default before 0.311.0 |
| EXP | NORMAL, MAX | EX. WORLD TOUR: the character's experience at its most (9,999,999), Lv 32 and every STATUS value at its limit; SAVE the World Tour data to keep it. EX. EDIT MODE: experience at its most and Lv 32 (its STATUS is still EDIT MODE's, set with its points) |
| X- / A- / V-ISM EXP | NORMAL, MAX | that ISM's experience at its most and its level at 32 (MASTER) |
| EXTRA ISM EXP | NORMAL, MAX | a Final Bison's or an S-ISM D's EXP full and Lv 32 (MASTER). BOSS EXP before 0.311.0 (`wt_boss_exp` / `edit_boss_exp` in `a3mx.cfg`) |

## GAME OPTION: PLAYER SIDE (page 2/2)

The side a single player fights from, 1P or 2P (`player_side` in a3mx.cfg). Its description says it
(FIGHT FROM THE 1P OR 2P SIDE.) and, on the second line, which numbers the EX. FIGHTERS cheat rows give
the fighters for that value. In the fights of two against one (DRAMATIC, R.DRAMATIC, Free Battle's
DRAMATIC and R.DRAMATIC, World Tour's pair matches) those rows follow the side
([the fighter rows](#cheats-and-unlocks)):

- **1P SIDE**: you are 1P, the other side's first fighter 2P, the pair's second 3P (Dramatic: 1P + 3P
  vs 2P; R.Dramatic: 1P vs 2P + 3P). Description: CHEATS: YOU 1P, CPU 2P, PAIR 3P.
- **2P SIDE**: you are 2P, the other side's first fighter 1P, the pair's second 3P (Dramatic: 1P vs
  2P + 3P; R.Dramatic: 1P + 3P vs 2P). Description: CHEATS: YOU 2P, CPU 1P, PAIR 3P.

(ITALIANO: COMBATTI DAL LATO 1P O 2P. / TRUCCHI: TU 1P, CPU 2P, SOCIO 3P, and TU 2P, CPU 1P for 2P SIDE.)

On the 2P SIDE the pads go by side too: your pad (and the keyboard) plays 2P, the next pad plugged in
is 1P's and the one after that 3P's. A box says JOIN only when a pad that could press Start for it is
plugged in; alone on the 2P SIDE (one pad, or the keyboard) no box says JOIN, as on the 1P SIDE
(before 0.295.7 the 1P box said JOIN in Dramatic and Variable Battle, Survival's Dramatic and Variable
and every Free Battle kind, as the keyboard was counted as a second player).

## Mode by mode

"Starter" is whoever chose the mode on the MODE MENU. "First free pad" and "second free pad" are the
pads that neither started nor joined, in order (P1 started: pads 2 then 3; P2 started: pads 1 then 3).
Pad numbers are the players' (1P, 2P, 3P): on GAME OPTION's PLAYER SIDE 2P SIDE, pad 1 is the second pad plugged in.

Rows marked **(not checked)** come from reading the code, not from a scripted run. Phase 10 of the
roadmap checks them.

| PSP mode | What the original PSP mode does | Join in with Start (pad plugged in) | With PRIORITY PLAYER |
|---|---|---|---|
| **Arcade** | One player against the Arcade ladder; every opponent is the computer | **Yes**, in a fight: HERE COMES A NEW CHALLENGER. Both humans keep the character they chose (the PSP's challenger path had been cut and took the ladder's) | The opponent goes to the first free pad, for a player who didn't press Start |
| **World Tour** | One player travels the map, fighting computer opponents and levelling up their ISM | **No** | The opponent goes to the first free pad |
| **Survival:** Arcade, Original, Boss, Infinity | One player against a run of computer opponents on one health bar | Not offered by the project (not checked whether the game's own challenger path is reachable) | The opponent goes to the first free pad |
| **Survival:** Dramatic | You and a partner against computer opponents; the starter picks every box, the partner is the computer | **Yes**, on the select screen: the partner's box says JOIN; the first other pad to press Start picks the partner and plays it (the box says WAIT until its turn) | Partner: no change (it joins with Start); opponent to the second free pad |
| **Survival:** Variable | A tag team (you and a partner) against computer opponents; the starter picks every box | **Yes**, on the select screen: JOIN / WAIT on the 2P box; the first other pad to press Start picks and plays the partner | Partner: no change (it joins with Start); next opponent to the second free pad |
| **Survival:** R.Dramatic | One player against two computer opponents at once | **No** | The two opponents go to the free pads, in order |
| **Dramatic Battle** | You and a computer partner against a boss | **Yes**, player 2, on the select screen (an empty box says JOIN). Its box says WAIT until the starter has chosen, then player 2 picks the partner on pad 2 and plays it; the cursors take turns as on the PSP | Partner to the first free pad, boss to the second |
| **R.Dramatic Battle** | One player against two computer opponents at once | **No**. Another pad's Start pauses the fight instead (the game would otherwise have made it the opponent) | The two opponents go to the free pads, in order |
| **2X Dramatic Battle** (EX. MODE MENU, EX. SETTING > EX. MODES > EXTRA MODES) | New: you and a partner against an enemy pair on R.DRAMATIC's ladder (the L+R set's last two rows, one boss twice, are M.Bison and Vega, then Shin Akuma and Evil Ryu; 0.337.1); the computer plays the pair | **Yes**, player 2, on the select screen, as in Dramatic Battle. In a fight, pad 3 (3P PRIORITY PLAYER) and pad 4 (4P PRIORITY PLAYER) press Start to take the first and second enemy | Only by Start in a fight, as in the previous column |
| **Free Battle+:** 2X Dramatic Battle (EX. MODE MENU, EX. SETTING > EX. MODES > EXTRA MODES) | New: one match of two against two for up to four pads, on 2X DRAMATIC BATTLE's rules and HEALTH BARS setting. The select screen has four boxes: two under SIDE 1P and two under SIDE 2P (4P's square is yellow) | **Yes**, every pad, on SIDE SELECT, the see-through panel the select screen opens with: the squares are seats, filled in the order pads join: whoever started the mode (any of pads 1 - 8) has 1P, the next pad to press Start, whichever it is, 2P, and so on; a free square says JOIN while there are plugged-in pads left to join, else COM, and a taken one shows its pad's bubble. Start joins; a square in the middle says GO!; left and right move it to SIDE 1P or SIDE 2P (two a side at most), Cross locks it (OK), Circle unlocks it. When every pad that joined has locked, everyone chooses their characters at once. A box nobody joined is the computer's: its character is chosen by the person on its side, or by the starter if there is none. A pad that missed SIDE SELECT can still join with Start while its box says JOIN | A pad that didn't join takes the next free seat's fighter by pressing Start in the fight |
| **2XVARIABLE BATTLE** (EX. MODE MENU, EX. SETTING > EX. MODES > EXTRA MODES; 0.336.0) | New: VARIABLE BATTLE's ladder (both sets: plain and L+R), where every opponent brings a fixed partner, the boss stages their own and none twice in a run before stage 10 (Ryu and Ken, Guy and Maki, Dan and Sakura...; one table in `src/extensions/twovar.c`). The computer pair tags in and out as yours does; the VS screen shows all four. FREE BATTLE+ has it too (its second tile): one match on FREE BATTLE+'s select screen, any pads on either side; each side is nobody (the computer plays both), two people (a fighter each) or one person, whose box's TAG row (shown over every side's ISM: who plays the partner) is then a choice, made right before its ISM (up and down, an attack button): PLAYER (they play whichever of the pair is on the stage with their own pad) or COM (the computer plays their partner, tags by its own rule, and the tag buttons call the person back in) (0.337.1) | **Yes**, player 2, on the select screen, as in Variable Battle: pad 1 plays the first fighter and pad 2 the partner. Alone, the controls are exactly Variable's | Partner to the first free pad, as in Variable Battle |
| **ARCADE MODE+** (EX. MODE MENU, EX. SETTING > EX. MODES > EXTRA MODES; 0.338.0) | New: ARCADE's ladder at 12 stages: two extra random opponents on stages 5 and 10, the rival on 6, the second boss on 11 and the final boss on 12, each fight exactly as the ARCADE fight it copies. Scores go to `arcade_plus_scores.txt` beside the saves, not the ranking. FREE BATTLE+ has it too (its first tile, the game's own FREE BATTLE arcade entry under the title FREE BATTLE MODE+) | As in Arcade: it is the same game mode (not tried separately) | As in Arcade |
| **Variable Battle** | A tag team (you and a computer partner) against computer opponents | **Yes**, player 2, on the select screen, as in Dramatic Battle (JOIN, then WAIT, then picks the partner on pad 2) | Partner to the first free pad, next opponent to the second |
| **VS 100 Kumite** | One player against 100 computer opponents | Not offered by the project (not checked) | The opponent goes to the first free pad |
| **Final Battle** | One player against the final boss | Not offered by the project (not checked) | The opponent goes to the first free pad |
| **Free Battle:** Arcade | A single match; the starter picks both fighters, the opponent is the computer | **Yes**, on the select screen: the opponent's box says JOIN; the first other pad to press Start picks and plays the opponent | **No change**: the opponent stays the computer's until a pad presses Start |
| **Free Battle:** Team | Team against team; the starter picks both teams, the opponent team is the computer | **Yes**, on the select screen: the opponent's team-size icons say JOIN; the first other pad to press Start picks the team size and characters and plays them | **No change**: the computer's until a pad presses Start |
| **Free Battle:** Variable | Tag team against an opponent; the starter picks every box | **Yes**, on the select screen: the partner's box (pad 1 or 2) and the ENEMY box (pad 3) say JOIN | **No change**: the boxes are the computer's until a pad presses Start |
| **Free Battle:** Dramatic | You and a partner against an opponent; the starter picks every box | **Yes**, on the select screen: the partner's box (pad 1 or 2) and the ENEMY box (pad 3) say JOIN | **No change**: the boxes are the computer's until a pad presses Start |
| **Free Battle:** R.Dramatic | One player against two opponents; the starter picks every box | **Yes**, on the select screen: the opponents' boxes say JOIN; pad 3 takes the 3P box, pad 1 or 2 the other | **No change**: the boxes are the computer's until a pad presses Start |
| **Training** | One player and a training dummy, which TRAINING's own options control | **No** | **No change**: the dummy stays TRAINING's |
| **Edit, Entry** | Menus (Edit has a test fight against the computer) | No (not checked) | Edit's test fight: the opponent goes to the first free pad (not checked) |
| **Option, Score Ranking** | Menus | n/a | n/a |
| **Network:** VS / TEAM / VARIABLE BATTLE | Two PSPs over the wireless link | VIRTUAL PSPS ON: played on this PC; pad 2 is PLAYER2, or the computer (CPU2) if no pad 2 is plugged in. OFF: the game finds no wireless network | Not used |
| **Network:** DRAMATIC BATTLE | Three PSPs: two players against one | VIRTUAL PSPS ON: pads 2 and 3 are PLAYER2 and PLAYER3, CPU2 / CPU3 when not plugged in; player 1 is always the host. OFF: no network | Not used |
| **Network:** LEAGUE, TOURNAMENT | Several PSPs in a league or a bracket | VIRTUAL PSPS ON: as DRAMATIC BATTLE (players 2 and 3). OFF: no network | Not used |

Network modes are emulated on one PC for now: the other PSPs are virtual players in the same program
(`vpeer.c`, `hle_net.c`). After a match the CONTINUE / SELECT / EXIT menu belongs to player 1 (the
host), as it did on the PSP. Real online play is phase 12 of the roadmap.

### Examples

- P1 starts Arcade, pad 2 is plugged in, PRIORITY all COM: the opponents are the computer until pad 2
  presses Start, then pad 2 is the challenger.
- P1 starts Arcade, 2P PRIORITY PLAYER: pad 2 plays every opponent without pressing Start.
- P2 starts Arcade, 1P PLAYER: pad 1 plays the opponent.
- P2 starts Arcade, PRIORITY all COM, pads 1 and 3 plugged in: whichever presses Start in a fight comes in
  as the challenger and plays the computer's side; pad 2's own Start pauses (0.335.0; before, their Start paused).
- P1 starts R.Dramatic Battle, 2P and 3P PLAYER: pads 2 and 3 play the two opponents.
- P2 starts R.Dramatic Battle, 1P COM, 3P PLAYER: of the two opponents, the first is the computer and
  the second is pad 3.
- P1 starts Dramatic Battle, pad 2 presses Start on the select screen, 3P PLAYER: pad 2 picks and plays
  the partner, pad 3 plays the boss.
- P1 starts Dramatic Battle, 2P COM, 3P PLAYER, nobody presses Start: the partner is the computer, the
  boss is pad 3.

## The rule, exactly

`apply_local_players` (hooks.c) runs every frame, offline only:

1. A player who started the mode or joined with Start plays their own fighter, on the side the game
   gives them. The game records players present at 0x08E75910 + 0x35; the select screens of Survival
   Dramatic / Variable and Free Battle keep no record of a second player, so hooks.c keeps its own
   (`join_to`), cleared whenever a mode is chosen on the MODE MENU.
2. Every other fighter, in the game's order, goes to the next free pad.
3. That pad plays it if its PRIORITY is PLAYER and the pad is plugged in (pad 1 always counts as plugged in:
   it has the keyboard), and the fighter's box can't be joined with Start (`joinable_box`: every Free
   Battle box, Survival Dramatic / Variable's partner). Otherwise the fighter stays the computer's; a
   joinable box still uses its pad up, so the fighters after it get the same pads as before.

If a pad that step 3 gave a fighter then joins with Start (Arcade's select screen, say), the fighter
is simply its player's from then on: the computer flag the game's join cleared stays clear (issue #17;
scenario `arcade_join_select`).

Start joins only on a select screen that allows it, or through the game's own joins (Arcade's
new challenger, Dramatic and Variable Battle's 0x0883465C). Start during a fight is the pause.

A side can have more fighters than players (R.Dramatic Battle's two opponents and Dramatic Battle's
boss all say player 1). A fighter given to another pad gets that pad's player number at +2, so it reads
that pad's slot and button config. It gets its own number back when the pad lets it go.

## What else the project changes (whatever PRIORITY says)

- Pads 2 and 3 feed the game's player 2 and 3 controller slots (the PSP had one pad), so a second pad
  can press Start to join wherever the game lets player 2 join.
- A player who joins late on a select screen can move their cursor (the PSP never had a second player
  there), except in Dramatic and Variable Battle, where the cursors take turns.
- Survival, Free Battle and Dramatic Battle: a human partner or Free Battle opponent picks their own
  character, with JOIN / WAIT boxes (on the PSP the starter picked every box).
- L2 / R2 are extra buttons ([PLAYER_CONFIG.md](PLAYER_CONFIG.md)); Start keeps pausing, from the pad of
  whoever plays the fighter.

## The check: unchanged with PRIORITY on COM

23 scripted runs, one per mode and sub-mode (pad 1 boots, chooses the mode, then presses Cross every 100
frames), give every fighter the same player number and computer flag as the game without the player
rules, and the same screen. With all three PRIORITY on PLAYER, the same runs give the non-starting fighters
to pads 2 and 3 in order, as the table says, and leave Training's dummy alone.

Not covered yet:
- what happens after a match where a pad played an opponent (results, continue, the next fight);
- modes reached through a menu choice other than the first;
- which modes the game's own in-fight challenger reaches (the "not checked" rows above);
- plugging a pad in or pulling it out mid-mode.
