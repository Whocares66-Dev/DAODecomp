#include "../../include/Renderer/ADMultiPassAffinity.h"

class ADMultiPassNode {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual char vslot15();
};

// From src/Rendering/0x0046E670_Renderer_ADMultiPassAffinity_Matches.cpp
// FUNCTION: 0x0046E670
bool Renderer::ADMultiPassAffinity::Matches(void* node) {
    char c = ((ADMultiPassNode*)node)->vslot15();
    return c == unk4;
}

Renderer::ADMultiPassAffinity::ADMultiPassAffinity() {}

