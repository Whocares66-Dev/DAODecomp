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
namespace Core {
class Vector { public: template<class T> bool VectorContains(const T&); template<class T> void VectorReserveIfLarger(unsigned); template<class T> void VectorRemoveValue(T); template<class T> void ListRemoveValue(T*); };
}
namespace Animation { class AnimationManager { public:
virtual void vf00();
virtual void vf01();
virtual void vf02();
virtual void vf03();
virtual void vf04();
virtual void vf05();
virtual void vf06();
virtual Multithreading::SynchSafePointer<int> GetTree(const ECBase::ECString&); static AnimationManager* Get(); }; }
class IAnimatable { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual bool SetTree(Multithreading::SynchSafePointer<int>);
virtual void vf1C();
virtual bool vf20(const ECBase::ECString&, void*, float, float);
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48(const ECBase::ECString&, void*, float, float);
};
namespace Graphics { class ISceneInstance; }
#include "GraphicsStructures/Object.h"
#include "Physics/ISimulatable.h"
namespace Physics {
class PhysicsScene {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual bool vf94();
};
class PhysicsWorld { public:
virtual ~PhysicsWorld();
virtual void BeginUpdate();
virtual void UpdateScene(void*);
virtual PhysicsScene* CreateScene(int);
virtual void vfunction5(void*,void*);
virtual void vfunction6(void*,void*);
virtual void ReleaseScene(void*);
virtual void vf1C();
virtual void vf20();
virtual void vf24();
};
class PhysicsManager {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual PhysicsWorld* CreateWorld();
    static PhysicsManager* Get();
};
}
#include "GraphicsStructures/SpeedTreeWorld.h"
namespace Renderer {
class EclipseUmbraScene { public:
 EclipseUmbraScene(void*); virtual ~EclipseUmbraScene();
 void SetCutoff(float,bool); void UpdateEmitters(); void RemoveObject(void*); void AddObject(Graphics::IBaseObject*); void ResolveVisibilityAndDraw(void*);
 int pad[31];
};
void* ResolveCamera(void*); void ClearAuxRenderTargets(); void CacheFrameParameters();
class ICameraInternal { public: virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void slot32();virtual void slot33();virtual void slot34();virtual void slot35();virtual void slot36();virtual void slot37();virtual void slot38();virtual float GetFloat13C(); };
}
#include "Renderer/SubmissionQueue.h"
namespace Graphics {
class ISceneSubManager;
class ICamera { public:
virtual ~ICamera();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void SetCutoffValue(float);
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void UnprojectScreenPoint(int x, int y, Math::Vector4f* nearPoint, Math::Vector4f* farPoint);
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54();
virtual void vf58();
virtual void vf5C();
virtual void vf60();
virtual Renderer::SubmissionQueue* GetSubmissionQueue(int);
};
}
class IRoomLayout { public: ECBase::ECDynArray<GraphicsStructures::Object*>* GetSceneObjectVector(); void NoOp(); };
namespace Graphics {
class ISceneInstance {
public:
 virtual void OnObjectAdded(IBaseObject*);
 virtual void OnObjectRemoved(void*);
 virtual void HandleObjectEvent(void*,int);
 ISceneInstance(bool); ~ISceneInstance();
 void SetCamera(void*,bool,unsigned char);
 void EnableSpeedTreeWorld(bool); void UpdateWind(); void* GetPhysicsScene(int); void CreatePhysicsScene(); void SetPhysicsSimulationEnabled(bool); bool IsPhysicsSimulationEnabled();
 void DrawScene(); void BeginEmitterUpdate(void*); void BeginAnimationUpdate(void*); void WaitEmitterUpdate(); void WaitAnimationUpdate(); void* GetManager(int); bool IsActive(); void ClearDrawFlag(); void SetFocusObject(unsigned);
 bool ObjectLacksFlag0x100(void*,void*);
 void SetObjectDetached(IBaseObject*,int); void SetCutoff(float,bool); void GetWaterFogParameters(void**,int*);
 void CopyLayoutVector4ToGlobal(); void SetPlayerPosition(const Math::Vector4f*); void GetPlayerPosition(void*); void UpdatePhysics(); void DetachAllObjects(); void FinishDraw(); void UpdateObjects(); void* GetCamera(); void UpdateSky(); void RemoveObject(void*,bool); void PrepareFrame();
 void GetSkyParameters(void**,unsigned*); void GetFogParameters(void**,unsigned*); void GetCloudParameters(void**,unsigned*);
 ECBase::ECList<GraphicsStructures::Object*>* GetObjects(); bool SubmitOverlayRenderables(ICamera*); static void Destroy(ISceneInstance*);
 void AddObject(IBaseObject*,bool); void RemoveLayoutObjects(IRoomLayout*); static ISceneInstance* Create(bool); void PlaceModelObject(IBaseObject*,void*,void*);
 struct PlayerPosition { float x,y,z,w; PlayerPosition() {
 const Vector3& zero = Vector3::Zero();
 x=zero.x; y=zero.y; z=zero.z;
 } };
 static unsigned __int64 s_backgroundCategories,s_terrainCategory;
 int pad4[3]; unsigned char drawEnabled,drawOnce; char pad12[2];
 ECBase::ECDynArray<Math::Float4> fogParameters;
 float waterFogParameters,unk28; int pad2c[2];
 ECBase::ECDynArray<Math::Float4> skyParameters,cloudParameters;
 ECBase::ECDynArray<ISceneSubManager*> field54;
 void* layout; void* focusObject; int pad6c;
 PlayerPosition playerPosition;
 GraphicsStructures::SpeedTreeWorld* speedTreeWorld; void* offscreenTarget; AtmosphereConstants* atmosphere; unsigned char unk8C; char pad8d[3];
 Core::ListQueue<GraphicsStructures::Object*> objects;
 ECBase::ECDynArray<unsigned> field_0xA0;
 ECBase::ECDynArray<GraphicsStructures::Object*> updateObjects;
 ICamera* camera; unsigned char ownsCamera; char padc5[3];
 Physics::PhysicsWorld* physicsManager; Physics::PhysicsScene* physicsScene;
 unsigned char simple; char padd1[3]; Renderer::EclipseUmbraScene* umbraScene;
 ISceneSubManager* animManager; ISceneSubManager* lightManager; ISceneSubManager* emitterManager;
 ECBase::ECDynArray<IRenderable*> pendingObjects; int padf4[3];
};
}
