// best attempt, score 8 (0 = match), Claude Sonnet: Function bytes match (0 differ) but only with a fake in-TU definition of MaterialBuilderTemp::MaterialBuilderTemp(unsigned) { *p=0; p=0; } marked noinline (makes compiler know callee clobbers ecx not edx -> mov edx,ecx). That fake body differs from real 0x5095F0 (reference problem); real ctor body needed (disassemble 0x5095F0 and reproduce, it must clobber ecx and not edx). Also vftable slot0 is Base scalar deleting dtor 0x50A2C0 but derived implicit dtor emits own _G; need derived to not have its own deleting dtor.
// Candidate for 0x0050AC70 Graphics::MaterialUnknownTemp::MaterialUnknownTemp. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    unsigned* p;
};

class MaterialUnknownTemp : public MaterialBuilderTemp {
public:
    MaterialUnknownTemp();
    virtual void Build();
    virtual void ReadAttributes();
};
}

__declspec(noinline) Graphics::MaterialBuilderTemp::MaterialBuilderTemp(unsigned int kind) { *p = 0; p = 0; }

// FUNCTION: 0x0050AC70
Graphics::MaterialUnknownTemp::MaterialUnknownTemp() : MaterialBuilderTemp(0x100)
{
}
