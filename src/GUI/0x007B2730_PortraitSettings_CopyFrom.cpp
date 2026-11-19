struct Stub {
    float GetFloat_0xC();
};

struct PortraitSettings {
    int pad0[0x58 / 4];
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
    int unk6C;
    float unk70;
    int pad1[(0x7C - 0x74) / 4];
    float unk7C;
    void CopyFrom(void* source);
};

// FUNCTION: 0x007B2730
void PortraitSettings::CopyFrom(void* source)
{
    PortraitSettings* src = (PortraitSettings*)source;
    typedef void (__thiscall *SetFn)(void*, float);
    void** vt = *(void***)&unk6C;
    unk58 = src->unk58;
    unk5C = src->unk5C;
    unk60 = src->unk60;
    unk64 = src->unk64;
    unk68 = src->unk68;
    ((SetFn)vt[0x54 / 4])(&unk6C, ((Stub*)&src->unk6C)->GetFloat_0xC());
    unk7C = src->unk7C;
}
