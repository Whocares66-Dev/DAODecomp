// Candidate for 0x006A0FA0 ApplyFacialHairColor.

#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Math {

}

namespace Graphics {
struct MaterialObjectInstance {
    void* GetVector4Parameter(void* name);
    void SetParameter(void* name, void* value, int byRef);
};
}

// Virtual table stand-in: slots 0..27 unknown, slot 28 (+0x70) takes the name, slot 6 (+0x18) takes none.
class VT {
public:
    virtual void* s0();
    virtual void* s1();
    virtual void* s2();
    virtual void* s3();
    virtual void* s4();
    virtual void* s5();
    virtual void* s6();
    virtual void* s7();
    virtual void* s8();
    virtual void* s9();
    virtual void* s10();
    virtual void* s11();
    virtual void* s12();
    virtual void* s13();
    virtual void* s14();
    virtual void* s15();
    virtual void* s16();
    virtual void* s17();
    virtual void* s18();
    virtual void* s19();
    virtual void* s20();
    virtual void* s21();
    virtual void* s22();
    virtual void* s23();
    virtual void* s24();
    virtual void* s25();
    virtual void* s26();
    virtual void* s27();
    virtual void* s28(void* name);
};

struct Stage {
    char pad0[4];
    VT* b;
};

struct Model {
    char pad0[0x18];
    Stage* stage;
};

// FUNCTION: 0x006A0FA0
void __cdecl ApplyFacialHairColor(void* creature, void* model, void* name, void* block)
{
    static std::wstring s_facialHairColourParamName(L"g_vFacialHairColour");
    VT* c = (VT*)((Model*)model)->stage->b->s28(name);
    if (c != 0) {
        void* v = ((Graphics::MaterialObjectInstance*)c->s6())->GetVector4Parameter((void*)&s_facialHairColourParamName);
        if (v != 0) {
            ((Math::VectorUA4f*)v)->Math::VectorUA4f::VectorUA4f((char*)block + 0x4c);
            return;
        }
        ((Graphics::MaterialObjectInstance*)c->s6())->SetParameter((void*)&s_facialHairColourParamName, (char*)block + 0x4c, 0);
    }
}
