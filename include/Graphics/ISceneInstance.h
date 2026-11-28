#pragma once
#include "Math/Vector4f.h"
#define NOMINMAX
#include <xmmintrin.h>
#include <new>
#include "AtmosphereConstants.h"
#include "Math/VectorUA4f.h"
#include <xutility>
#include "Math/Vector3.h"
#include "Math/Float4.h"
#include "Quaternion.h"
#include "Graphics/SceneContainers.h"
#include "Core/ListQueue.h"
#include "Multithreading/SynchSafePointer.h"
#include "Core/Vector.h"

namespace Animation
{
class AnimationTree;
}
namespace Graphics
{
class ISceneInstance;
}
#include "GraphicsStructures/Object.h"
#include "Physics/ISimulatable.h"

namespace Physics
{
class PhysicsWorld;
class PhysicsScene;
class PhysicsManager; // Physics/PhysicsManager.h
} // namespace Physics
#include "GraphicsStructures/SpeedTreeWorld.h"
namespace Renderer
{
class EclipseUmbraScene
{
  public:
    EclipseUmbraScene(void *);
    virtual ~EclipseUmbraScene();
    void SetCutoff(float, bool);
    void UpdateEmitters();
    void RemoveObject(void *);
    void AddObject(Graphics::IBaseObject *);
    void ResolveVisibilityAndDraw(void *);
    int pad[31];
};
void *ResolveCamera(void *);
void ClearAuxRenderTargets();
void CacheFrameParameters();
class ICameraInternal;
} // namespace Renderer
#include "Renderer/SubmissionQueue.h"
#include "Graphics/ICamera.h"
namespace Graphics
{
class ISceneSubManager;
}
#include "IRoomLayout.h"
namespace Graphics
{
class ISceneInstance
{
  public:
    virtual void OnObjectAdded(IBaseObject *);
    virtual void OnObjectRemoved(void *);
    virtual void HandleObjectEvent(void *, int);
    ISceneInstance(bool);
    ~ISceneInstance();
    void SetName(const wchar_t *);
    void SetCamera(void *, bool, unsigned char);
    void EnableSpeedTreeWorld(bool);
    void UpdateWind();
    void *GetPhysicsScene(int);
    void CreatePhysicsScene();
    void SetPhysicsSimulationEnabled(bool);
    bool IsPhysicsSimulationEnabled();
    void DrawScene();
    void BeginEmitterUpdate(void *);
    void BeginAnimationUpdate(void *);
    void WaitEmitterUpdate();
    void WaitAnimationUpdate();
    void *GetManager(int);
    bool IsActive();
    void ClearDrawFlag();
    void SetFocusObject(unsigned);
    bool ObjectLacksFlag0x100(void *, void *);
    void SetObjectDetached(IBaseObject *, int);
    void SetCutoff(float, bool);
    void GetWaterFogParameters(void **, int *);
    void CopyLayoutVector4ToGlobal();
    void SetPlayerPosition(const Math::Vector4f *);
    void GetPlayerPosition(void *);
    void UpdatePhysics();
    void DetachAllObjects();
    void FinishDraw();
    void UpdateObjects();
    void *GetCamera();
    void UpdateSky();
    void RemoveObject(void *, bool);
    void PrepareFrame();
    void GetSkyParameters(void **, unsigned *);
    void GetFogParameters(void **, unsigned *);
    void GetCloudParameters(void **, unsigned *);
    ECBase::ECList<GraphicsStructures::Object *> *GetObjects();
    bool SubmitOverlayRenderables(ICamera *);
    static void Destroy(ISceneInstance *);
    void AddObject(IBaseObject *, bool);
    void RemoveLayoutObjects(IRoomLayout *);
    static ISceneInstance *Create(bool);
    void PlaceModelObject(IBaseObject *, void *, void *);
    struct PlayerPosition
    {
        float x, y, z, w;
        PlayerPosition()
        {
            const Vector3 &zero = Vector3::Zero();
            x = zero.x;
            y = zero.y;
            z = zero.z;
        }
    };
    static unsigned __int64 s_backgroundCategories, s_terrainCategory;
    int pad4[3];
    unsigned char drawEnabled, drawOnce;
    char pad12[2];
    ECBase::ECDynArray<Math::Float4> fogParameters;
    float waterFogParameters, unk28;
    int pad2c[2];
    ECBase::ECDynArray<Math::Float4> skyParameters, cloudParameters;
    ECBase::ECDynArray<ISceneSubManager *> field54;
    void *layout;
    void *focusObject;
    int pad6c;
    PlayerPosition playerPosition;
    GraphicsStructures::SpeedTreeWorld *speedTreeWorld;
    void *offscreenTarget;
    AtmosphereConstants *atmosphere;
    unsigned char unk8C;
    char pad8d[3];
    Core::ListQueue<GraphicsStructures::Object *> objects;
    ECBase::ECDynArray<unsigned> field_0xA0;
    ECBase::ECDynArray<GraphicsStructures::Object *> updateObjects;
    ICamera *camera;
    unsigned char ownsCamera;
    char padc5[3];
    Physics::PhysicsWorld *physicsManager;
    Physics::PhysicsScene *physicsScene;
    unsigned char simple;
    char padd1[3];
    Renderer::EclipseUmbraScene *umbraScene;
    ISceneSubManager *animManager;
    ISceneSubManager *lightManager;
    ISceneSubManager *emitterManager;
    ECBase::ECDynArray<IRenderable *> pendingObjects;
    int padf4[3];
};
} // namespace Graphics
