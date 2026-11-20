class ScaleformReader {
public:
 int unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
 char unk24;
 int FUN_0095F9A0(int, int*);
 void FUN_00960C10(int*);
};
// Updates the coordinates and stream position from a decoded command.
// FUNCTION: 0x00960C10
void ScaleformReader::FUN_00960C10(int* p) {
 unk20 += FUN_0095F9A0(unk20, p);
 switch (*p) {
 case 0: unk10 += p[1]; *p = 2; p[1] = unk10; p[2] = unk14; break;
 case 1: unk14 += p[1];
 *p = 2; p[1] = unk10; p[2] = unk14; break;
 case 2: unk10 += p[1]; unk14 += p[2]; p[1] = unk10; p[2] = unk14; break;
 case 3: unk10 += p[1]; unk14 += p[2]; p[1] = unk10; p[2] = unk14; unk10 += p[3]; unk14 += p[4]; p[3] = unk10; p[4] = unk14; break;
 }
 if (unk1C) --unk1C;
 if (!unk1C && unk24) unk4 = unk20;
}

