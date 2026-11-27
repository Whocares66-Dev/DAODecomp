#pragma once
// Renderer::EclipseUmbraScene: Umbra visibility scene for Eclipse.
// vftable 0x004675B0 / 0x004671F0 (2 slots: ~EclipseUmbraScene, SetMeshObjectsUmbraProperty0).
// Members from constructor 0x00467750, destructor 0x004672D0, UpdateEmitters 0x00467380, RemoveNode 0x004675D0.
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"

namespace Graphics { class IRenderableNode; }
namespace GraphicsStructures { class ObjectNodeEmitter; }
namespace Umbra { class Camera; class Object; class ReferenceCount; }
class ICameraInternal;

namespace Renderer {
class EclipseUmbraCommander;

struct UmbraBinding {
    Umbra::Object* object;
    Umbra::ReferenceCount* ref4;
    Umbra::ReferenceCount* ref8;
};

class EclipseUmbraScene {
public:
    EclipseUmbraScene(void* scene);                                 // 0x00467750
    virtual ~EclipseUmbraScene();                                   // slot 0, 0x004672D0 (deleting 0x004675B0)
    virtual void SetMeshObjectsUmbraProperty0(bool value);          // slot 1, 0x004671F0

    bool ApplyCutoffToMesh(void* meshNode);                         // 0x00466930
    bool ApplyCutoffToNode(Graphics::IRenderableNode* node);        // 0x00466F40
    void BuildSceneDatabase();                                      // 0x00466880
    static void __stdcall ClearObjectVisibleFlag(void* object);     // 0x00466820
    void ClearObjectsVisibleFlag();                                 // 0x00467000
    static void* __stdcall CreateObbModel(void* aabb);              // 0x00466EB0
    static void __stdcall ReleaseUmbraBinding(void* binding);       // 0x00466840
    void RemoveNode(void* node);                                    // 0x004675D0
    void RemoveObject(void* objectInterface);                       // 0x00467670
    void SetCutoff(float value, bool force);                        // 0x004670C0
    void UpdateEmitters();                                          // 0x00467380
    void UpdateUmbraCamera(ICameraInternal* cam);                   // 0x00466A20

    // VC8 pads 12 bytes after the vptr (+0x04..+0x0F) due to 16-byte alignment of Math::Vector4f unk30.
    void* unk10;                                                    // +0x10
    EclipseUmbraCommander* unk14;                                   // +0x14
    Umbra::ReferenceCount* unk18;                                   // +0x18
    Umbra::ReferenceCount* unk1C;                                   // +0x1C
    Umbra::ReferenceCount* unk20;                                   // +0x20
    Umbra::Camera* camera;                                          // +0x24
    int unk28;                                                      // +0x28
    Umbra::ReferenceCount* unk2C;                                   // +0x2C
    Math::Vector4f unk30;                                           // +0x30
    unsigned int unk40;                                             // +0x40
    unsigned int unk44;                                             // +0x44
    float unk48;                                                    // +0x48
    unsigned char unk4C;                                            // +0x4C
    unsigned char unk4D;                                            // +0x4D
    char pad4E[2];                                                  // +0x4E
    ECBase::ECDynArray<void*> unk50;                                // +0x50
    ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter*> emitters;  // +0x60
    unsigned long unk70;                                            // +0x70

    static unsigned __int64 s_nonOpaquePassMask;
};
}
