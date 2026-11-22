#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace Graphics { class MaterialParameterBlock; }

// ObjectNode.h omits this nonvirtual member. Bind its out-of-line definition.
extern "C" void FUN_004F4AC0();
#pragma comment(linker, "/alternatename:_FUN_004F4AC0=?RenderPasses@MaterialObjectInstance@Graphics@@QAE_NPAX00PAVMaterialParameterBlock@2@I@Z")
typedef bool (__thiscall *RenderMaterialPasses)(Graphics::MaterialObjectInstance*, void*, void*, void*, Graphics::MaterialParameterBlock*, unsigned);

namespace GraphicsStructures {
class SpriteParticle;

class IfaceAt8 {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual unsigned vf41();
};

class SpriteOwner {
public:
    int pad0[2];
    IfaceAt8 sub;
};

template<class T>
class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual unsigned GetParticleCount();
    void RenderPasses(void* a, void* b, void* c);
};

}

// FUNCTION: 0x005847F0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RenderPasses(void* a, void* b, void* c)
{
    float zero = 0.0f;
    if (!(*(float*)((char*)this + 0x360) <= zero)) {
        SpriteOwner* p = *(SpriteOwner**)((char*)this - 0x2c);
        if ((p->sub.vf41() & 0x20) != 0) {
            ObjectNodeEmitterSprite* node = (ObjectNodeEmitterSprite*)((char*)this - 0x180);
            if (node->GetParticleCount() > 0) {
                reinterpret_cast<RenderMaterialPasses>(&FUN_004F4AC0)(*reinterpret_cast<Graphics::MaterialObjectInstance**>((char*)this - 0x30), node->GetDrawBatch(), a, reinterpret_cast<void*>(1), static_cast<Graphics::MaterialParameterBlock*>(b), reinterpret_cast<unsigned>(c));
            }
        }
    }
}
