class GFxFontData {
    int unk0[9];
    void* unk24;
public:
    void FUN_009626C0(void* p);
};

// Replaces the stored pointer after retaining the new value and releasing the old value.
// FUNCTION: 0x009626C0
void GFxFontData::FUN_009626C0(void* p)
{
    typedef void (__thiscall *Retain)(void*);
    typedef void (__fastcall *Release)(void*, int);
    if (p)
        (*(Retain**)((char*)p + 8))[0](p);
    if (unk24)
        (*(Release**)((char*)unk24 + 8))[1](unk24, 0);
    unk24 = p;
}
