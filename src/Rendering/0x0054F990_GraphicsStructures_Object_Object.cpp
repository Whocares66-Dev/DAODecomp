#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ExportValue.h"
#include "Animation/AnimationTask.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"

// out of line in the exe (0x0054C8A0); ExportValue has no default constructor for the vector's resize
template<> ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray(unsigned int count);
// out of line in the exe: 0x0054C960, 0x0054C9E0, 0x0054CAB0
template<> ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray(unsigned int count);
template<> ECBase::ECDynArray<Animation::BlendNode>::ECDynArray(unsigned int count);
template<> ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray(unsigned int count);

namespace GraphicsStructures {
// No header yet (vftable 0x00AFA474, named by the address library): the slots up to the one this calls.
class GraphicsStructuresManager {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void Notify(void* obj);
    static Manager* __cdecl Get();
};
}

namespace Graphics {
class ISceneInstance;
class MaterialObjectInstance;

// The constructor emits this 95-slot base table as well as the five Object tables.
class IBaseObject : public IMemoryFootprint {
public:
    virtual ~IBaseObject();
    virtual void* vf08() = 0;
    virtual const void* GetModelName() = 0;
    virtual void SetPlace(const void* place) = 0;
    virtual void SetPlaceXYZ(const float* xyz) = 0;
    virtual void SetPlaceTeleport(const void* place) = 0;
    virtual void SetOrientation(const void* orientation) = 0;
    virtual void SetTextureVariant(const void* variantName) = 0;
    virtual bool GetTexturedMeshNames(wchar_t* out, unsigned int capacity) = 0;
    virtual void SetLightmapOnMeshNodes(void* textures, const void* offsetScale, const wchar_t* meshName) = 0;
    virtual void ApplyLightmapRecords(void* records) = 0;
    virtual void vfunction12(int value) = 0;
    virtual Math::Vector4f GetPlace() = 0;
    virtual Quaternion GetOrientation() = 0;
    virtual void* vf3C() = 0;
    virtual void vf40(int value) = 0;
    virtual bool IsInScene(void* scene) = 0;
    virtual const Graphics::IAnimatable* AsAnimatable() const = 0;
    virtual Graphics::IAnimatable* AsAnimatable() = 0;
    virtual const Physics::ISimulatable* AsSimulatable() const = 0;
    virtual Physics::ISimulatable* AsSimulatable() = 0;
    virtual const Graphics::IRenderable* AsRenderable() const = 0;
    virtual Graphics::IRenderable* AsRenderable() = 0;
    virtual void* AsFaceAnimatable() = 0;
    virtual void* GetSingleMeshInterface() = 0;
    virtual unsigned int GetNodesOfKind(int kind, void* outNodes) = 0;
    virtual void* GetCrustMap() = 0;
    virtual void* FindRenderableNodeByName(const void* name) = 0;
    virtual bool HasNodeOfKind(int kind) = 0;
    virtual void* FindCrustHookNodeByName(int hookId, const void* name) = 0;
    virtual void* FindCrustHookNode(int hookId) = 0;
    virtual unsigned char vf80() = 0;
    virtual unsigned char vf84() = 0;
    virtual bool HasTriggerSubObject() = 0;
    virtual void SetKinematic() = 0;
    virtual void SetDynamic() = 0;
    virtual void SetRoom(void* room) = 0;
    virtual void SetRoomId(int roomId) = 0;
    virtual void SetFlagBits(unsigned int mask) = 0;
    virtual void ClearFlagBits(unsigned int mask) = 0;
    virtual unsigned int GetFlags() = 0;
    virtual void SetRootNodeScale(const void* scale) = 0;
    virtual void SetUniformScale(float scale) = 0;
    virtual void GetWorldBoundingBoxCorners(Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*) = 0;
    virtual void* vfB4() = 0;
    virtual void* GetBoundsBoxInterface() = 0;
    virtual bool GetWorldBoundingSphere(Math::Vector4f* center, float* radius) = 0;
    virtual void* CreateCopy(void* arg) = 0;
    virtual bool SetMorph(void* morphPointer, int unused) = 0;
    virtual bool ApplyMorphByName(const void* morphName, int morphArg) = 0;
    virtual bool ClearMorph() = 0;
    virtual bool AddMorphTargets(const void* name, const void* preset) = 0;
    virtual void BindEmittersToPhysics(void* scene) = 0;
    virtual void UnbindEmittersFromPhysics(void* effectInterface) = 0;
    virtual bool AttachEffectObject(void* effectObject) = 0;
    virtual void DetachEffectObject(void* effectObject) = 0;
    virtual void ReleaseDependents() = 0;
    virtual void RebindDependents() = 0;
    virtual bool AttachToObjectNodeByHandle(unsigned int handle, const void* nodeName) = 0;
    virtual bool AttachToObjectNode(void* targetObject, void* targetNode, const void* nodeName, const void* offsetTranslation, const void* offsetRotation) = 0;
    virtual bool DetachFromObjectNodeByHandle(unsigned int handle, const void* nodeName) = 0;
    virtual bool DetachFromNode(void* node) = 0;
    virtual void BakeStatic() = 0;
    virtual void TriggerEmitterBurst(void* name) = 0;
    virtual bool AttachEmitterTargetToObjectNode(void* ownNodeName, int targetObjectId, void* targetNodeName) = 0;
    virtual bool AttachEmitterTargetToObjectNode(const void* emitterNodeName, void* targetObject, void* targetNode) = 0;
    virtual void SetTintColor(void* tint) = 0;
    virtual void SetTintAlpha(const float* alpha) = 0;
    virtual void SetVariationTint(const void* tint) = 0;
    virtual void vf118(void* unused) = 0;
    virtual unsigned int GetSnapToPointCount() = 0;
    virtual void GetSnapToPointPosition(float* out, unsigned int index) = 0;
    virtual void GetSnapToPointRotation(float* out, unsigned int index) = 0;
    virtual unsigned int GetUsePointCount() = 0;
    virtual void* GetUsePointNode(unsigned int index) = 0;
    virtual void SetTransformsDirty(bool dirty) = 0;
    virtual void SetClothSimulationEnabled(bool enabled) = 0;
    virtual void SetUserParametersOnNodes(void* parameters) = 0;
    virtual void OnObjectAttached(void* childInterface) = 0;
    virtual void RemoveRemoteMaterial(void* material) = 0;
    virtual bool HasRemoteMaterial() = 0;
    virtual void SetEnvModelCutAwayOverride(bool enabled) = 0;
    virtual void CollectUserParamNames(void* outNames) = 0;
    virtual void ClearEmittersOnNextUpdate() = 0;
    virtual void PresimulateEmitters() = 0;
    virtual void ReloadEmitterParameters() = 0;
    virtual void ResetRemoteMaterial() = 0;
    virtual void SetVfxMeshColorOnNodes(const void* color) = 0;
    virtual void CollectResourceFootprint(void* visitor) = 0;
    virtual unsigned int GetRenderableNodeCount() = 0;
    virtual int SumNodeBatchPrimitiveCounts() = 0;
    virtual int SumNodeBatchVertexCounts() = 0;
    virtual void SetRoomIds(int roomId1, int roomId2) = 0;
    virtual void GetRoomIds(int* roomId1, int* roomId2) = 0;
};
}

