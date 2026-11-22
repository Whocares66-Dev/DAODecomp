#include "../../include/Renderer/ADSemanticNameAffinity.h"
// MaterialSemantic.h omits the wide-string constructor used below.
// Retain its storage declaration and add the overload locally.
#define pad typedef value_type; explicit wstring(const wchar_t*); value_type pad
#include "Graphics/MaterialSemantic.h"
#undef pad

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class Stub {
public:
    int GetDword_0x3C();
};

class ADSemanticNode {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void* vslot6();
};


// From src/Rendering/0x0046E350_Renderer_ADSemanticNameAffinity_Matches.cpp
// FUNCTION: 0x0046E350
bool Renderer::ADSemanticNameAffinity::Matches(void* node) {
    void* a = ((ADSemanticNode*)node)->vslot6();
    void* b = ((SmartData::Attribute*)a)->Get();
    int v = ((Stub*)b)->GetDword_0x3C();
    if (v == unk4) return true;
    return false;
}

// From src/Rendering/0x0046E500_Renderer_ADSemanticNameAffinity_ADSemanticNameAffinity.cpp
// FUNCTION: 0x0046E500
Renderer::ADSemanticNameAffinity::ADSemanticNameAffinity(const wchar_t* name) {
    std::wstring local(name);
    unk4 = Graphics::MaterialSemantic::NameToId(local);
}
