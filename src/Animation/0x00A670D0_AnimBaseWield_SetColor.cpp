namespace Math {
class VectorUA4f {
public:
    static bool __cdecl NotEquals4(const void* a, const void* b);
    float v[4];
};
}

class AnimModel {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void unkC8();
    virtual void unkCC();
    virtual void unkD0();
    virtual void unkD4();
    virtual void unkD8();
    virtual void unkDC();
    virtual void unkE0();
    virtual void unkE4();
    virtual void unkE8();
    virtual void unkEC();
    virtual void unkF0();
    virtual void unkF4();
    virtual void unkF8();
    virtual void unkFC();
    virtual void unk100();
    virtual void unk104();
    virtual void unk108();
    virtual void unk10C();
    virtual void unk110();
    virtual void unk114();
    virtual void SetColor(void* vec4);
};

class AnimModelLods {
public:
    int unk0;
    AnimModel* currentModel;
};

class AnimBase {
public:
    virtual ~AnimBase();
    char pad0[0x24];
    Math::VectorUA4f color;
    void SetColor(void* vec4);
};

class AnimBaseWield : public AnimBase {
public:
    char pad1[0x230 - 0x38];
    AnimModelLods* weaponLods[2];
    void SetColor(void* colour);
};

// FUNCTION: 0x00A670D0
void AnimBaseWield::SetColor(void* colour)
{
    if (Math::VectorUA4f::NotEquals4(colour, &color)) {
        AnimModelLods** p = weaponLods;
        int n = 2;
        do {
            AnimModelLods* lods = *p;
            if (lods != 0) {
                AnimModel* m = lods->currentModel;
                if (m != 0) {
                    m->SetColor(colour);
                }
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::SetColor(colour);
}
