// Candidate for 0x009B2970 FUN_009B2970.
struct Data;
struct Vt { int f0; void (__fastcall *f1)(void* self, int edx); };
struct Inner { int unk0; int unk4; Vt* vt; };
struct Item { void FUN_00974D90(int a); };
void __fastcall FUN_009CEB60(Data *p);

template<class T> struct GArrayDataBase {
    int unk0;
    int count;
    int unk8;
    int unkC;
    void Clear();
};

struct Obj : GArrayDataBase<int> {
    Item* unk10;
    char pad14[0x74 - 0x14];
    volatile unsigned char flag0 : 1;
    char pad75[0x98 - 0x75];
    Data* data98;
    char pad9c[0xc4 - 0x9c];
    Inner* unkC4;
    void FUN_009B27E0(int a, int b);
    void FUN_009B2970();
};

// Destroys contents: releases the item, clears the array.
// FUNCTION: 0x009B2970
void Obj::FUN_009B2970()
{
    if (unk10)
        unk10->FUN_00974D90(unkC);
    flag0 = 1;
    FUN_009B27E0(0, count);
    if (unkC4)
        unkC4->vt->f1(unkC4, 0);
    FUN_009CEB60((Data*)((char*)this + 0x98));
    Clear();
}
