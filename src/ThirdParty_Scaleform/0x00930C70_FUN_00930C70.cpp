struct ScaleformObject {
    char pad0[0x74];
    void* unk74;
    char pad78[4];
    unsigned char unk7C;
    char pad7D[3];
    unsigned char unk80;

    void SetThing(void* value);
};

unsigned char __fastcall FUN_0097B170(void* object);

// FUNCTION: 0x00930C70
void ScaleformObject::SetThing(void* value)
{
    unk74 = value;
    unk80 = 1;
    unk7C = FUN_0097B170(value);
}
