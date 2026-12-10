# Classic Safari rework (Dec 10, Aidan)

Aidan, Dec 10: the Kanto (Fuchsia) Safari Zone should fit the theme of the original Safari Zone, not house
"invasive species from HOENN". The paid SAFARI LEVELS go: every area is open, and HMs gate a few pockets.
Johto's Safari gets the same treatment ("having things behind HMs is cleaner"). Steven leaves the Safari but
stays in Kanto (HnS's Silph Co., Vermilion and Sinjoh scenes need him).

## What HnS had
- **Fuchsia:** STEVEN's "DEVON SAFARI ZONE": four areas (BEACH, BRUSH, MOUNTAIN, CAVE) of Hoenn species,
  three paid upgrades (¥200,000 / ¥300,000 / ¥400,000, `VAR_KANTO_SAFARI_ZONE_PROGRESS` 1–4) that open them in
  turn (attendants with coord triggers), STEVEN gives the POKéBLOCK CASE, the EON TICKET (Kanto champion) and
  trades a BELDUM.
- **Johto gate:** WARDEN BAOBA's quest (`VAR_BAOBA_QUEST_STATE`): his old Fuchsia Safari was bought out, show him
  one "exotic" Pokémon from each Kanto area; each report pays exactly the next upgrade's price
  (`baobacheckmon`, `src/scrcmd.c`, checks Hoenn species per area).
- **Johto Safari:** six areas; two ENGINEERS (`FLAG_SAFARI_ZONE_WEST_EXPANSION`) block LOW_RIGHT from LOW_MID's
  east exit and TOP_RIGHT's south exit until Baoba's Route 27 call ("the SAFARI ZONE has expanded!").

## The new story
DEVON's lease on the Fuchsia Safari has ended and its HOENN exhibit has gone home (the real one is on
ROUTE 121). FUCHSIA reopened the Safari the old way, Kanto's own Pokémon in four open areas. BAOBA, who ran it
before he moved to Johto, is delighted rather than worried, and asks you to tell him how his old Safari is doing:
a Pokémon from each area, and a keepsake for each report.

## Kanto species (levels unchanged: BEACH 42–45, the rest 48)
Johto's Safari already has most of the classic roster, so overlap can't be avoided. Kanto's is set apart by the
Pokémon Johto's lacks (MAROWAK, LICKITUNG, RHYDON, SEADRA, SLOWBRO, MACHOKE, GOLBAT, GRAVELER) and by giving
each area its own character.

| Area | Grass | Surf | Fishing |
|---|---|---|---|
| BEACH | NIDORAN♀, NIDORAN♂, DODUO, EXEGGCUTE, NIDORINA, NIDORINO, VENONAT, PSYDUCK, DODRIO, EXEGGCUTE, CHANSEY (1 %), TAUROS (1 %) | TENTACOOL, SLOWPOKE, PSYDUCK, SLOWBRO, GOLDUCK | MAGIKARP, GOLDEEN / KRABBY / SEAKING, KINGLER, DRATINI |
| BRUSH | PARAS, VENONAT, EXEGGCUTE, PARASECT, VENOMOTH, SCYTHER, PINSIR, TANGELA, KANGASKHAN, LICKITUNG, CHANSEY (1 %), SCYTHER (1 %) | — | — |
| MOUNTAIN | RHYHORN, CUBONE, TAUROS, DODUO, NIDORINO, NIDORINA, MAROWAK, DODRIO, RHYDON, KANGASKHAN, CHANSEY (1 %), TAUROS (1 %) | PSYDUCK, POLIWAG, POLIWHIRL, GOLDEEN, SEAKING | MAGIKARP, GOLDEEN / POLIWAG / SEAKING, POLIWHIRL, DRATINI, DRAGONAIR |
| CAVE | GOLBAT, GRAVELER, CUBONE, ONIX, MACHOKE, MAROWAK, RHYHORN, RHYDON | SLOWPOKE, PSYDUCK, GOLDUCK, SLOWBRO, SEEL | MAGIKARP, GOLDEEN / HORSEA / SEADRA, GYARADOS, DRATINI, DRAGONAIR |

The KANGASKHAN baby (2.0 part 30a) and the TAUROS stampede (30b) stay: both are classic Safari Pokémon. Scenery
Pokémon on the four maps are swapped to species of their area.

## Hoenn species go home
Every Hoenn species that was in the Fuchsia Safari has a Hoenn source (`living_dex.py` checks it). BELDUM was wild
only here, so it gets slots 8–9 (8 %) of METEOR FALLS' STEVEN's CAVE by day and night, kept as BELDUM
(`"evolve": false` on the op in `wild_rules.json`), next to the Metagross fusion scene.

## Steven
- Out of the Safari. His object at the gate becomes the Safari's WARDEN (the Fuchsia staff who reopened it),
  who welcomes you once and hands over the POKéBLOCK CASE if you have none (HnS's Safari needs it).
- The EON TICKET moves to his house in MOSSDEEP: with his letter (which gives HM09) there's now a ticket "for a
  fellow champion" once you're Kanto champion. His Hoenn presence grows a little; a bigger Hoenn role is later.
- The BELDUM trade goes (`INGAME_TRADE_BELDUM` stays in the table, unused).

## Stages
- **Kanto:** the welcome sets `VAR_KANTO_SAFARI_ZONE_PROGRESS` to 4, so every coord trigger and attendant check
  passes; older saves at 1–3 are raised on the next entry. The upgrade man becomes an area guide, the attendants
  give tips. HnS's triggers stay in the map files (no edit needed).
- **Johto:** the ENGINEERS' flag is set at new game and on every gate visit, so they're gone; Baoba's Route 27 call
  is new text.

## HM pockets
You reach both Safaris with Cut, Surf, Strength and Rock Smash (Johto through CIANWOOD, Kanto after the Johto
League), so only WATERFALL (Johto) and the Kanto HMs-in-hand are real gates. Pockets hold the rarest spots. Mockups
come first (Aidan, Nov 28: show art before building it); this section gets the approved layout.
