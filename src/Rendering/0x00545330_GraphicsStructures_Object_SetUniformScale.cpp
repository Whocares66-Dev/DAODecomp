// Candidate for 0x00545330 GraphicsStructures::Object::SetUniformScale.

#include <xmmintrin.h>
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f* NormalizeW();
};
}

namespace GraphicsStructures { class ObjectNode; class ObjectBlueprint; }
namespace Multithreading { template<class T> class SynchSafePointer { public: T* Get(); private: int unk0, unk4; }; }
namespace Graphics {
class ISceneInstance { public: void RemoveObject(void*, bool); };
class IAnimatable {
public:
    virtual ~IAnimatable();  
    virtual  void vfunction1();  
    virtual  void GetAnimationTask();  
    virtual  void UpdateAnimationNow();  
    virtual  void FindNodeByName();  
    virtual  void FindAnimationTree();  
    virtual  void AddAnimationTree();  
    virtual  void RemoveAnimationTree();  
    virtual  void PlayAnimationNode();  
    virtual  void StopAnimationNode();  
    virtual  void SetAnimationNodeSpeed();  
    virtual  void SetAnimationScale();  
    virtual  void SetAnimationScaleVector();  
    virtual  void GetAnimationScaleVector();  
    virtual  void SeekAnimationNode();  
    virtual  void GetAnimationNodeTime();  
    virtual  void PlayAnimationNodes();  
    virtual  void StopAnimationNodes();  
    virtual  void SetAnimationNodeWeight();  
    virtual  void SetAnimationNodeWeightEased();  
    virtual  void SetAnimationNodeWeightCurve();  
    virtual  void GetAnimationNodeWeight();  
    virtual  void SetAnimationNodeNotifyTime();  
    virtual  void GetAnimationNodeClipName();  
    virtual  void RemoveAllAnimationTrees();  
    virtual void UpdatePhase(double t, unsigned int phase);  
    virtual void * GetCurrentScene();  
    virtual  void GetClipLength();  
    virtual  void IsAnimationNodeAdditive();  
    virtual  void IsAnimationNodeOverride();  
    virtual bool IsAnimationNodeLooping(const void*clipName, const void*treeName);  
    virtual void vf7C();  
    virtual  void HasAnimationNode();  
    virtual  void AddDependent();  
    virtual  void RemoveDependent();  
    virtual  void SetApplyAnimationTrees();  
    virtual void SetAnimationSpeed(double speed);  
    virtual  void IsVisible();  
    virtual  void TakeNewOrSwappedFlag();  
    virtual  void ResetHeadBaseNodeToRest();  
    virtual  void CountPlayingAnimationEntries();  
};

class IBaseObject { public: virtual ~IBaseObject(); virtual void GetMemoryFootprint();
    virtual void vf08();
    virtual void GetModelName();
    virtual void SetPlace();
    virtual void SetPlaceXYZ();
    virtual void SetPlaceTeleport();
    virtual void SetOrientation();
    virtual void SetTextureVariant();
    virtual void GetTexturedMeshNames();
    virtual void SetLightmapOnMeshNodes();
    virtual void ApplyLightmapRecords();
    virtual void vfunction12();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void IsInScene();
    virtual void AsAnimatable();
    virtual void AsAnimatable() const;
    virtual void AsSimulatable();
    virtual void AsSimulatable() const;
    virtual void AsRenderable();
    virtual void AsRenderable() const;
    virtual void AsFaceAnimatable();
    virtual void GetSingleMeshInterface();
    virtual void GetNodesOfKind();
    virtual void GetCrustMap();
    virtual void FindRenderableNodeByName();
    virtual void HasNodeOfKind();
    virtual void FindCrustHookNodeByName();
    virtual void FindCrustHookNode();
    virtual void vf80();
    virtual void vf84();
    virtual void HasTriggerSubObject();
    virtual void SetKinematic();
    virtual void SetDynamic();
    virtual void SetRoom();
    virtual void SetRoomId();
    virtual void SetFlagBits();
    virtual void ClearFlagBits();
    virtual void GetFlags();
    virtual void SetRootNodeScale();
    virtual void SetUniformScale(float scale);
    virtual void vfB0();
    virtual void vfB4();
    virtual void GetBoundsBoxInterface();
    virtual void vfBC();
    virtual void CreateCopy();
    virtual void SetMorph();
    virtual void ApplyMorphByName();
    virtual void ClearMorph();
    virtual void AddMorphTargets();
    virtual void BindEmittersToPhysics();
    virtual void UnbindEmittersFromPhysics();
    virtual void AttachEffectObject();
    virtual void DetachEffectObject();
    virtual void ReleaseDependents();
    virtual void RebindDependents();
    virtual void AttachToObjectNodeByHandle();
    virtual void AttachToObjectNode();
    virtual void DetachFromObjectNodeByHandle();
    virtual void DetachFromNode(GraphicsStructures::ObjectNode* node);
};
}
namespace GraphicsStructures {
class ObjectBlueprint { public: int pad0[0xe0 / 4]; Math::Vector4f boundsMin, boundsMax; };
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {
public:
    virtual ~Object();  
    virtual  void vfunction1();  
    virtual  void GetAnimationTask();  
    virtual  void UpdateAnimationNow();  
    virtual  void FindNodeByName();  
    virtual  void FindAnimationTree();  
    virtual  void AddAnimationTree();  
    virtual  void RemoveAnimationTree();  
    virtual  void PlayAnimationNode();  
    virtual  void StopAnimationNode();  
    virtual  void SetAnimationNodeSpeed();  
    virtual  void SetAnimationScale();  
    virtual  void SetAnimationScaleVector();  
    virtual  void GetAnimationScaleVector();  
    virtual  void SeekAnimationNode();  
    virtual  void GetAnimationNodeTime();  
    virtual  void PlayAnimationNodes();  
    virtual  void StopAnimationNodes();  
    virtual  void SetAnimationNodeWeight();  
    virtual  void SetAnimationNodeWeightEased();  
    virtual  void SetAnimationNodeWeightCurve();  
    virtual  void GetAnimationNodeWeight();  
    virtual  void SetAnimationNodeNotifyTime();  
    virtual  void GetAnimationNodeClipName();  
    virtual  void RemoveAllAnimationTrees();  
    virtual void UpdatePhase(double t, unsigned int phase);  
    virtual void * GetCurrentScene();  
    virtual  void GetClipLength();  
    virtual  void IsAnimationNodeAdditive();  
    virtual  void IsAnimationNodeOverride();  
    virtual bool IsAnimationNodeLooping(const void*clipName, const void*treeName);  
    virtual void vf7C();  
    virtual  void HasAnimationNode();  
    virtual  void AddDependent();  
    virtual  void RemoveDependent();  
    virtual  void SetApplyAnimationTrees();  
    virtual void SetAnimationSpeed(double speed);  
    virtual  void IsVisible();  
    virtual  void TakeNewOrSwappedFlag();  
    virtual  void ResetHeadBaseNodeToRest();  
    virtual  void CountPlayingAnimationEntries();  
    virtual Graphics::ISceneInstance* GetScene();  // slot 41 (+0xA4)
    virtual void SetScene();
    virtual void vfAC();
    virtual void FindMaterialInstanceFromRoot(void* argument);
    virtual void FindMaterialInstancesByName();
    virtual void ShowBoundsBox(bool show, Graphics::ISceneInstance* scene);  // slot 46 (+0xB8)
    void SetUniformScale(float scale);
    virtual void DetachFromNode(ObjectNode* node);
private:

    int pad0[(0x40 - 12) / 4];
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprintRef;                 // +0x40; SetUniformScale receives the IBaseObject subobject at +8
    int pad48[4];
    ObjectNode* rootNode;             // +0x58
    float scale;                // +0x5C
    int pad60[35];
    bool placeChanged;          // +0xEC
    bool transformsPending;     // +0xED
    bool padE6;
    bool padE7;
    int padF0[20];
    Math::Vector4f boundsMin;   // +0x140
    Math::Vector4f boundsMax;   // +0x150
    int pad160[0xf0 / 4];
    Object* boundsBox;     // +0x250
};
}
// FUNCTION: 0x00545330
void GraphicsStructures::Object::SetUniformScale(float scale)
{
    if (this->scale != scale) {
        this->scale = scale;
        Math::Vector4f* __restrict p = &blueprintRef.Get()->boundsMax;
        __declspec(align(16)) Math::Vector4f v, t;
        v.x = p->x; v.y = p->y; v.z = p->z; v.w = p->w;
        t.x = v.x; t.y = v.y; t.z = v.z; t.w = v.w;
        v.x = scale; v.y = scale; v.z = scale; v.w = 1.0f;
        *(__m128*)&t = _mm_mul_ps(*(__m128*)&t, *(__m128*)&v);
        v.x = t.x; v.y = t.y; v.z = t.z; v.w = t.w;
        v.NormalizeW();
        *(__m128*)&boundsMax = *(__m128*)&v;
        p = &blueprintRef.Get()->boundsMin;
        v.x = p->x; v.y = p->y; v.z = p->z; v.w = p->w;
        t.x = v.x; t.y = v.y; t.z = v.z; t.w = v.w;
        v.x = scale; v.y = scale; v.z = scale; v.w = 1.0f;
        *(__m128*)&t = _mm_mul_ps(*(__m128*)&t, *(__m128*)&v);
        v.x = t.x; v.y = t.y; v.z = t.z; v.w = t.w;
        v.NormalizeW();
        _mm_store_ps((float*)&boundsMin, *(__m128*)&v);

        if (boundsBox != 0) {
            Graphics::ISceneInstance* scene = boundsBox->GetScene();
            boundsBox->DetachFromNode(rootNode);
            Graphics::IBaseObject* ib = (Graphics::IBaseObject*)boundsBox;
            scene->RemoveObject(ib, false);
            if (boundsBox != 0) {
                delete boundsBox;
            }
            Object* __restrict self = this;
            boundsBox = 0;
            self->ShowBoundsBox(true, scene);
        }
        placeChanged = true;
        transformsPending = true;
    }
}

