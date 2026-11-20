struct ScaleformThing
{
    int pad70[0x74 / 4];
    void* unk74;
    int pad78;
    unsigned char unk7C;
    unsigned char pad7D[3];
    unsigned char unk80;
    void Init(void*);
};
void __fastcall FUN_0097B170(void* object);
// FUNCTION: 0x00930C50
void ScaleformThing::Init(void* value)
{
    unk74 = value;
    unk80 = 0;
    unk7C = ((unsigned char (__fastcall *)(void*))FUN_0097B170)(value);
}

