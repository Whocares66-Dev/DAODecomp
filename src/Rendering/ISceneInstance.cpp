#define NOMINMAX
#include "AtmosphereSky.h"
#include "ECBase/ECString.h"
#include "Animation/AnimationManager.h"
#include "Graphics/ISceneInstance.h"
#include "Stub.h"
#include "Graphics/ISceneSubManager.h"
#include "Graphics/MaterialStateManager.h"
#include "Renderer/ICameraInternal.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsWorld.h"
#include "Physics/PhysicsManager.h"
// out of line, as the exe calls them (std::list<?>::push_back 0x0054B3E0, the
// list clear)
namespace std
{
template __declspec(noinline) void vector<Math::Float4>::resize(size_type count);
template __declspec(noinline) void list<GraphicsStructures::Object *>::push_back(
    GraphicsStructures::Object *const &value);
template __declspec(noinline) void list<GraphicsStructures::Object *>::clear();
} // namespace std

// The executable calls these iterator-pair constructors out of line.
template __declspec(noinline) std::pair<std::list<GraphicsStructures::Object *>::iterator, bool>::pair();
namespace Physics
{
class IScene
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
};
} // namespace Physics
namespace Graphics
{
class PhysicsScene
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual bool IsSimulationEnabled();
};
} // namespace Graphics

namespace Graphics
{
unsigned __int64 ParseMaterialCategories(const wchar_t *);
}
struct ListFront
{
    void *ListFrontOrDefault(void *);
};
namespace ECBase
{
struct ListRaw
{
    void *GetNext_0xC(void *);
};
} // namespace ECBase
static __forceinline void SetState(unsigned char v)
{
    Graphics::MaterialStateManager::Get()->forceSeparateAlphaBlend = v;
}

extern const float g_preethamAirRefractiveIndex = 1.0003f;
float g_preethamMolecularDensity = 2.545e+25f;
struct Color4
{
    float x, y, z, w;
};
struct Color3
{
    float x, y, z;
};
__forceinline void SetSun(AtmosphereConstants *sky, const Color4 &c)
{
    sky->m28 = c.x;
    sky->m2c = c.y;
    sky->m30 = c.z;
}
__forceinline void SetCloud(AtmosphereConstants *sky, const Color4 &c)
{
    sky->m68 = c.x;
    sky->m6c = c.y;
    sky->m70 = c.z;
}
__forceinline void SetColor(float *dst, const Color4 &src)
{
    dst[0] = src.x;
    dst[1] = src.y;
    dst[2] = src.z;
}
extern __m128 g_fogOverrideColor;
extern float g_fogOverrideIntensity, g_fogOverrideCap, g_fogOverrideZenith;
struct SkyMatrix
{
    int data[16];
};
namespace Graphics
{
bool g_fogOverrideEnabled;
bool CompareRenderablesByZDescending(IRenderable *, IRenderable *);
} // namespace Graphics
Math::Vector4f g_treeColorLevelTint(1.0f, 1.0f, 1.0f, 1.0f);

// FUNCTION: 0x00537C60
void Graphics::ISceneInstance::SetCamera(void *camera, bool ownsCamera, unsigned char setOwnership)
{
    this->camera = (ICamera *)camera;
    if (setOwnership == 1)
    {
        this->ownsCamera = ownsCamera;
    }
}

// FUNCTION: 0x00537C80
void Graphics::ISceneInstance::EnableSpeedTreeWorld(bool enable)
{
    if (enable)
    {
        if (speedTreeWorld == 0)
        {
            speedTreeWorld = new GraphicsStructures::SpeedTreeWorld();
        }
    }
    else
    {
        if (speedTreeWorld != 0)
        {
            delete speedTreeWorld;
            speedTreeWorld = 0;
        }
    }
}

// FUNCTION: 0x00537D40
void Graphics::ISceneInstance::UpdateWind()
{
    if (speedTreeWorld != 0)
    {
        speedTreeWorld->Update();
    }
}

// FUNCTION: 0x00537D60
void *Graphics::ISceneInstance::GetPhysicsScene(int unused)
{
    return physicsScene;
}

// FUNCTION: 0x00537D80
void Graphics::ISceneInstance::CreatePhysicsScene()
{
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    Physics::PhysicsWorld *world = mgr->CreateWorld();
    this->physicsManager = world;
    this->physicsScene = world->CreateScene(0);
}

