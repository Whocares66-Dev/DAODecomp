// Candidate for 0x007E30B0 CutscenePlayer::BindObjectToActor.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Quaternion.h"  // verified class header (tools/adopt.py)
// BindRecord.h carries private definitions of its dependencies.
namespace BindRecordLayout {
#include "CutscenePlayer/BindRecord.h"  // verified class header (tools/adopt.py)
}
// This call site consumes the pointer returned by the GetAnimatable slot.
#define GetAnimatable() *GetAnimatable()
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#undef GetAnimatable

namespace SmartData {
    class Attribute {
        public:
        unsigned int Get();
    };
}

namespace GraphicsStructures {
    class Object {
        public:
        void AppendEntryNames(void* outNames);
    };
}

namespace Graphics {
    class IAnimatable;
    class IBaseObject {
        public:
        virtual ~IBaseObject();
        virtual void GetMemoryFootprint();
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
        virtual void GetPlace();
        virtual void GetOrientation();
        virtual void vf3C();
        virtual void vf40();
        virtual void IsInScene();
        virtual IAnimatable* AsAnimatable();
        virtual const IAnimatable* AsAnimatable() const;
        virtual void AsSimulatable();
        virtual void AsSimulatable() const;
        virtual const IRenderable* AsRenderable() const;
        virtual IRenderable* AsRenderable();
    };
}

static __forceinline void CopyPosition(BindRecordLayout::Vec3& dest, const Vector3& src) {
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

class CCObject {
    public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual int v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual int v24();
    void ResetFade();
    Graphics::IBaseObject* GetModelObject();
    char pad0[0x120 - 4];
    Vector3 position;
    char pad2[0x130 - 0x12c];
    Vector3 facing;
    char pad1[0x23d - 0x13c];
    unsigned char unk23D;
};

namespace EC {
    namespace Cutscene {
        class Actor;
    }
}

typedef BindRecordLayout::CutscenePlayer::BindRecord BindRecord;
namespace std {
    template<> void vector<BindRecord>::push_back(const BindRecord&);
}

// The record header declares only the copy constructor.
namespace std {
    template<> vector<ECBase::ECString>::vector(size_type count);
}

struct BindRecordStorage {
    __declspec(align(4)) char bytes[sizeof(BindRecord)];
    BindRecordStorage() {
        BindRecord* record = reinterpret_cast<BindRecord*>(this);
        record->finalOri.x = 0.0f;
        record->finalOri.y = 0.0f;
        record->finalOri.z = 0.0f;
        record->finalOri.w = 1.0f;
        typedef std::vector<ECBase::ECString> Names;
        reinterpret_cast<Names*>(&record->animationTreeNames)->Names::vector(0);
    }
};

class CutscenePlayer {
    public:
    char pad0[0xec];
    std::vector<BindRecord> bindRecords;
    char pad1[0x210 - 0xfc];
    std::wstring henchmanTag;
    EC::Cutscene::Actor* henchmanActor;

    EC::Cutscene::Actor* FindActorById(int id);
    void ApplyHenchmanActions();
    bool BindObjectToActor(int actorId, CCObject* object, bool putBack);
};

namespace EC {
    namespace Cutscene {
        class Actor {
            public:
            char pad0[0x28];
            ECBase::ECString modelResRef;
            char pad1[0x100 - 0x28 - sizeof(ECBase::ECString)];
            Vector3 finalPos;
            char pad2[0x110 - 0x10c];
            Quaternion finalOri;
            char pad3[0x1bc - 0x120];
            unsigned int boundPlaceableId;
            char pad4[0x4f4 - 0x1c0];
            BindRecord* bindRecord;

            void SetMappedObject(unsigned int objectId);
            void SetModel(Graphics::IBaseObject* model, bool borrowed);
        };
    }
}

// FUNCTION: 0x007E30B0
bool CutscenePlayer::BindObjectToActor(volatile int actorId, CCObject* object, bool putBack)
{
    // Read the actor id once, then reuse its stack slot for the placeable result.
    CutscenePlayer* self = this;
    if (object != 0) {
        ((CCObject*)object)->ResetFade();
    }
    EC::Cutscene::Actor* actor = self->FindActorById(actorId);
    if (actor != 0) {
        CCObject* obj = object;
        if (obj) {
            {
                obj->unk23D = 0;
                int iVar4 = obj->v10();
                (int&)actorId = obj->v24();
                if (iVar4 == 0 && (int&)actorId == 0) goto null_object;
                {
                    actor->bindRecord = reinterpret_cast<BindRecord*>(new BindRecordStorage);
                    if (actor->bindRecord != 0) {
                        if (iVar4 != 0) {
                            actor->SetMappedObject(((SmartData::Attribute*)(iVar4 + 4))->Get());
                            if (henchmanTag.size() != 0 && henchmanActor == 0) {
                                if (((ECBase::ECString*)(iVar4 + 0xb8))->operator==(*(ECBase::ECString*)&henchmanTag)) {
                                    henchmanActor = actor;
                                    ApplyHenchmanActions();
                                }
                            }
                        } else {
                            actor->boundPlaceableId = ((SmartData::Attribute*)((int&)actorId + 4))->Get();
                            if (obj->GetModelObject() != 0) {
                                const Graphics::IRenderable* renderable = ((const Graphics::IBaseObject*)obj->GetModelObject())->AsRenderable();
                                static_cast<GraphicsStructures::Object*>(const_cast<Graphics::IRenderable*>(renderable)->GetAnimatable())->AppendEntryNames(&actor->bindRecord->animationTreeNames);
                                actor->SetModel(obj->GetModelObject(), true);
                            }
                        }
                        actor->bindRecord->objectId = ((SmartData::Attribute*)((char*)obj + 4))->Get();
                        CopyPosition(actor->bindRecord->position, obj->position);
                        CopyPosition(actor->bindRecord->facing, obj->facing);
                        actor->bindRecord->putBack = putBack;
                        CopyPosition(actor->bindRecord->finalPos, actor->finalPos);
                        reinterpret_cast<Quaternion&>(actor->bindRecord->finalOri) = actor->finalOri;
                        bindRecords.push_back(*actor->bindRecord);
                        return true;
                    }
                    return false;
                }
            }
        }
    null_object:
        actor->modelResRef.Assign(L"tools_null");
        return true;
    }
    return false;
}
