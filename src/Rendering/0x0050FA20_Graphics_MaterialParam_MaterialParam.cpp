// best attempt, score 35 (0 = match), Claude Haiku 5.5: score 35 (from 58): 0xffff now held in edx from the top (declare `unsigned short ff = 0xffff; s10 = ff; s12 = ff;` first, since the constant's first use decides where edx is loaded), vptr/zeros/kind-load/usage all match. Remaining: original emits `mov dword [eax+4],-1` right after vptr, BEFORE the 0xffff word stores at +0x10/+0x12; ours emits it after s12. Moving the -1 store earlier in source made ff fall back to ecx (score 58), so source order of the -1 store vs first use of ff conflicts. Suspect a member/sub-struct ctor or a non-store use of the 0xffff constant at the top. Not solved.
namespace Graphics {

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};

class MaterialParam : public Graphics::IMemoryFootprint {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual void* GetSamplerName(void* out);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver) = 0;
    virtual void vf18() = 0;
    virtual void vf1C();
    virtual void SetValue(const void* data, unsigned int size, void* block) = 0;
    virtual void vf24();
    virtual void GetValueSize();

    unsigned int nameId;      // +4
    unsigned int unk8;     // +8
    unsigned int unkC;     // +0xC
    unsigned short s10;    // +0x10
    unsigned short s12;    // +0x12
    unsigned short s14;    // +0x14
    unsigned short s16;    // +0x16
    unsigned short s18;    // +0x18
    unsigned short s1A;    // +0x1A
    unsigned char flag1C;  // +0x1C
    unsigned char flag;  // +0x1D
    int usage;             // +0x20
};

}

// FUNCTION: 0x0050FA20
Graphics::MaterialParam::MaterialParam(int kind)
{
    unsigned short ff = 0xffff;
    nameId = (short)ff;
    s10 = ff;
    s12 = ff;
    unk8 = 0;
    unkC = 0;
    s14 = 0;
    s1A = 0;
    flag1C = 0;
    flag = 0;
    s16 = ff;
    s18 = ff;
    usage = kind;
}




