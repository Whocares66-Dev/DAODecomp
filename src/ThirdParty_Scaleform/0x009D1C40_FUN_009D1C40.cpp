struct FUN_009D1C40_Data { volatile int unk00, unk04, unk08; int unk0C, unk10; volatile int unk14, unk18, unk1C, unk20, unk24; };
// Initializes the object fields to zero and sentinel values.
// FUNCTION: 0x009D1C40
FUN_009D1C40_Data* __fastcall FUN_009D1C40(FUN_009D1C40_Data* p) {
    p->unk14 = 0; p->unk18 = 0; p->unk1C = 0; p->unk20 = 0; p->unk24 = 0;
    p->unk00 = 0; p->unk04 = -1; p->unk08 = -1; p->unk0C = -1; p->unk10 = 0; return p;
}


