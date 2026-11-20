extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECString {
public:
    int pad[7];
};

template<class T> class ECDynArray {
public:
    int alval;
    T* first;
    T* last;
    T* endOfStorage;

    unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& ElementAt(unsigned n)
    {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T& operator[](unsigned i)
    {
        if (first != 0) {
            if (i < size())
                return ElementAt(i);
        }
        return s_default;
    }
    static T s_default;
};
}

void* operator_new(unsigned int size);

namespace Graphics {
class MaterialEffectPass {
public:
    MaterialEffectPass();
    virtual ~MaterialEffectPass();
    virtual void vf04();
    virtual void Load();
    bool AddStage(const ECBase::ECString& name);
    bool AddAllStages();
    bool LoadFrameBufferEffect(const ECBase::ECString& effectName);
    void NoOp_4(const ECBase::ECString& name);
    int pad0[0x124 / 4];
};

class MaterialPassTemp {
public:
    virtual ~MaterialPassTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    void BuildEffectPass();
    int pad0[1];                               // 0x04
    ECBase::ECString unk8;                     // 0x08
    int pad24[0x54 / 4];                       // 0x24..0x77
    ECBase::ECString unk78;                    // 0x78
    int pad94[0x30 / 4];                       // 0x94..0xC3
    ECBase::ECDynArray<ECBase::ECString> unkC4; // 0xC4
    int padD4[0x14 / 4];                       // 0xD4..0xE7
    MaterialEffectPass* unkE8;
};
}

// FUNCTION: 0x0050B0C0
void Graphics::MaterialPassTemp::BuildEffectPass()
{
    MaterialEffectPass* pass = new MaterialEffectPass();
    pass->NoOp_4(unk8);
    pass->LoadFrameBufferEffect(unk78);
    unsigned n = unkC4.size();
    if (n != 0) {
        for (unsigned i = 0; i < n; ++i)
            pass->AddStage(unkC4[i]);
    } else {
        pass->AddAllStages();
    }
    pass->Load();
    unkE8 = pass;
}