// FUNCTION: 0x00537DB0
void Graphics::ISceneInstance::SetPhysicsSimulationEnabled(bool enable)
{
    if (enable)
    {
        if (physicsManager == 0 && physicsScene == 0)
        {
            CreatePhysicsScene();
        }
        ((Physics::IScene *)physicsScene)->Slot21();
        return;
    }
    if (physicsScene != 0)
    {
        ((Physics::IScene *)physicsScene)->Slot22();
    }
}

// FUNCTION: 0x00537E00
bool Graphics::ISceneInstance::IsPhysicsSimulationEnabled()
{
    if (physicsScene == 0)
    {
        return false;
    }
    return ((Graphics::PhysicsScene *)physicsScene)->IsSimulationEnabled();
}

// FUNCTION: 0x00537E20
void Graphics::ISceneInstance::DrawScene()
{
    void *node = reinterpret_cast<Stub *>(this)->GetDword_0xC0();
    void *camera = Renderer::ResolveCamera(node);
    unsigned char saved = MaterialStateManager::Get()->forceSeparateAlphaBlend;
    SetState(this->unk8C);
    this->umbraScene->ResolveVisibilityAndDraw(camera);
    MaterialStateManager::Get()->forceSeparateAlphaBlend = saved;
}

// FUNCTION: 0x00537E80
void Graphics::ISceneInstance::BeginEmitterUpdate(void *frame)
{
    emitterManager->BeginUpdate(this, frame);
}

// FUNCTION: 0x00537EA0
void Graphics::ISceneInstance::BeginAnimationUpdate(void *frame)
{
    animManager->BeginUpdate(this, frame);
}

// FUNCTION: 0x00537EC0
void Graphics::ISceneInstance::WaitEmitterUpdate()
{
    if (emitterManager != 0)
    {
        emitterManager->WaitForUpdate();
    }
}

// FUNCTION: 0x00537EE0
void Graphics::ISceneInstance::WaitAnimationUpdate()
{
    if (animManager != 0)
    {
        animManager->WaitForUpdate();
    }
}

// FUNCTION: 0x00537F00
void *Graphics::ISceneInstance::GetManager(int kind)
{
    switch (kind)
    {
    case 0:
        return animManager;
    case 1:
        return lightManager;
    case 2:
        return emitterManager;
    }
    return 0;
}

// FUNCTION: 0x00537F40
bool Graphics::ISceneInstance::IsActive()
{
    if (drawEnabled == 0 && drawOnce == 0)
    {
        return false;
    }
    return true;
}

// FUNCTION: 0x00537F60
void Graphics::ISceneInstance::ClearDrawFlag()
{
    drawOnce = false;
}

// FUNCTION: 0x00537F70
void Graphics::ISceneInstance::SetFocusObject(unsigned int object)
{
    focusObject = (void *)object;
}

// FUNCTION: 0x00537F90
bool Graphics::ISceneInstance::ObjectLacksFlag0x100(void *object, void *blueprint)
{
    unsigned int flags = ((Graphics::IBaseObject *)object)->GetFlags();
    unsigned char hi = (unsigned char)(flags >> 8);
    unsigned char r = (unsigned char)(~hi & 1);
    return r;
}

// The flags through the Object the interface belongs to (non-null there), as
// the old view's Object::ReadFlags
static __forceinline unsigned ReadObjectFlags(Graphics::IBaseObject *objectInterface)
{
    GraphicsStructures::Object *o = static_cast<GraphicsStructures::Object *>(objectInterface);
    __assume(o != 0);
    return static_cast<Graphics::IBaseObject *>(o)->GetFlags();
}

// FUNCTION: 0x00537FB0
void Graphics::ISceneInstance::SetObjectDetached(IBaseObject *objectInterface, int mode)
{
    if (objectInterface != 0)
    {
        switch (mode)
        {
        case 2:
            if ((ReadObjectFlags(objectInterface) & 2) != 0)
            {
                this->HandleObjectEvent(objectInterface, 2);
                ((IBaseObject *)objectInterface)->ClearFlagBits(2);
                if (physicsManager != 0)
                {
                    IRenderable *host = (IRenderable *)((char *)objectInterface - 4);
                    host->UpdateTransforms(0);
                    physicsManager->vfunction5(physicsScene, (Physics::ISimulatable *)((char *)objectInterface + 4));
                }
            }
            break;
        case 1:
            if ((ReadObjectFlags(objectInterface) & 2) == 0)
            {
                ((IBaseObject *)objectInterface)->SetFlagBits(2);
                this->HandleObjectEvent(objectInterface, 1);
            }
            break;
        }
    }
}

