#ifndef GUARD_POKEMON_SIZE_RECORD_H
#define GUARD_POKEMON_SIZE_RECORD_H

void InitSeedotSizeRecord(void);
void GetSeedotSizeRecordInfo(void);
void CompareSeedotSize(void);

void InitLotadSizeRecord(void);
void GetLotadSizeRecordInfo(void);
void CompareLotadSize(void);

void GiveGiftRibbonToParty(u8 index, u8 ribbonId);

#if IS_HNS
// Hoenn & Seek 2.3 H12: the same measure for any species (the fishing derby, src/hoenn_stories_sea.c).
u32 HoennMonSize(struct BoxPokemon *boxMon);
u32 HoennMonSizeFromHash(u16 species, u16 hash);
void HoennFormatMonSize(u8 *dest, u32 size);
#endif

#endif // GUARD_POKEMON_SIZE_RECORD_H