struct Hdr {
    unsigned int a, b, c;
    bool d;
    Hdr(unsigned x, unsigned y, unsigned z) { a = x; b = y; c = z; d = false; }
};
struct RootScale {
    void* rootNode;
    float scale;
    RootScale() { scale = 1.0f; rootNode = 0; }
};
struct Block1a {
    bool physicsNodesBuilt, snapToPointsBuilt, usePointsBuilt;
    int headBaseNodeIndex;
    void* trackedNode;
    bool placeChanged, transformsPending, forceUpdate, flagEF, hasEmitterBindRules;
    int padF4[3];
    __forceinline Block1a() {
        physicsNodesBuilt = false;
        snapToPointsBuilt = false;
        usePointsBuilt = false;
        trackedNode = 0;
        transformsPending = true;
        forceUpdate = false;
        hasEmitterBindRules = false;
        headBaseNodeIndex = -1;
    }
};
struct Quat4 {
    float x, y, z, w;
    __forceinline Quat4() { x = 0.0f; y = 0.0f; z = 0.0f; w = 1.0f; }
};
struct Block1 {
    Quat4 place, lastPlace;
    Quat4 orientation, lastOrientation;
    float boundsMin[4], boundsMax[4];
    __forceinline Block1() {
        boundsMin[0] = 0.0f; boundsMin[1] = 0.0f; boundsMin[2] = 0.0f;
        boundsMax[0] = 0.0f; boundsMax[1] = 0.0f; boundsMax[2] = 0.0f;
    }
};
struct Block2 {
    void* physicsObject;
    void* facialAnimationPlayer;
    Block2() { physicsObject = 0; facialAnimationPlayer = 0; }
};
struct DepWrap {
    int unk1F4;
    VecU dependencies;
    __forceinline DepWrap() : unk1F4(0), dependencies(0) {}
};
struct Block3 {
    void *triggerSubObject, *simulatableUserData, *boundsBox, *scene, *room, *scene2;
    unsigned int flags;
    Block3() {
        triggerSubObject = 0; simulatableUserData = 0; boundsBox = 0; scene = 0; room = 0; scene2 = 0;
        flags = 0x4001;
    }
};
struct Block4 {
    void* crustMap;
    bool isCrustEffect, flag279;
    Block4() { crustMap = 0; isCrustEffect = false; flag279 = false; }
};
struct Block5 {
    int pad284[3];
    float animationScale[3];
    int padw;
    bool applyAnimationTrees;
    void* animationTask;
    int pad2a8[2];
    float bsc[4];
    float bsr;
    __forceinline Block5() {
        animationScale[0] = 1.0f; animationScale[1] = 1.0f; animationScale[2] = 1.0f;
        applyAnimationTrees = true;
        bsc[0] = 0.0f; bsc[1] = 0.0f; bsc[2] = 0.0f; bsc[3] = 0.0f;
        bsr = 0.0f;
    }
};
struct Block6 {
    double animationSpeed;
    int soundMaterial;
    void *remoteMaterial, *appliedRemoteMaterial;
    bool hasAppliedRemoteMaterial;
    void* umbraProxy;
    int roomId1, roomId2;
    void* lightState;
    __forceinline Block6() {
        animationSpeed = 1.0;
        soundMaterial = -1;
        remoteMaterial = 0;
        appliedRemoteMaterial = 0;
        hasAppliedRemoteMaterial = false;
        umbraProxy = 0;
        roomId1 = -1;
        roomId2 = -1;
        lightState = 0;
    }
};

