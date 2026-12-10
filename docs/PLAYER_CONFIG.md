# PLAYER CONFIG

OPTION MODE > PLAYER CONFIG (the PSP's BUTTON CONFIG) sets what each button does in a fight, for each
player. It is a list (0.183.0; before, four tiles), under a first row of the eight pads' numbered
bubbles (0.335.0): those plugged in lit, the others dimmed. The cursor doesn't go to that row.

| Row | |
|---|---|
| CONTROLS (Cross) | the button pages, one a pad: P1 CONFIG to P8 CONFIG (P5 - P8 since 0.332.0). Whichever pad presses Cross (or START) here opens its own page (0.335.0) |
| PREVIEW (Cross) | a fight to play test them (below) |
| EXIT | saves and goes back to OPTION MODE, as Circle does |

On a CONTROLS page, move to a row with up / down and change it with left / right (or Cross, which steps
forward). L / R turn the page, and so do left / right on DEFAULT and EXIT; the page number is
bottom right (1/8 ...), with an arrow at each side, and the pad's numbered bubble is before the page's name. DEFAULT puts that pad back to the defaults; EXIT
or Circle goes back to PLAYER CONFIG and saves.

**PREVIEW** plays the preview fight of SCREEN SETTING > PREVIEW ([DISPLAY.md](DISPLAY.md)) with the pad
that pressed Cross (or START) on it, any of the eight: that pad plays at once, with its own P1 - P8 CONFIG
(L2 and R2 too), on GAME OPTION's PLAYER SIDE, against the computer, one random fight after another.
START pauses it with the game's pause menu, titled with that pad's number (3P PAUSE for pad 3, 0.335.0), its last row reading PLAYER CONFIG: BUTTON CONFIG there
edits that pad's buttons (kept when you leave), FILTER chooses a filter (with the filters on), and QUIT
GAME? YES on PLAYER CONFIG goes back to PLAYER CONFIG, on PREVIEW. SELECT + START still goes to the MODE
MENU.

All of it is kept in `configs/a3mx.cfg` ([SAVES.md](SAVES.md)), by name, so it can also be edited there.

## The buttons

| Row | Default | Keyboard (player 1) | Gamepad |
|---|---|---|---|
| Square | L PUNCH | A | West |
| Triangle | M PUNCH | S | North |
| L | H PUNCH | Q | Left shoulder |
| Cross | L KICK | Z | South |
| Circle | M KICK | X | East |
| R | H KICK | W | Right shoulder |
| SELECT | TAUNT | Backspace | Back |
| L2 | PPP | E | Left trigger |
| R2 | KKK | R | Right trigger |

A PSP has no L2 or R2; the project adds them. Attacks are shown as the game's pictures (L / M / H with a fist
or a foot, Taunt, PPP / KKK) and the longer ones by name, as on the original BUTTON CONFIG.

The BUTTON CONFIG in the pause menu has the same rows, L2 and R2 included, for the player who paused
(players 1 - 3); what is set there is kept and saved like P1 - P8 CONFIG.

**A pad's buttons go with the pad (0.332.0).** P1 CONFIG is pad 1's, P8 CONFIG pad 8's, whichever side
or player slot the pad plays: the pad that chose the mode on the MODE MENU plays GAME OPTION's PLAYER
SIDE with its own config, and the pause menu's BUTTON CONFIG edits the pausing pad's own P*n* CONFIG
([PLAYERS.md](PLAYERS.md)). Before 0.332.0 the game's slots kept their own configs, so pad 1 on PLAYER
SIDE 2P used P2 CONFIG.

## What a button can do

Each of the nine buttons can be given any of these 55 settings. Left / right step through them in this
order and wrap round at either end.

### Attacks

| Setting | What the button does |
|---|---|
| L PUNCH, M PUNCH, H PUNCH | light, medium or heavy punch |
| L KICK, M KICK, H KICK | light, medium or heavy kick |
| PPP | all three punches at once |
| KKK | all three kicks at once |
| PP | light and medium punch together |
| KK | light and medium kick together |
| LP + LK | light punch and light kick together |
| MP + MK | medium punch and medium kick together |
| HP + HK | heavy punch and heavy kick together |
| NO USE | nothing: the button is switched off |
| TAUNT | the character's taunt (the game calls it CHOUHATU) |

The pairs and triples are a short cut: one button press is the same as pressing those buttons together,
which makes the moves that need several buttons at once (Variable Combos, Alpha Counters, rolls and so on)
easier to do.

### Special moves on one button

| Setting | What the button does |
|---|---|
| SPECIAL1 L / M / H ... SPECIAL8 L / M / H | the character's special move 1 - 8, done with a light, medium or heavy attack (24 settings) |
| S.COMBO1 LV1 / LV2 / LV3 ... S.COMBO5 LV1 / LV2 / LV3 | the character's super combo 1 - 5 at level 1, 2 or 3 (15 settings) |
| VARIABLE 1 | the V-ISM Variable Combo |

These are the PSP version's one-button moves: the button does the whole move without the joystick
motion. The numbers follow each character's own list of moves (the game's tables at 0x08A1B3F8 and
0x08A1B4F4), so SPECIAL2 is a different move for Ryu than for Chun-Li; for Ryu, SPECIAL1 L is a light
Hadoken and S.COMBO1 LV1 a level 1 Shinku Hadoken. A number past the end of a character's list does
nothing (the game skips it). Super combos use the super meter as usual.

## The other three rows

| Row | Choices | |
|---|---|---|
| COMMAND | ARCADE, NORMAL (default), LONG | how the game reads joystick motions for special moves |
| TYPE | NORMAL, EASY (default) | the game's control type |
| RAPID | OFF (default), ON | ON: holding a button repeats it (rapid fire) |

The game gives no further description of COMMAND and TYPE. Our reading of them, not yet confirmed: ARCADE
reads motions as strictly as the arcade game; NORMAL and LONG give more time to finish a motion.

## How L2 and R2 work

L2 and R2 are buttons of their own: each does whatever it is set to, any of the 55 settings, whatever the
other buttons are set to. The game knows only the PSP's buttons, so for the moment the fighter's buttons
are read, L2 (or R2) takes the place of START, which has no attack (`src/runtime/playercfg.c`); START
itself still pauses.

Holding L2 and R2 together: L2 does its move, and R2 adds its attack only when that is one of the
basic attacks (L PUNCH to TAUNT), not a special or super combo.