// FUNCTION: 0x00538060
void Graphics::ISceneInstance::SetCutoff(float value, bool flag)
{
    if (umbraScene != 0)
    {
        umbraScene->SetCutoff(value, flag);
    }
    if (camera != 0)
    {
        camera->SetFloat13C(value);
    }
}

// FUNCTION: 0x005380B0
void Graphics::ISceneInstance::GetWaterFogParameters(void **outData, int *outSize)
{
    *outData = &waterFogParameters;
    *outSize = 0x10;
}

// FUNCTION: 0x00538750
void Graphics::ISceneInstance::CopyLayoutVector4ToGlobal()
{
    if (layout != 0)
    {
        Math::Vector4f *src = (Math::Vector4f *)((char *)layout + 0x90);
        Math::Vector4f tmp;
        tmp.x = src->x;
        tmp.y = src->y;
        tmp.z = src->z;
        tmp.w = src->w;
        g_treeColorLevelTint = tmp;
    }
}

// FUNCTION: 0x005387B0
void Graphics::ISceneInstance::SetPlayerPosition(const Math::Vector4f *position)
{
    __m128 tmp = position->v;
    *(__m128 *)&playerPosition = tmp;
}

// FUNCTION: 0x005387D0
void Graphics::ISceneInstance::GetPlayerPosition(void *outPosition)
{
    *(__m128 *)outPosition = *(__m128 *)&playerPosition;
}

// FUNCTION: 0x005387F0
void Graphics::ISceneInstance::UpdatePhysics()
{
    if (physicsManager != 0)
    {
        physicsManager->BeginUpdate();
        physicsManager->UpdateScene(physicsScene);
    }
}

// FUNCTION: 0x00538C00
void Graphics::ISceneInstance::DetachAllObjects()
{
    {
        ECBase::ECList<GraphicsStructures::Object *>::Cursor local;
        GraphicsStructures::Object *obj;
        void **puVar2 = (void **)this->objects.GetFirst(&local);
        obj = *(GraphicsStructures::Object **)puVar2;
        if (obj != 0)
        {
            do
            {
                obj->SetScene(0);
                puVar2 = (void **)this->objects.GetNext_0xC(&local);
                obj = *(GraphicsStructures::Object **)puVar2;
            } while (obj != 0);
        }
    }
    this->objects.clear();
}

// the first element and one past the last, or 0 for an empty or unallocated
// array (the walk in FinishDraw)
template <class T> __forceinline T *RangeBegin(ECBase::ECDynArray<T> &a)
{
    if (a.RawFirst() != 0)
    {
        if (a.size() != 0)
            return &*a.begin();
    }
    return 0;
}
template <class T> __forceinline T *RangeEnd(ECBase::ECDynArray<T> &a)
{
    if (a.RawFirst() != 0)
    {
        if (a.size() != 0)
            return &*(a.end() - 1) + 1;
    }
    return 0;
}

// FUNCTION: 0x00538D80
void Graphics::ISceneInstance::FinishDraw()
{
    animManager->vf08();
    lightManager->vf08();
    emitterManager->vf08();
    Renderer::ClearAuxRenderTargets();
    ECBase::ECDynArray<ISceneSubManager *> *array = (ECBase::ECDynArray<ISceneSubManager *> *)&field54;
    for (ISceneSubManager **it = RangeBegin(*array); it != RangeEnd(*array); ++it)
    {
        (*it)->vf08();
    }
}

// FUNCTION: 0x00538E50
void Graphics::ISceneInstance::UpdateObjects()
{
    GraphicsStructures::Object **begin, **end;
    ECBase::ECDynArray<GraphicsStructures::Object *> *arr =
        (ECBase::ECDynArray<GraphicsStructures::Object *> *)&updateObjects;
    arr->GetRange(&begin, &end);
    GraphicsStructures::Object **it = (GraphicsStructures::Object * *volatile &)begin,
                               **e = (GraphicsStructures::Object * *volatile &)end;
    if (it < e)
    {
        do
        {
            (*it)->InvalidateDependencies();
            ++it;
        } while (it < e);
        begin = it;
    }
    arr->GetRange(&begin, &end);
    it = begin;
    e = end;
    if (it < e)
        do
        {
            (*it)->UpdateTransforms(0);
            ++it;
        } while (it < e);
}