namespace GraphicsStructures {
class ObjectNode;

class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject, public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    Object(const std::wstring& name, unsigned int a, unsigned int b, unsigned int c, bool flag);
    virtual ~Object();
    virtual bool UpdateTransforms(ECBase::ECDynArray<Graphics::IRenderableNode*>** renderableNodesOut); virtual ECBase::ECDynArray<Graphics::IRenderableNode*>* GetRenderableNodes(); virtual Graphics::IAnimatable* GetAnimatable(); virtual Math::Vector4f GetPlace();
    virtual Quaternion GetOrientation(); virtual void GetBounds(float* minOut, float* maxOut, bool toWorld); virtual void GetWorldBoundingBoxCorners(Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*);
    virtual bool GetWorldBoundingSphere(Math::Vector4f* center, float* radius);

    virtual void SetSimulatableUserData(void* value);
    virtual void* GetSimulatableUserData();
    virtual bool AttachToPhysicsScene(void* scene);
    virtual bool DetachFromPhysicsScene(void* scene);
    virtual Physics::ISimulatableNode* FindSimulatableNodeByName(const ECBase::ECString* name);
    virtual void vf1C(unsigned int value);
    virtual unsigned int vf20();
    virtual void AddGroupsMaskBits(unsigned int bits);
    virtual unsigned GetColumnCount();
    virtual void SetGroupsMask(unsigned int mask);
    virtual unsigned int GetPhysicsDescriptionNames(void* outNames);

