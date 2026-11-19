namespace Renderer {

struct ShadowSubObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual char v8();
};

struct ShadowNode {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34();
    virtual char s35();
    int pad[(0x180 - 4) / 4];
    ShadowSubObject sub;
};

class CShadowCasterCuller {
public:
    static bool __stdcall IsCasterCandidate(void* node);
};

}

// FUNCTION: 0x00A23F50
bool __stdcall Renderer::CShadowCasterCuller::IsCasterCandidate(void* node)
{
    Renderer::ShadowNode* n = (Renderer::ShadowNode*)node;
    if (n->sub.v8()) {
        if (!n->s35()) {
            return true;
        }
    }
    return false;
}
