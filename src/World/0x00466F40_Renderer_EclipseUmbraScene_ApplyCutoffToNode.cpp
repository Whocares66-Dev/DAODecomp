#include <windows.h>
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)

namespace Graphics {
class IRenderableNode {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void* GetMaterialInstance();
    virtual int GetKind();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual bool unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual unsigned char unkA4();
};
class IBaseObject {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual int unk18();
    virtual int unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual bool unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual unsigned char unkA4();
};


}
namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual int unk18();
    virtual int unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual bool unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual unsigned char unkA4();
};
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {};
class ObjectNodeEmitterGroup {
public:
    int pad0[0x154/4];
    Object* unk154;
    void SetEmitterCutoffOpacity(float opacity);
};
}
namespace Renderer {
class EclipseUmbraScene {
public:
    char pad0[0x48];
    float unk48;
    bool ApplyCutoffToMesh(void* meshNode);
    bool ApplyCutoffToNode(Graphics::IRenderableNode* node);
};
}

// FUNCTION: 0x00466F40
bool Renderer::EclipseUmbraScene::ApplyCutoffToNode(Graphics::IRenderableNode* node)
{
    Graphics::IRenderableNode* n = node;
    if (n->GetMaterialInstance() != 0) {
        int t = n->GetKind();
        if (t == 1) {
            GraphicsStructures::ObjectNode* m = (GraphicsStructures::ObjectNode*)((char*)node - 0x180);
            if (m->unk8C()) {
                return ApplyCutoffToMesh(m);
            }
        }
        else if (t == 6 || t == 7 || t == 0x13 || t == 0x14) {
            GraphicsStructures::Object* h = *(GraphicsStructures::Object**)((char*)node - 0x2c);
            __assume(h != 0);
            if (static_cast<Graphics::IBaseObject&>(*h).unkA4() & 8) {
                *(float*)((char*)node + 0x360) = unk48;
            }
        }
        else if (t == 0x16) {
            GraphicsStructures::ObjectNodeEmitterGroup* g = (GraphicsStructures::ObjectNodeEmitterGroup*)((char*)node - 0x180);
            GraphicsStructures::Object* h = g->unk154;
            __assume(h != 0);
            if (static_cast<Graphics::IBaseObject&>(*h).unkA4() & 8) {
                g->SetEmitterCutoffOpacity(unk48);
                return false;
            }
        }
    }
    return false;
}