    virtual void vfunction1(void* array);
    virtual Animation::AnimationTask* GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual ObjectNode* FindNodeByName(const ECBase::ECString* name);
    virtual Animation::ModelAnimationTree* FindAnimationTree(ECBase::ECString* treeName);
    virtual bool AddAnimationTree(void* animationTree);
    virtual bool RemoveAnimationTree(const void* name);
    virtual bool PlayAnimationNode(void* treeName, void* nodeName, float speed, float startTime);
    virtual bool StopAnimationNode(const void* treeName, const ECBase::ECString& nodeName);
    virtual bool SetAnimationNodeSpeed(const void* treeName, const void* nodeName, float speed);
    virtual void SetAnimationScale(float scale);
    virtual void SetAnimationScaleVector(const Math::Vector4f* scale);
    virtual int* GetAnimationScaleVector();
    virtual bool SeekAnimationNode(const void* treeName, const void* nodeName, float time, int flag);
    virtual float GetAnimationNodeTime(const void* treeName, const void* nodeName);
    virtual bool PlayAnimationNodes(ECBase::ECString* treeName, ECBase::ECDynArray<ECBase::ECString>* nodeNames, float speed, float startTime);
    virtual bool StopAnimationNodes(const void* treeName, const ECBase::ECDynArray<ECBase::ECString>* nodeNames);
    virtual bool SetAnimationNodeWeight(const void* treeName, const ECBase::ECString& nodeName, float weight, float second);
    virtual bool SetAnimationNodeWeightEased(const void* treeName, const void* nodeName, float weight, float second);
    virtual bool SetAnimationNodeWeightCurve(const void* treeName, const void* nodeName, unsigned int a, unsigned int b);
    virtual float GetAnimationNodeWeight(const void* treeName, const ECBase::ECString& nodeName);
    virtual bool SetAnimationNodeNotifyTime(const void* treeName, const void* nodeName, float time);
    virtual void* GetAnimationNodeClipName(void* treeName, void* nodeName);
    virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase(double t, unsigned int phase);
    virtual void slot26();
    virtual float GetClipLength(ECBase::ECString* name, const void* param);
    virtual bool IsAnimationNodeAdditive(const void* clipName, const void* treeName);
    virtual bool IsAnimationNodeOverride(const void* clipName, const void* treeName);
    virtual bool IsAnimationNodeLooping(const void* clipName, const void* treeName);
    virtual void slot31();
    virtual bool HasAnimationNode(const ECBase::ECString& treeName, const ECBase::ECString& nodeName);
    virtual void AddDependent(unsigned int dependency);
    virtual void RemoveDependent(Dependency* dependency);
    virtual void SetApplyAnimationTrees(bool value);
    virtual void SetAnimationSpeed(double speed);
    virtual bool IsVisible();
    virtual bool TakeNewOrSwappedFlag();
    virtual void ResetHeadBaseNodeToRest();
    virtual int CountPlayingAnimationEntries();
    virtual Graphics::ISceneInstance* GetScene();
    virtual void SetScene(Graphics::ISceneInstance* scene);
    virtual void* vfAC();
    virtual void FindMaterialInstanceFromRoot(void* argument);
    virtual void* FindMaterialInstancesByName(void* outInstances, const void* name);
    virtual void ShowBoundsBox(bool show, void* scene);
    virtual void* GetBoundingShapeObjects();
    virtual void UpdateControllers(double dt);
    virtual void BuildClipLists(int unused1, int unused2);
    virtual void UpdateTreeWeights();
    virtual void UpdateAnimationControllers(double dt);
    virtual void UpdateBoundsBoxAndExports(double unused);
    virtual void SetByte_0xEF(const unsigned char* value);
    virtual void* GetModelNameCopy(void* outName);
    virtual unsigned char GetByte_0xEF();
    virtual float vfE0();
    virtual void* GetMorphSafePointer();
    virtual void CacheSoundMaterial();
    virtual const void* GetHeadBaseNodeName();
    virtual const void* GetNeckNodeName();
    virtual const void* GetMouthBaseNodeName();
    virtual bool IntersectTriggerSegment(void* start, void* endInOut, int* outVertexIndex, void* outHit, float tolerance);
    virtual Graphics::MaterialObjectInstance* FindMaterialInstanceByNodeName(ObjectNode* node, const ECBase::ECString& name);

