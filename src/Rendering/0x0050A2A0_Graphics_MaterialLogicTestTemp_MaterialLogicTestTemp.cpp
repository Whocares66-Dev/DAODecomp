// best attempt, score 4 (0 = match), Claude Sonnet 5.5: 0 bytes differ (28 bytes match). Trick: define MaterialBuilderTemp ctor in the same TU with __declspec(noinline) so the compiler keeps this in edx (no push esi). NAME: 0x0050A2C0 Graphics::MaterialBuilderTemp::`scalar deleting destructor' cannot be right as the name seen from MaterialLogicTestTemp's vftable slot 0: the derived class's implicit deleting dtor is ICF-folded with the base's, so the checker sees Graphics::MaterialLogicTestTemp::scalar deleting destructor; I can't declare it otherwise truthfully.
namespace Graphics {

class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    int unk4;
};

class MaterialLogicTestTemp : public MaterialBuilderTemp {
public:
    MaterialLogicTestTemp();
    virtual void vf10();
    virtual void Build();
    virtual void ReadAttributes();
    int unk8;
};

}

__declspec(noinline) Graphics::MaterialBuilderTemp::MaterialBuilderTemp(unsigned int kind)
{
    unk4 = kind;
}

// FUNCTION: 0x0050A2A0
Graphics::MaterialLogicTestTemp::MaterialLogicTestTemp()
    : Graphics::MaterialBuilderTemp(0x200)
{
    unk8 = 0;
}
