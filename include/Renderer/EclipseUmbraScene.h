#pragma once
// Renderer::EclipseUmbraScene: Umbra visibility scene for Eclipse.
// vftable 0x00AE7D64 (2 slots: deleting destructor,
// SetMeshObjectsUmbraProperty0). Members from constructor 0x00467750,
// destructor 0x004672D0, UpdateEmitters 0x00467380, RemoveNode 0x004675D0.
#include "Renderer/ICameraInternal.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"

namespace Graphics
{
class IBaseObject;
class ICamera;
class IRenderableNode;
class ISceneInstance;
} // namespace Graphics
namespace GraphicsStructures
{
class ObjectNodeEmitter;
class ObjectNodeMesh;
} // namespace GraphicsStructures
namespace Math
{
class AABB;
}
namespace Umbra
{
class Camera;
class Cell;
class Object;
class OBBModel;
class ReferenceCount;
class SphereModel;
} // namespace Umbra

namespace Renderer
{
class EclipseUmbraCommander;
class ICameraInternal;

struct UmbraBinding
{
    UmbraBinding() : object(0), ref4(0), ref8(0), enabled(false)
    {
    }
    Umbra::Object *object;
    Umbra::Object *ref4; // +0x04: the second Umbra object (AddObject's shadow-cell twin)
    Umbra::ReferenceCount *ref8;
    bool enabled; // +0x0C
};

class EclipseUmbraScene
{
  public:
    EclipseUmbraScene(Graphics::ISceneInstance *scene);    // 0x00467750
    virtual ~EclipseUmbraScene();                          // slot 0, 0x004672D0 (deleting 0x004675B0)
    virtual void SetMeshObjectsUmbraProperty0(bool value); // slot 1, 0x004671F0

    void ResolveVisibilityAndDraw(ICameraInternal *view); // 0x00467050
    void ResolveVisibilityAndDraw(void *view)
    {
        ResolveVisibilityAndDraw(static_cast<ICameraInternal *>(view));
    }
    void AddObject(Graphics::IBaseObject *object);                        // 0x00467FF0
    void AddNode(Graphics::IRenderableNode *node);                        // 0x004678F0
    bool ApplyCutoffToMesh(GraphicsStructures::ObjectNodeMesh *meshNode); // 0x00466930
    bool ApplyCutoffToNode(Graphics::IRenderableNode *node);              // 0x00466F40
    void BuildSceneDatabase();                                            // 0x00466880
    void ClearObjectVisibleFlag(Graphics::IBaseObject *object);           // 0x00466820
    void ClearObjectsVisibleFlag();                                       // 0x00467000
    Umbra::OBBModel *CreateObbModel(const Math::AABB &bounds);            // 0x00466EB0
    void ReleaseUmbraBinding(UmbraBinding *binding);                      // 0x00466840
    void RemoveNode(Graphics::IRenderableNode *node);                     // 0x004675D0
    void RemoveObject(Graphics::IBaseObject *objectInterface);            // 0x00467670
    void SetCutoff(float value, bool force);                              // 0x004670C0
    __forceinline void RemoveObject(void *objectInterface)
    {
        RemoveObject(static_cast<Graphics::IBaseObject *>(objectInterface));
    }
    void UpdateEmitters();                        // 0x00467380
    void UpdateUmbraCamera(ICameraInternal *cam); // 0x00466A20

    // VC8 pads 12 bytes after the vptr (+0x04..+0x0F) due to 16-byte alignment of
    // Math::Vector4f viewPosition.
    Graphics::ISceneInstance *scene;       // +0x10
    EclipseUmbraCommander *umbraCommander; // +0x14
    Umbra::Cell *cameraCell;               // +0x18
    Umbra::Cell *shadowCell;               // +0x1C
    Umbra::Cell *unk20;                    // +0x20
    Umbra::Camera *camera;                 // +0x24
    Graphics::ICamera *viewCamera;         // +0x28 the view camera: EclipseUmbraCommander::command
                                           // 0x0045C8E0 calls GetPosition, GetForward, GetUp
    Umbra::SphereModel *unitSphereModel;   // +0x2C
    Math::Vector4f viewPosition;           // +0x30
    unsigned __int64 gui3dMask;            // +0x40 "3dgui" material categories
    float cutoff;                          // +0x48
    unsigned char cutoffEnabled;           // +0x4C
    unsigned char renderingSuspended;      // +0x4D
    char pad4E[2];                         // +0x4E
    ECBase::ECDynArray<void *> unk50;      // +0x50
    ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter *> emitters; // +0x60
    unsigned long unk70;                                                  // +0x70

    static unsigned __int64 s_nonOpaquePassMask;
};
} // namespace Renderer
