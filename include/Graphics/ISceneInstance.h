#pragma once
class IRoomLayout;
namespace EC { class ModelPlacement; class ChunkManager; }
#include "Math/Vector4f.h"
#define NOMINMAX
#include <xmmintrin.h>
#include <new>
#include "AtmosphereSky.h"
#include "Math/VectorUA4f.h"
#include <xutility>
#include "Math/Vector3.h"
#include "Math/Float4.h"
#include "Quaternion.h"
#include "Graphics/SceneContainers.h"
#include "Core/ListQueue.h"
#include "Multithreading/SynchSafePointer.h"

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
#include "Physics/IPhysicsScene.h"

namespace Physics
{
class PhysicsWorld;
class PhysicsScene;
class IPhysicsWorld;
class IPhysicsScene;
class PhysicsManager; // Physics/PhysicsManager.h
} // namespace Physics
#include "GraphicsStructures/SpeedTreeWorld.h"
#include "Renderer/EclipseUmbraScene.h"
namespace Graphics { class ICamera; }
namespace Renderer
{
class Renderer;
Graphics::ICamera *ResolveCamera(Graphics::ICamera *);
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
#include "Math/Vector3f.h"
namespace EC { class ChunkManager; }
namespace Graphics
{
class ISceneInstance
{
  public:
    virtual void OnObjectAdded(IBaseObject *);
    virtual void OnObjectRemoved(IBaseObject *);
    virtual void HandleObjectEvent(IBaseObject *, int);
    ISceneInstance(bool);
    ~ISceneInstance();
    void SetName(const wchar_t *);
    void SetCamera(ICamera *, bool, unsigned char);
    void EnableSpeedTreeWorld(bool);
    void UpdateWind();
    Physics::IPhysicsScene *GetPhysicsScene(int);
    void CreatePhysicsScene();
    void SetPhysicsSimulationEnabled(bool);
    bool IsPhysicsSimulationEnabled();
    void DrawScene();
    void BeginEmitterUpdate(Renderer::ICameraInternal *);
    void BeginAnimationUpdate(Renderer::ICameraInternal *);
    void WaitEmitterUpdate();
    void WaitAnimationUpdate();
    ISceneSubManager *GetManager(int);
    bool IsActive();
    void ClearDrawFlag();
    void SetFocusObject(IRoomLayout *);
    void SetLayout(EC::ChunkManager *chunkManager); // 0x00537F80 (ChunkManager::Initialize 0x005C9721)
    bool ObjectLacksFlag0x100(IBaseObject *, void *);
    void SetObjectDetached(IBaseObject *, int);
    void SetCutoff(float, bool);
    void GetWaterFogParameters(void **, int *);
    void CopyLayoutVector4ToGlobal();
    void SetPlayerPosition(const Math::Vector4f *);
    void GetPlayerPosition(Math::Vector4f *);
    void UpdatePhysics();
    void DetachAllObjects();
    void FinishDraw();
    void UpdateObjects();
    ICamera *GetCamera(); // 0x0086E0F0 (folded getter of +0xC0, camera)
    void UpdateSky();
    void RemoveObject(IBaseObject *, bool);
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
    void PlaceModelObject(IBaseObject *, IRoomLayout *, EC::ModelPlacement *);
    struct PlayerPosition
    {
        float x, y, z, w;
        PlayerPosition()
        {
            const Vector3 &zero = reinterpret_cast<const Vector3 &>(Vector3f::Zero());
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
    // The 0x10-byte block GetWaterFogParameters hands out; UpdateSky sets its first two floats from the z and w of
    // the atmosphere's +0x110 vector.
    struct WaterFogParameters
    {
        float z, w;
        int pad8[2];

        void Set(const Math::Vector4f &v)
        {
            z = v.z;
            w = v.w;
        }
    };
    WaterFogParameters waterFogParameters; // +0x24
    ECBase::ECDynArray<Math::Float4> skyParameters, cloudParameters;
    ECBase::ECDynArray<ISceneSubManager *> field54;
    EC::ChunkManager *layout;
    IRoomLayout *focusObject;
    int pad6c;
    PlayerPosition playerPosition;
    GraphicsStructures::SpeedTreeWorld *speedTreeWorld;
    Renderer::Renderer *offscreenTarget;
    AtmosphereSky *atmosphere;
    unsigned char forceSeparateAlphaBlend;
    char pad8d[3];
    Core::ListQueue<GraphicsStructures::Object *> objects;
    ECBase::ECDynArray<unsigned> field_0xA0;
    ECBase::ECDynArray<GraphicsStructures::Object *> updateObjects;
    ICamera *camera;
    unsigned char ownsCamera;
    char padc5[3];
    Physics::IPhysicsWorld *physicsWorld;
    Physics::IPhysicsScene *physicsScene;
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