// FUNCTION: 0x00538FA0
void Graphics::ISceneInstance::UpdateSky()
{
    static unsigned char s_skyHold, s_skyHoldCapture;
    static float s_savedSunIntensity = 7.0f;
    static float s_savedTurbidity = 1.0f;
    static float s_savedEarthReflectance = 1.0f;
    static float s_savedMieMultiplier = 1.0f;
    static float s_savedRayleighMultiplier = 1.0f;
    static float s_savedDistanceMultiplier = 1.0f;
    static float s_savedAtmosphereAlpha = 1.0f;
    static float s_savedCloudDensity = 1.0f;
    static float s_savedCloudSharpness = 0.2f;
    static float s_savedCloudDepth = -120.0f;
    static float s_savedCloudRangeMultiplier1 = 2.0f;
    static float s_savedCloudRangeMultiplier2 = 2.0f;
    static float s_savedFogIntensity;
    static float s_savedFogCap = 1.0f;
    static float s_savedFogZenith;
    static float s_savedBlock0x18 = 1.0f;
    static float s_savedMoonScale = 10.0f;
    static float s_savedMoonAlpha = 1.0f;
    static float s_savedBlock0x80;
    static float s_savedDiscAngle;
    static Color4 s_savedSunColor = {1.0f, 1.0f, 1.0f, 1.0f};
    static Color4 s_savedCloudColor = {1.0f, 1.0f, 1.0f, 1.0f};
    static Color4 s_savedFogColor = {1.0f, 1.0f, 1.0f, 1.0f};
    void *owner = layout;
    if (owner)
    {
        AtmosphereConstants *sky = (AtmosphereConstants *)((char *)owner + 0x120);
        Renderer::ICameraInternal *camera = (Renderer::ICameraInternal *)Renderer::ResolveCamera(GetCamera());
        ((AtmosphereSky *)sky)
            ->Recompute((EC::ChunkManager *)owner, camera->GetFloat13C(), g_preethamAirRefractiveIndex,
                        g_preethamMolecularDensity, 0.0035f);
        *atmosphere = (void *)sky;
    }
    else
    {
        ((AtmosphereSky *)atmosphere)->SetDefaults(2);
    }
    if (g_fogOverrideEnabled)
    {
        atmosphere->m10 = (volatile float &)g_fogOverrideCap;
        atmosphere->m0c = g_fogOverrideIntensity;
        atmosphere->m14 = g_fogOverrideZenith;
        AtmosphereConstants *fogSky = atmosphere;
        SetColor(&fogSky->m00, *(const Color4 *)&g_fogOverrideColor);
        (volatile int &)fogSky->unk84 = 1;
        ((AtmosphereSky *)atmosphere)
            ->Recompute((EC::ChunkManager *)owner, 0.0f, g_preethamAirRefractiveIndex, g_preethamMolecularDensity,
                        0.0035f);
    }
    if (s_skyHold == 1)
    {
        if (s_skyHoldCapture == 1)
        {
            {
                __declspec(align(16)) Color4 temp;
                temp.x = atmosphere->m28;
                temp.y = atmosphere->m2c;
                temp.z = atmosphere->m30;
                temp.w = 1.0f;
                s_savedSunColor = temp;
            }
            {
                __declspec(align(16)) Color4 temp;
                temp.x = atmosphere->m68;
                temp.y = atmosphere->m6c;
                temp.z = atmosphere->m70;
                temp.w = 1.0f;
                s_savedCloudColor = temp;
            }
            s_savedSunIntensity = atmosphere->m34;
            s_savedTurbidity = atmosphere->m38;
            s_savedEarthReflectance = atmosphere->m3c;
            s_savedMieMultiplier = atmosphere->m40;
            s_savedRayleighMultiplier = atmosphere->m44;
            s_savedDistanceMultiplier = atmosphere->m48;
            s_savedAtmosphereAlpha = atmosphere->m4c;
            s_savedCloudDensity = atmosphere->m54;
            s_savedCloudSharpness = atmosphere->m58;
            s_savedCloudDepth = atmosphere->m5c;
            s_savedCloudRangeMultiplier1 = atmosphere->m60;
            s_savedCloudRangeMultiplier2 = atmosphere->m64;
            s_savedFogIntensity = atmosphere->m0c;
            s_savedFogCap = atmosphere->m10;
            s_savedFogZenith = atmosphere->m14;
            s_savedBlock0x18 = atmosphere->m18;
            {
                __declspec(align(16)) Color4 temp;
                temp.x = atmosphere->m00;
                temp.y = atmosphere->m04;
                temp.z = atmosphere->m08;
                temp.w = 1.0f;
                s_savedFogColor = temp;
            }
            s_savedMoonScale = atmosphere->m74;
            s_savedMoonAlpha = atmosphere->m78;
            s_savedBlock0x80 = atmosphere->m80;
            double discAngle = atmosphere->m7c;
            (volatile unsigned char &)s_skyHoldCapture = 0;
            s_savedDiscAngle = (float)discAngle;
        }
        else
        {
            AtmosphereConstants *sunSky = atmosphere;
            SetSun(sunSky, s_savedSunColor);
            sunSky->m34 = s_savedSunIntensity;
            atmosphere->m38 = s_savedTurbidity;
            atmosphere->m3c = s_savedEarthReflectance;
            atmosphere->m40 = s_savedMieMultiplier;
            atmosphere->m44 = s_savedRayleighMultiplier;
            atmosphere->m48 = s_savedDistanceMultiplier;
            atmosphere->m4c = s_savedAtmosphereAlpha;
            atmosphere->m54 = s_savedCloudDensity;
            atmosphere->m58 = s_savedCloudSharpness;
            atmosphere->m5c = s_savedCloudDepth;
            atmosphere->m60 = s_savedCloudRangeMultiplier1;
            atmosphere->m64 = s_savedCloudRangeMultiplier2;
            AtmosphereConstants *cloudSky = atmosphere;
            SetCloud(cloudSky, s_savedCloudColor);
            SetColor(&cloudSky->m00, s_savedFogColor);
            cloudSky->m0c = s_savedFogIntensity;
            atmosphere->m10 = s_savedFogCap;
            atmosphere->m18 = s_savedBlock0x18;
            atmosphere->m14 = s_savedFogZenith;
            atmosphere->m74 = s_savedMoonScale;
            atmosphere->m78 = s_savedMoonAlpha;
            atmosphere->m80 = s_savedBlock0x80;
            atmosphere->m7c = s_savedDiscAngle;
            atmosphere->unk84 = 1;
        }
        ((AtmosphereSky *)atmosphere)
            ->Recompute((EC::ChunkManager *)owner, 0.0f, g_preethamAirRefractiveIndex, g_preethamMolecularDensity,
                        0.0035f);
    }
    Math::Vector4f *fog = (Math::Vector4f *)fogParameters.GetData();
    Math::Vector4f *sky = (Math::Vector4f *)skyParameters.GetData();
    Math::Vector4f *cloud = (Math::Vector4f *)cloudParameters.GetData();
    ((Math::VectorUA4f *)(sky + 0))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->v90);
    ((Math::VectorUA4f *)(sky + 1))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->va0);
    ((Math::VectorUA4f *)(sky + 2))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->vb0);
    ((Math::VectorUA4f *)(sky + 3))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->vc0);
    ((Math::VectorUA4f *)(sky + 4))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->v110);
    *(SkyMatrix *)(sky + 5) = *(SkyMatrix *)&atmosphere->v120;
    ((Math::VectorUA4f *)(cloud + 0))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->vd0);
    ((Math::VectorUA4f *)(cloud + 1))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->ve0);
    ((Math::VectorUA4f *)(cloud + 2))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->v160);
    waterFogParameters = atmosphere->v110.z;
    unk28 = atmosphere->v110.w;
    ((Math::VectorUA4f *)(fog + 0))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->vf0);
    ((Math::VectorUA4f *)(fog + 1))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)&atmosphere->v100);
}