    virtual void GetMemoryFootprint(int*, int*);
    virtual void* vf08();
    virtual const void* GetModelName();
    virtual void SetPlace(const void* place);
    virtual void SetPlaceXYZ(const float* xyz);
    virtual void SetPlaceTeleport(const void* place);
    virtual void SetOrientation(const void* orientation);
    virtual void SetTextureVariant(const void* variantName);
    virtual bool GetTexturedMeshNames(wchar_t* out, unsigned int capacity);
    virtual void SetLightmapOnMeshNodes(void* textures, const void* offsetScale, const wchar_t* meshName);
    virtual void ApplyLightmapRecords(void* records);
    virtual void vfunction12(int value);
    virtual void* vf3C();
    virtual void vf40(int value);
    virtual bool IsInScene(void* scene);
    virtual const Graphics::IAnimatable* AsAnimatable() const;
    virtual Graphics::IAnimatable* AsAnimatable();
    virtual const Physics::ISimulatable* AsSimulatable() const;
    virtual Physics::ISimulatable* AsSimulatable();
    virtual const Graphics::IRenderable* AsRenderable() const;
    virtual Graphics::IRenderable* AsRenderable();
    virtual void* AsFaceAnimatable();
    virtual void* GetSingleMeshInterface();
    virtual unsigned int GetNodesOfKind(int kind, void* outNodes);
    virtual void* GetCrustMap();
    virtual void* FindRenderableNodeByName(const void* name);
    virtual bool HasNodeOfKind(int kind);
    virtual void* FindCrustHookNodeByName(int hookId, const void* name);
    virtual void* FindCrustHookNode(int hookId);
    virtual unsigned char vf80();
    virtual unsigned char vf84();
    virtual bool HasTriggerSubObject();
    virtual void SetKinematic();
    virtual void SetDynamic();
    virtual void SetRoom(void* room);
    virtual void SetRoomId(int roomId);
    virtual void SetFlagBits(unsigned int mask);
    virtual void ClearFlagBits(unsigned int mask);
    virtual unsigned int GetFlags();
    virtual void SetRootNodeScale(const void* scale);
    virtual void SetUniformScale(float scale);
    virtual void* vfB4();
    virtual void* GetBoundsBoxInterface();
    virtual void* CreateCopy(void* arg);
    virtual bool SetMorph(void* morphPointer, int unused);
    virtual bool ApplyMorphByName(const void* morphName, int morphArg);
    virtual bool ClearMorph();
    virtual bool AddMorphTargets(const void* name, const void* preset);
    virtual void BindEmittersToPhysics(void* scene);
    virtual void UnbindEmittersFromPhysics(void* effectInterface);
    virtual bool AttachEffectObject(void* effectObject);
    virtual void DetachEffectObject(void* effectObject);
    virtual void ReleaseDependents();
    virtual void RebindDependents();
    virtual bool AttachToObjectNodeByHandle(unsigned int handle, const void* nodeName);
    virtual bool AttachToObjectNode(void* targetObject, void* targetNode, const void* nodeName, const void* offsetTranslation, const void* offsetRotation);
    virtual bool DetachFromObjectNodeByHandle(unsigned int handle, const void* nodeName);
    virtual bool DetachFromNode(void* node);
    virtual void BakeStatic();
    virtual void TriggerEmitterBurst(void* name);
    virtual bool AttachEmitterTargetToObjectNode(void* ownNodeName, int targetObjectId, void* targetNodeName);
    virtual bool AttachEmitterTargetToObjectNode(const void* emitterNodeName, void* targetObject, void* targetNode);
    virtual void SetTintColor(void* tint);
    virtual void SetTintAlpha(const float* alpha);
    virtual void SetVariationTint(const void* tint);
    virtual void vf118(void* unused);
    virtual unsigned int GetSnapToPointCount();
    virtual void GetSnapToPointPosition(float* out, unsigned int index);
    virtual void GetSnapToPointRotation(float* out, unsigned int index);
    virtual unsigned int GetUsePointCount();
    virtual void* GetUsePointNode(unsigned int index);
    virtual void SetTransformsDirty(bool dirty);
    virtual void SetClothSimulationEnabled(bool enabled);
    virtual void SetUserParametersOnNodes(void* parameters);
    virtual void OnObjectAttached(void* childInterface);
    virtual void RemoveRemoteMaterial(void* material);
    virtual bool HasRemoteMaterial();
    virtual void SetEnvModelCutAwayOverride(bool enabled);
    virtual void CollectUserParamNames(void* outNames);
    virtual void ClearEmittersOnNextUpdate();
    virtual void PresimulateEmitters();
    virtual void ReloadEmitterParameters();
    virtual void ResetRemoteMaterial();
    virtual void SetVfxMeshColorOnNodes(const void* color);
    virtual void CollectResourceFootprint(void* visitor);
    virtual unsigned int GetRenderableNodeCount();
    virtual int SumNodeBatchPrimitiveCounts();
    virtual int SumNodeBatchVertexCounts();
    virtual void SetRoomIds(int roomId1, int roomId2);
    virtual void GetRoomIds(int* roomId1, int* roomId2);

    virtual void* GetFaceFXActor();
    virtual FacialAnimation::FacialAnimationPlayer* GetFacialAnimationPlayer();
    virtual bool SetFacialAnimationPlayer(FacialAnimation::FacialAnimationPlayer* player);
    virtual bool MarkDirtyIfShown();

