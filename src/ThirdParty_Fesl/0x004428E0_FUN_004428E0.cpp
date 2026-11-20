struct FeslNode { virtual void f0(); virtual unsigned char* f1(); };
struct FeslList;
void __fastcall FUN_00420D60(FeslList*);
struct FeslList {
    int unk0, unk4, unk8, unkC, unk10;
    FeslNode* unk14;
    int unk18, unk1C;
    FeslList* nested() { return (FeslList*)((char*)this + 0x20); }
    void FUN_004425C0(unsigned char*, char);
    void FUN_004428E0();
};
// Clears the list and releases its contents.
// FUNCTION: 0x004428E0
void FeslList::FUN_004428E0() {
    while (unk8 > 0) FUN_004425C0(unk14->f1(), 1);
    unk10 = 0;
    unk8 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unkC = 0;
    FUN_00420D60(nested());
}
