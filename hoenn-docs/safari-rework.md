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
| BEACH | NIDORAN♀, NIDORAN♂, DODUO, EXEGGCUTE, NIDORINA, NIDORINO, VENONAT, PSYDUCK, DODRIO, TAUROS, CHANSEY (1 %), TAUROS (1 %) | TENTACOOL, SLOWPOKE, PSYDUCK, SLOWBRO, GOLDUCK | MAGIKARP, GOLDEEN / KRABBY / SEAKING, KINGLER, DRATINI |
| BRUSH | PARAS, VENONAT, EXEGGCUTE, PARASECT, VENOMOTH, SCYTHER, PINSIR, TANGELA, KANGASKHAN, CHANSEY, CHANSEY (1 %), SCYTHER (1 %) | — | — |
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

## HM gates (Aidan approved the mockups Dec 10, "Build them as shown"; `hoenn-2.3/safari-rework/hm-gates-*.png`)
STRENGTH is out (boulders jam the straight corridors) and no Safari map has waterfall tiles, so the gates are CUT
trees and ROCK SMASH rocks (objects, each on its own `FLAG_TEMP_n`, since connected Safari maps share temp flags
until a warp). Spots were picked by a min-cut over each map's walkable tiles, so one object really closes a pocket.
- **Kanto:** both MOUNTAIN cave mouths (32,10), (51,16) are behind ROCK SMASH rocks, so the CAVE needs it. The
  BEACH's hidden clearing is behind a CUT tree at (22,22) (a `composed_maps.json` patch makes that tile and the
  tree foot above it); its ball is a MOON STONE (27,18). The CAVE's east pool (Aidan, Dec 11: a sloping path up to it, blocked): steps at (41,20) climb
  onto the pool's north rim (metatile 0x3fd in `gTileset_WhirlIslands_Hns`, its grey cave stair turned to climb east and
  recoloured in the rim's palette 8; tiles 266–269 of the secondary), a ledge path along the rim (42–47,20, a
  `composed_maps.json` grid patch), ROCK SMASH rocks at (42,20) (`FLAG_TEMP_4`, right at the top of the steps, so it
  closes the way in) and (45,20) (`FLAG_TEMP_5`; you could already SURF past it, so it's mostly scenery), then SURF
  south. The old rim gap at (38,25) is closed again. Its ball is a KING'S ROCK (43,28). Flags
  `FLAG_HOENN_ITEM_SAFARI_CLEARING`/`_POOL` (`HOENN_FLAGS_SPARE` + 0x23/0x24).
- **Johto:** LOW_MID's three exits: CUT trees across TOP_MID's south path (18–20,26), ROCK SMASH rocks on LOW_MID's
  west exit (3,14–17), CUT trees on its east exit (33,14–17).

## Species split by region (Aidan, Dec 10: "Split by region"; rarer Johto species the same evening)
The Kanto Safari keeps the classic Kanto rares (CHANSEY, KANGASKHAN, SCYTHER, PINSIR, TAUROS, DRATINI/DRAGONAIR,
EXEGGCUTE, RHYHORN, PARAS, DODUO, TANGELA). In the Johto Safari their slots hold rare Johto Pokémon: MISDREAVUS and
SMOOCHUM (TOP_MID), WOBBUFFET and TYROGUE (LOW_MID), SKARMORY (LOW_LEFT), GIRAFARIG, ELEKID, MAGBY, STANTLER and
SMEARGLE (TOP_LEFT), SWINUB and DELIBIRD (LOW_RIGHT), HOPPIP, SUNKERN and MANTINE on the water (TOP_RIGHT),
REMORAID and OCTILLERY on the rods, next to the LARVITAR, GLIGAR, PHANPY, YANMA, HERACROSS, MILTANK, SHUCKLE,
QWILFISH, CORSOLA, DUNSPARCE and TEDDIURSA HnS already had there. Scenery Pokémon follow their area's species.
`living_dex.py`: 416 of 416 species still have a source (PARAS, DODUO, EXEGGCUTE and RHYHORN lost tables, not
their last one).

## Safari-only Kanto rares (Aidan, Dec 10: "make sure Chansey, Tauros and Kangaskhan are exclusive to safari")
CHANSEY left Routes 12–15 and Route 47, TAUROS Routes 38, 39, 48 and Poni Island, KANGASKHAN Rock Tunnel 1F and
Union Cave B2F (each slot took a species already on that table; the scenery Pokémon there were swapped too). In the
Safari, CHANSEY is 5 % in the BRUSH (LICKITUNG's slot; LICKITUNG stays on Route 44) and 1 % on the BEACH and MOUNTAIN,
TAUROS 5 % on the BEACH and 11 % on the MOUNTAIN, KANGASKHAN 4 % in the BRUSH and MOUNTAIN. `distribution.json`'s
`one_of_a_kind` now lists the three with the Safari tables as their only wild source, so `living_dex.py` fails if a
route gets one back. Not wild: the ROUTE 34 DAY-CARE's HAPPINY egg (2.2.1) still grows into a CHANSEY. Full rates per
area: `/mnt/project-files/hoenn-2.3/safari-rework/encounter-rates.md` (thread deliverable).

## Safari-only Johto species (Aidan, Dec 10: card pick "GIRAFARIG, GLIGAR, PHANPY, STANTLER")
GIRAFARIG left Routes 43 and 48, GLIGAR Routes 42 and 45, PHANPY Route 46, STANTLER Routes 37, 49, 50 and the
Sinjoh Ruins; route scenery Pokémon swapped the same way. Johto Safari: GIRAFARIG 10 % in TOP_MID and TOP_LEFT,
GLIGAR 10 % and PHANPY 5 % in LOW_LEFT, STANTLER 10 % in TOP_LEFT. Their evolutions stay wild (DONPHAN Route 45,
WYRDEER Route 49). Left as they are: Bellchime Trail's STANTLER herd and Blackthorn's GLIGAR (scenery on maps with
no wild table) and New Sinjoh's pet STANTLER. **People's pets skip `one_of_a_kind` species** (the generator stops),
so CHANSEY, PHANPY, STANTLER and GIRAFARIG left `peoples_pokemon.json` (JIGGLYPUFF, MACHOP instead; four pets moved).