    std::wstring modelName;
    Hdr hdr;
    Multithreading::SynchSafePointer<void> blueprintRef;
    PartsVec parts;
    RootScale rs;
    VecU renderableNodes, lightNodes, boneNodes, attachedObjects, emitters, physicsNodes, snapToPointNodes, usePointNodes;
    Block1a b1a;
    Block1 b1;
    std::wstring textureVariant;
    VecU animationTrees;
    Elem8Arr arr18c;
    VecU v19c, v1ac;
    Block2 b2;
    VecU v1c4;
    ExportValueArr exportValues;
    struct ExportCopy {};
    ECBase::ECDynArray<ExportCopy> exportCopies;
    DepWrap dw;
    BlendNodeArr blendNodes;
    ClipArr overrideClips, additiveClips;
    VecU boundingShapeObjects;
    Block3 b3;
    VecU dependents;
    Block4 b4;
    Multithreading::SynchSafePointer<void> morphRef;
    Block5 b5;
    Math::VectorUA4f tintColor, variationTint;
    Block6 b6;
};
}

// VC8 emits these secondary-base thunks with the constructor.
// FUNCTION: 0x0054F8C0 [thunk]:GraphicsStructures::Object::GetPlace`adjustor{4}'
// FUNCTION: 0x0054F8D0 [thunk]:GraphicsStructures::Object::GetOrientation`adjustor{4}'
// FUNCTION: 0x0054F900 [thunk]:GraphicsStructures::Object::GetAnimatable`adjustor{8}'
// FUNCTION: 0x0054F930 [thunk]:GraphicsStructures::Object::GetWorldBoundingBoxCorners`adjustor{4}'
// FUNCTION: 0x0054F960 [thunk]:GraphicsStructures::Object::GetWorldBoundingSphere`adjustor{4}'
// FUNCTION: 0x0054F990
GraphicsStructures::Object::Object(const ECBase::ECString& name, unsigned int a, unsigned int b, unsigned int groupsMask, bool flag)
    : modelName(name), unk30(a), unk34(b), groupsMask(groupsMask), groupsMaskPending(false), blueprint(0), parts(0),
      rootNode(0), scale(1.0f), renderableNodes(0), lightNodes(0), boneNodes(0), attachedObjects(0), emitters(0),
      physicsNodes(0), snapToPointNodes(0), usePointNodes(0), physicsNodesBuilt(false), snapToPointsBuilt(false),
      usePointsBuilt(false), headBaseNodeIndex(-1), trackedNode(0), transformsPending(true), forceUpdate(false),
      hasEmitterBindRules(false), place(0.0f, 0.0f, 0.0f, 1.0f), lastPlace(0.0f, 0.0f, 0.0f, 1.0f),
      orientation(0.0f, 0.0f, 0.0f, 1.0f), lastOrientation(0.0f, 0.0f, 0.0f, 1.0f), boundsMin(0.0f, 0.0f, 0.0f),
      boundsMax(0.0f, 0.0f, 0.0f), animationTrees(0), unk18C(0), unk19C(0), controllers(0), physicsObject(0),
      facialAnimationPlayer(0), unk1C4(0), exportValues(0), exportCopies(0), unk1F4(0), dependencies(0), blendNodes(0),
      overrideClips(0), additiveClips(0), boundingShapeObjects(0), triggerSubObject(0), simulatableUserData(0),
      boundsBox(0), unk254(0), room(0), scene(0), flags(0x4001), dependents(0), crustMap(0), isCrustEffect(false),
      flag279(0), morphRef(0), animationScale(1.0f, 1.0f, 1.0f), applyAnimationTrees(true),
      boundingSphereCenter(0.0f, 0.0f, 0.0f, 0.0f), boundingSphereRadius(0.0f), tintColor(0.0f, 0.0f, 0.0f, 0.0f),
      variationTint(1.0f, 1.0f, 1.0f, 1.0f), animationSpeed(1.0), soundMaterial(-1), remoteMaterial(0),
      appliedRemoteMaterial(0), hasAppliedRemoteMaterial(false), umbraProxy(0), roomId1(-1), roomId2(-1), lightState(0)
{
    animationTask = new Animation::AnimationTask(this);
    flags |= 0x80000;
    placeChanged = true;
    flagEF = true;
    if (flag) {
        flags |= 4;
    } else {
        GraphicsStructuresManager::Get()->RegisterObject(this);
    }
}