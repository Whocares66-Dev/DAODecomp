class Stub {
public:
    char GetByte_0xC();
};

class OffscreenIndicatorFloaty {
public:
    void OnSignalDamage(void* creature);
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    float countdown1C;
};

// FUNCTION: 0x00764760
void OffscreenIndicatorFloaty::OnSignalDamage(void* creature)
{
    static float s_damageHighlightSeconds = 2.0f;
    Stub* s = reinterpret_cast<Stub*>((char*)creature + 0x4e8);
    char cVar1 = s->GetByte_0xC();
    if (cVar1 != 0) {
        this->countdown1C = s_damageHighlightSeconds;
    }
}