// FUNCTION: 0x005395B0
void Graphics::ISceneInstance::RemoveObject(void *param_1, bool flag)
{
    if (param_1 == 0)
    {
        return;
    }
    GraphicsStructures::Object *obj = (GraphicsStructures::Object *)((char *)param_1 - 8);
    void *local = obj;
    if (obj == 0)
    {
        return;
    }
    if (((ECBase::ECList<GraphicsStructures::Object *> *)&objects)->Contains(&local))
    {
        Graphics::IBaseObject *iface = (Graphics::IBaseObject *)((char *)obj + 8);
        if ((iface->GetFlags() & 0x40) == 0)
        {
            ((Core::Vector *)&updateObjects)->VectorRemoveValue<void *>((void *)&local);
        }
        ((Core::Vector *)&objects)->ListRemoveValue((unsigned int *)&local);
        this->OnObjectRemoved(iface);
        if (physicsManager != 0 && physicsScene != 0 &&
            (physicsScene->IsStaticPhysicsLoaded() == 0 || (iface->GetFlags() & 0x40) == 0 || iface->HasNodeOfKind(10)))
        {
            physicsManager->vfunction6(physicsScene, (char *)obj + 0xc);
        }
        obj->SetScene(0);
        if (flag)
        {
            delete ((Graphics::IBaseObject *)param_1);
        }
    }
}

