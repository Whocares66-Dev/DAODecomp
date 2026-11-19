// Candidate for 0x0050A2E0 Graphics::MaterialEffectStageTemp::MaterialEffectStageTemp.

namespace std {
struct wstring {
    int unk0;
    int unk4;
    wstring();
    ~wstring();
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void vf0C();
    int unk4;
};

class MaterialEffectStageTemp : public MaterialBuilderTemp {
public:
    MaterialEffectStageTemp();
    virtual ~MaterialEffectStageTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    std::wstring name;
};
}

// FUNCTION: 0x0050A2E0
Graphics::MaterialEffectStageTemp::MaterialEffectStageTemp()
    : MaterialBuilderTemp(0x400)
{
}
