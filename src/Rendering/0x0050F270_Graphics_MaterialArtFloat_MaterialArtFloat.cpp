// best attempt, score 4 (0 = match), Claude Sonnet 5.5: The function's own bytes match: 0 bytes differ and the listing is identical. Score is 12, from 3 reference problems. The trick is that the original keeps this in edx across the call because the compiler saw the base ctor's body in the same TU. So I define `__declspec(noinline) MaterialArtParameter::MaterialArtParameter() : flag4(false), name(0) {}` above it. That body clobbers ecx (it needs xor ecx,ecx), which is why edx is chosen. If it doesn't clobber ecx, the output is `call; fld1` with this in ecx. The remaining problems: (1) my guessed base-ctor body differs from the real one at 0x50F250 by 1 byte. Layout is vptr, bool +4, int +8, +0xC unset. I also tried unkC, -1, int flag, and extra bool fields; all were worse. (2) NAME: 0x569490 `Graphics::IMemoryFootprint::scalar deleting destructor` is flagged because my emitted Parameter vftable names it Parameter's. (3) NAME: 0x8386e0 `Physics::PhysicsControllerCapsule::scalar deleting destructor` is flagged for MaterialArtFloat's dtor. This is a shared stub, so the library name looks wrong for it. The fixed vftable slot naming (GetMemoryFootprint takes unsigned*, SetDefault(void*) in the base) removed the other warnings.
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};

class MaterialArtParameter : public IMemoryFootprint {
public:
    MaterialArtParameter();
    virtual void GetType() = 0;
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault(void* text);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    bool flag4;
    int name;
    int unkC;
};

class MaterialArtFloat : public MaterialArtParameter {
public:
    MaterialArtFloat();
    virtual void vf24();
    virtual float GetMax();
    virtual void vf2C();
    virtual ~MaterialArtFloat();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetDefault(void* text);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    float unk10;
    float unk14;
    float unk18;
};
}

__declspec(noinline) Graphics::MaterialArtParameter::MaterialArtParameter() : flag4(false), name(0) {}

// FUNCTION: 0x0050F270
Graphics::MaterialArtFloat::MaterialArtFloat()
{
    unk10 = 1.0f;
    unk14 = 0.0f;
    unk18 = 1.0f;
}