// FUNCTION: 0x005396B0
void Graphics::ISceneInstance::PrepareFrame()
{
    Renderer::CacheFrameParameters();
    animManager->PrepareFrame();
    lightManager->PrepareFrame();
    emitterManager->PrepareFrame();
    if (umbraScene != 0)
    {
        umbraScene->UpdateEmitters();
    }
    UpdateWind();
    UpdateSky();
    CopyLayoutVector4ToGlobal();
}

// FUNCTION: 0x00539710
void Graphics::ISceneInstance::OnObjectRemoved(void *objectInterface)
{
    if (simple == 0)
    {
        void *pvVar1 = objectInterface;
        umbraScene->RemoveObject(pvVar1);
        animManager->RemoveObject(pvVar1);
        lightManager->RemoveObject(pvVar1);
        emitterManager->RemoveObject(pvVar1);
        return;
    }
    void *object = objectInterface ? (char *)objectInterface - 8 : 0;
    objectInterface = object ? (char *)object + 4 : 0;
    ((Core::Vector *)&pendingObjects)->VectorRemoveValue<void *>(&objectInterface);
}

// FUNCTION: 0x005397A0
void Graphics::ISceneInstance::GetSkyParameters(void **outData, unsigned int *outBytes)
{
    *outData = skyParameters.Begin();
    *outBytes = skyParameters.size() * sizeof(Math::Vector4f);
}

// FUNCTION: 0x00539810
void Graphics::ISceneInstance::GetFogParameters(void **outData, unsigned int *outBytes)
{
    *outData = fogParameters.Begin();
    *outBytes = fogParameters.size() * sizeof(Math::Vector4f);
}

// FUNCTION: 0x00539880
void Graphics::ISceneInstance::GetCloudParameters(void **outData, unsigned int *outBytes)
{
    *outData = cloudParameters.Begin();
    *outBytes = cloudParameters.size() * sizeof(Math::Vector4f);
}

// FUNCTION: 0x00539920
Graphics::ISceneInstance::~ISceneInstance()
{
    DetachAllObjects();
    delete animManager;
    animManager = 0;
    delete umbraScene;
    umbraScene = 0;
    delete lightManager;
    lightManager = 0;
    delete emitterManager;
    emitterManager = 0;
    delete speedTreeWorld;
    if (physicsManager != 0)
    {
        physicsManager->ReleaseScene(physicsScene);
        delete physicsManager;
    }
    if (ownsCamera == 1)
    {
        delete camera;
    }
    ::operator delete(atmosphere);
}

// FUNCTION: 0x00539D30
bool Graphics::ISceneInstance::SubmitOverlayRenderables(ICamera *target)
{
    Renderer::SubmissionQueue *queue = 0;
    if (objects.size() == 0)
    {
        return false;
    }

    unsigned int count;
    ECBase::ECList<GraphicsStructures::Object *> *objectList = GetObjects();
    ECBase::ECList<GraphicsStructures::Object *>::Cursor position;
    GraphicsStructures::Object *object = *objectList->GetFirst(&position);
    while (position.second)
    {
        // Object's IRenderable interface starts at +4.
        ((IRenderable *)((char *)object + 4))->UpdateTransforms(0);
        object = *objectList->GetNext_0xC(&position);
    }

    queue = target->GetSubmissionQueue(0);
    queue->Clear();
    IRenderable **first = pendingObjects.RawFirst();
    if (first != 0)
    {
        count = ((char *)pendingObjects.RawLast() - (char *)first) >> 2;
        if (count != 0)
        {
            std::sort(pendingObjects.begin()._Myptr, pendingObjects.end()._Myptr, CompareRenderablesByZDescending);

            IRenderable **renderables;
            first = pendingObjects.RawFirst();
            if (first != 0 && (unsigned)(pendingObjects.RawLast() - first) > 0)
            {
                if (first > pendingObjects.RawLast())
                {
                    _invalid_parameter_noinfo();
                }
                if (first >= pendingObjects.RawLast())
                {
                    _invalid_parameter_noinfo();
                }
                renderables = first;
            }
            else
            {
                renderables = 0;
            }

            for (unsigned int i = 0; i < count; ++i)
            {
                IRenderable *renderable = renderables[i];
                char *objectBase = (char *)renderable->GetAnimatable();
                // Object's IBaseObject interface starts at +8.
                if (((IBaseObject *)(objectBase + 8))->GetFlags() & 1)
                {
                    // IRenderable slot 1 (signature not settled in IRenderable.h) returns
                    // the renderable's items
                    typedef void *(__thiscall * ItemsFn)(IRenderable *);
                    queue->AddAll(((ItemsFn)(*(void ***)(objectBase + 4))[1])((IRenderable *)(objectBase + 4)));
                }
            }
        }
    }
    return true;
}

