# The ISMs: what each one is, and where its rules live

One page for every ISM the game and its extensions know: Alpha 3's own X-, A- and V-ISM, the I-ISM an
EDIT / World Tour character shows, and Hyper Street Fighter Alpha's four S-ISMs. It says what a fighter's
ISM changes in the fight, what is only how the HUD looks, and what a World Tour / EDIT MODE character adds
on top. For how Hyper works and what is on its disc, see [HYPER_ALPHA.md](HYPER_ALPHA.md); for the
Anthology options, [ANTHOLOGY_EXTENSION.md](ANTHOLOGY_EXTENSION.md).

## The fighter's fields

| Field | What it holds |
|---|---|
| +386 | The ISM it plays: -1 X, 0 A, 1 V. Every gameplay rule below reads this |
| +371 | The round's rule set: the ISM, or 2 for the bosses' mode (Final Bison, S-ISM A) |
| +366 | The super meter, 0 - 144 (s16), the same field for every ISM |
| +784 | The player's World Tour / EDIT record (0x354 bytes), when one is in use |
| +792 | Flags from the record's ISM PLUS skills (record +28) |
| +796 - +802 | Rates from the record's STATUS EDIT (attack, SC attack, defence, stamina) |
| +804 - +808 | The record's GAUGE stat as counts, one counter per ISM (below) |

## Alpha 3's ISMs

| ISM | Gauge | Rules (the game's own code, by +386) |
|---|---|---|
| X-ISM | One level, a super at 144 | No air block; meter from hits half as fast again (`meter.c`, `meter_gain`) |
| A-ISM | Three levels of 48 | Every super at levels 1 - 3, Alpha counters |
| V-ISM | One bar, custom combo from half (72) | Custom combos (`hit.c`) |

## I-ISM is a look, not a rule set

A fighter playing a World Tour or EDIT MODE character (a record in use at +784) shows **I-ISM**: on the VS
screen, in the select box, and as the I-ISM gauge in the fight. The HUD's layout (0x0888DB10,
`status_display.c`) picks each side's gauge style from +386 and switches it to style 3 (the I-ISM sheets:
one bar, CHARGE / MAX, I-ISM Lv) when +784 is in use, keeping the real style aside. Nothing in the fight
reads that style: a V-ISM-based EDIT character still plays V-ISM's gauge.

What a record does change, set up each round (0x08865540, `fighter_frame.c`), in ARCADE, TRAINING and
mode 6, and for a player's fighter in the other modes:

- **STATUS EDIT:** ATTACK, SC ATTACK, DEFENSE and STAMINA become rates (half the stat plus 75, ten more
  with ISM PLUS flag 0x8000), which the damage formula uses (`state.c`).
- **GAUGE:** a count for every 10 points (one more with flag 0x8000), shared between three counters by the
  table at 0x08A190E8 (0x088598F0). Each counter only works for one ISM:
  - +804, X-ISM: a special move gives more meter (`meter.c`, `meter_by_distance`).
  - +806, A-ISM: landing a hit gives more meter, by its rate / 32 (`hit.c`, `hit_meter_award`).
  - +808, V-ISM: a custom combo costs less than 72 (`hit.c`).
- **ISM PLUS:** the skills are flags (+792). For example 0x10000000 on an X-ISM base starts the round
  with a full gauge and stops normal meter gains until its own condition is met (+812).

## The S-ISMs (EX. ANTHOLOGY > S-ISM SELECT)

Hyper's names by colour: green C, blue B, pink D, red A. Their fight rules are in
`src/extensions/anthology_rules.c` (the detail is in [HYPER_ALPHA.md](HYPER_ALPHA.md), "The S-ISM rules
in the fight").

| S-ISM | Plays as (+386) | Gauge | Rules |
|---|---|---|---|
| A (red) | A-ISM | Three segments (A-ISM's levels of 48), drawn as Hyper's one bar | The bosses' mode (+371 2) |
| B (blue) | X-ISM | One full bar: a super only when it is full | Super cancels, parry |
| C (green) | A-ISM | Three segments, as A | Chains, push block, guard-cancel Alpha counter |
| D (pink) | X-ISM, CLASSICAL | None, ever: no meter, no supers | Champion Edition's fighters only |

## S-ISM characters in World Tour and EDIT MODE

A World Tour or EDIT MODE character can be made as an S-ISM, as in Hyper's own World Tour (the
maintainer, 2026-12-08). `src/extensions/wt_boss.c` keeps each World Tour slot's kind (a3mx.dat
`[a3mx wt_variants]`: 0 normal, 1 Final Bison, 2 S-ISM C, 3 S-ISM B, 4 S-ISM A, 5 S-ISM D).

- **The panel decides the S-ISM:** an S-ISM character levels on one of World Tour's ISM panels: S-ISM A on
  X-ISM's, C on A-ISM's, B on V-ISM's. Moving it to another panel on SET UP changes its S-ISM.
- **S-ISM D follows the BOSS rules:** one plate (S-D), its own EXP table (1.05 x A-ISM's, as Final Bison),
  the pink background, the ISM cursor locked. It stays on A-ISM's panel.
- **What shows:** the S-ISM's name in the results texts, S-A / S-B / S-C / S-D on the map and results
  headers, the S icon on its cards (`assets/extensions/saves/tag_sism.png`), the S-ISM wipe with S-ISM
  PRESENTATION on. Like any World Tour character it shows I-ISM on the VS screen.
- **Gauge in World Tour:** S-ISM A, B and C show the game's I-ISM gauge; S-ISM D shows none.
- **As an ENTRY in the other modes:** an S-ISM or Final Bison entry has no style to choose (it is already
  one of the eight in the carousel): MODE SELECT is skipped, NORMAL, in both selects (ARCADE's and
  SURVIVAL / TRAINING's), as the game does for its own Final Bison.

### Where it is going

Once the S-ISM move lists are built, an S-ISM character behaves like Hyper's base S-ISM whether or not
it was made in EDIT MODE: B is one full bar, A and C three segments, D no bar. World Tour and EDIT MODE are
then about collecting ISM PLUSes on top (the maintainer, 2026-12-08). Still to decide: whether an S-ISM
character keeps the STATUS EDIT rates and the GAUGE stat as well, or only the ISM PLUS skills. Outside
World Tour an S-ISM entry still plays as its plain ISM for now.

## Code map

| File | What |
|---|---|
| `src/core/hud/status_display.c` | The HUD's gauge style by +386, style 3 (I-ISM) with a record |
| `src/core/fighter/fighter_frame.c` | The record's rates, GAUGE counts and ISM PLUS flags each round |
| `src/core/fighter/meter.c`, `hit.c` | The meter, and the per-ISM GAUGE bonuses |
| `src/extensions/anthology_rules.c` | The S-ISMs' fight rules |
| `src/extensions/anthology_select.c` | The S-ISM choices, the S-ISM gauge (Hyper's), the entry MODE skip |
| `src/extensions/wt_boss.c`, `wt_boss_view.c` | World Tour / EDIT MODE Final Bison and S-ISM characters |
| `src/extensions/i_ism_display.c` | The I-ISM and S-ISM wipes |
