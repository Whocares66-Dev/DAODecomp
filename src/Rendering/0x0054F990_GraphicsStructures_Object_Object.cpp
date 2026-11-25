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
    static GraphicsStructuresManager* __cdecl Get();       // 0x00555810
    virtual ~GraphicsStructuresManager();                 // slot 0
    virtual void GetMemoryFootprint();                    // slot 1
    virtual void CreateObjectFromArgs();                  // slot 2
    virtual void CreateObject();                          // slot 3
    virtual void CreateObjectDirect();                    // slot 4
    virtual void CreateCrustObject();                     // slot 5
    virtual void CreateCrustObjectDirect();               // slot 6
    virtual void CreatePolygonObject();                   // slot 7
    virtual void RegisterObject(Graphics::IBaseObject* object);  // slot 8, 0x00578700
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