// FUNCTION: 0x00539F30
void __cdecl Graphics::ISceneInstance::Destroy(Graphics::ISceneInstance *scene)
{
    if (scene != 0)
    {
        scene->~ISceneInstance();
        ::operator delete(scene);
    }
}

// FUNCTION: 0x00539FE0
Graphics::ISceneInstance::ISceneInstance(bool deferring)
    : drawEnabled(1), drawOnce(0), fogParameters(0), skyParameters(0), cloudParameters(0), field54(0), layout(0),
      focusObject(0), playerPosition(), speedTreeWorld(0), offscreenTarget(0), unk8C(0), objects(0), field_0xA0(0),
      updateObjects(0), camera(0), physicsManager(0), physicsScene(0), simple(0), umbraScene(0), animManager(0),
      lightManager(0), emitterManager(0), pendingObjects(0)
{
    fogParameters.resize(2);
    skyParameters.resize(9);
    cloudParameters.resize(3);
    simple = deferring;
    if (!deferring)
    {
        umbraScene = new Renderer::EclipseUmbraScene(this);
        animManager = Graphics::ISceneSubManager::Create(0, this);
        lightManager = Graphics::ISceneSubManager::Create(1, this);
        emitterManager = Graphics::ISceneSubManager::Create(2, this);
    }
    atmosphere = new AtmosphereConstants(this);
    ((AtmosphereSky *)atmosphere)->SetDefaults(2);
    s_backgroundCategories = ParseMaterialCategories(L"vista") | ParseMaterialCategories(L"static3") |
                             ParseMaterialCategories(L"sky") | ParseMaterialCategories(L"terrain");
    s_terrainCategory = ParseMaterialCategories(L"terrain");
}

// FUNCTION: 0x0053A260
void Graphics::ISceneInstance::AddObject(IBaseObject *obj, bool flag)
{
    if (obj != 0)
    {
        GraphicsStructures::Object *p = static_cast<GraphicsStructures::Object *>(obj);
        obj = reinterpret_cast<IBaseObject *>(p);
        if (p != 0)
        {
            objects.push_back(*(GraphicsStructures::Object **)&obj);
            __assume(p != 0);
            IBaseObject *orig = &static_cast<IBaseObject &>(*p);
            OnObjectAdded(orig);
            p->SetScene(this);
            if (flag && physicsManager != 0)
            {
                if (!physicsScene->IsStaticPhysicsLoaded() || (orig->GetFlags() & 0x40) == 0 || orig->HasNodeOfKind(10))
                {
                    static_cast<IRenderable &>(*p).UpdateTransforms(0);
                    physicsManager->vfunction5(physicsScene, &static_cast<Physics::ISimulatable &>(*p));
                }
            }
            if ((orig->GetFlags() & 0x40) == 0)
                updateObjects.push_back(*(GraphicsStructures::Object **)&obj);
            orig->PresimulateEmitters();
        }
    }
}

// FUNCTION: 0x0053A340
void Graphics::ISceneInstance::OnObjectAdded(IBaseObject *objectInterface)
{
    if (simple == 0)
    {
        IBaseObject *obj = objectInterface;
        umbraScene->AddObject(obj);
        animManager->AddObject(obj);
        lightManager->AddObject(obj);
        emitterManager->AddObject(obj);
        return;
    }
    objectInterface = reinterpret_cast<IBaseObject *>(
        static_cast<IRenderable *>(static_cast<GraphicsStructures::Object *>(objectInterface)));
    pendingObjects.push_back((IRenderable *const &)objectInterface);
}

// FUNCTION: 0x0053A3D0
void Graphics::ISceneInstance::HandleObjectEvent(void *objectInterface, int event)
{
    switch (event)
    {
    case 1:
        RemoveObject(objectInterface, 0);
        return;
    case 2:
        AddObject((IBaseObject *)objectInterface, 1);
        return;
    }
}

