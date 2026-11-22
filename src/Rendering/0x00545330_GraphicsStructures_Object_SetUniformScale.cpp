// Candidate for 0x00545330 GraphicsStructures::Object::SetUniformScale.

#include <xmmintrin.h>
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
// ISceneInstance.h embeds partial declarations of these supporting types.
// Keep those declarations local to the scene interface's view of them.
#define IAnimatable SceneIAnimatable
#define IRenderable SceneIRenderable
#define IBaseObject SceneIBaseObject
#define Object SceneObject
#define Vector4f SceneVector4f
#define SynchSafePointer SceneSynchSafePointer
#include "Graphics/ISceneInstance.h"
#undef SynchSafePointer
#undef Vector4f
#undef Object
#undef IBaseObject
#undef IRenderable
#undef IAnimatable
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
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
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
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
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