// FUNCTION: 0x0053A400
void Graphics::ISceneInstance::RemoveLayoutObjects(IRoomLayout *roomLayout)
{
    if (roomLayout != 0)
    {
        ECBase::ECDynArray<GraphicsStructures::Object *> *vec = roomLayout->GetSceneObjectVector();
        unsigned n = vec->size();
        for (unsigned i = 0; i < n; ++i)
        {
            if ((*vec)[i] != 0)
            {
                RemoveObject((*vec)[i], false);
            }
        }
        ECBase::ECDynArray<void *> *raw = (ECBase::ECDynArray<void *> *)vec;
        raw->DeleteAll(false);
        roomLayout->NoOp();
    }
}

// FUNCTION: 0x0053A4A0
Graphics::ISceneInstance *__cdecl Graphics::ISceneInstance::Create(bool deferring)
{
    return new ISceneInstance(deferring);
}

// FUNCTION: 0x0053A510
void Graphics::ISceneInstance::PlaceModelObject(IBaseObject *object, void *parent, void *placement)
{
    float *p = (float *)parent;
    float *q = (float *)placement;
    Math::Vector4f pos;
    pos.x = p[8];
    pos.y = p[9];
    pos.z = p[10];
    Quaternion rot;
    rot.x = p[12];
    rot.y = p[13];
    rot.z = p[14];
    rot.w = p[15];
    __declspec(align(16)) Vector3 rv;
    Vector3 *r = Quaternion::RotateVector(&rv, &rot, (Vector3 *)placement);
    *(__m128 *)&pos = _mm_add_ps(*(__m128 *)r, *(__m128 *)&pos);
    Math::Vector4f dest;
    dest.x = pos.x;
    dest.y = pos.y;
    dest.z = pos.z;
    dest.w = 1.0f;
    object->SetPlaceTeleport(&dest);
    object->SetOrientation(Quaternion::Multiply((Quaternion *)&rv, rot,
                                                *(Quaternion *)(q + 4))); // the exe reuses rv's slot as Multiply's out
    if (q[8] > 0.0f)
        object->SetUniformScale(q[8]);
    bool lacks = ObjectLacksFlag0x100(object, placement);
    bool has = *(int *)(q + 14) != 0;
    if (lacks && !has)
        object->BakeStatic();
    else if (has)
    {
        Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
        Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
            mgr->GetTree(*(ECBase::ECString *)(q + 16) + L".anb");
        // IBaseObject slot 19 (0x0054F790, Object::AsAnimatable: lea eax,[ecx-8])
        // is not settled in IBaseObject.h
        typedef Graphics::IAnimatable *(__thiscall * AsAnimatableFn)(Graphics::IBaseObject *);
        // IAnimatable slot 6 (AddAnimationTree) takes the SynchSafePointer by value
        // (ret 8), which its header declares as void*
        typedef bool(__thiscall * AddTreeFn)(Graphics::IAnimatable *,
                                             Multithreading::SynchSafePointer<Animation::AnimationTree>);
        Graphics::IAnimatable *anim = 0;
        if (tree.target &&
            ((AddTreeFn)(*(void ***)(anim = ((AsAnimatableFn)(*(void ***)object)[19])(object)))[6])(anim, tree) &&
            ((AsAnimatableFn)(*(void ***)object)[19])(object)->PlayAnimationNode((ECBase::ECString *)(q + 16), q + 9,
                                                                                 1.0f, 0.0f))
            ((AsAnimatableFn)(*(void ***)object)[19])(object)->SetAnimationNodeWeight(
                (ECBase::ECString *)(q + 16), *(ECBase::ECString *)(q + 9), 1.0f, -1.0f);
    }
    unsigned char mode = *((unsigned char *)placement + 0x13c);
    // IBaseObject slot 82 (0x00546650, Object::SetEnvModelCutAwayOverride) takes
    // a bool; not settled in IBaseObject.h
    typedef void(__thiscall * CutAwayFn)(Graphics::IBaseObject *, bool);
    if (mode == 1)
        ((CutAwayFn)(*(void ***)object)[82])(object, false);
    else if (mode == 2)
        ((CutAwayFn)(*(void ***)object)[82])(object, true);
    object->SetUserParametersOnNodes((char *)placement + 0x5c);
    object->SetRoom(parent);
    AddObject(object, true);
}

// FUNCTION: 0x0086E0F0
void *Graphics::ISceneInstance::GetCamera()
{
    return camera;
}

// FUNCTION: 0x00537D70
ECBase::ECList<GraphicsStructures::Object *> *Graphics::ISceneInstance::GetObjects()
{
    return &objects;
}

unsigned __int64 Graphics::ISceneInstance::s_backgroundCategories;
unsigned __int64 Graphics::ISceneInstance::s_terrainCategory;

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::ISceneInstance::SetName(wchar_t const *)
{}
