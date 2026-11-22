// Candidate for 0x007E30B0 CutscenePlayer::BindObjectToActor.

namespace std {
    class wstring {
        public:
        wstring(const wchar_t* s);
        ~wstring();
        int unk[5];
        unsigned int size;
        int unk2;
    };

    template<class T>
    class vector {
        public:
        vector(unsigned int n);
        ~vector();
        void push_back(T* value);
        int unk[4];
    };
}

namespace ECBase {
    class ECString {
        public:
        void Assign(const wchar_t* s);
        bool operator==(const ECString& other) const;
        int unk[7];
    };
}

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
    class IRenderable {
        public:
        virtual void UpdateTransforms();
        virtual void vf04();
        virtual IAnimatable* GetAnimatable();
    };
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

struct Vector3 {
    float x,y,z;
    __forceinline void operator=(const Vector3& v) { x=v.x; y=v.y; z=v.z; }
};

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

struct Quaternion {
    float x, y, z, w;
    __forceinline void operator=(const Quaternion& v) { x=v.x; y=v.y; z=v.z; w=v.w; }
};

class CutscenePlayer {
    public:
    struct BindRecord {
        BindRecord() {
            finalOri.x = 0.0f;
            finalOri.y = 0.0f;
            finalOri.z = 0.0f;
            finalOri.w = 1.0f;
            ((std::vector<std::wstring>*)animationTreeNames)->std::vector<std::wstring>::vector(0);
        }
        unsigned int objectId;
        Vector3 position;
        Vector3 facing;
        Vector3 finalPos;
        Quaternion finalOri;
        bool putBack;
        int animationTreeNames[4];
    };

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
            CutscenePlayer::BindRecord* bindRecord;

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
                    actor->bindRecord = new BindRecord;
                    if (actor->bindRecord != 0) {
                        if (iVar4 != 0) {
                            actor->SetMappedObject(((SmartData::Attribute*)(iVar4 + 4))->Get());
                            if (henchmanTag.size != 0 && henchmanActor == 0) {
                                if (((ECBase::ECString*)(iVar4 + 0xb8))->operator==(*(ECBase::ECString*)&henchmanTag)) {
                                    henchmanActor = actor;
                                    ApplyHenchmanActions();
                                }
                            }
                        } else {
                            actor->boundPlaceableId = ((SmartData::Attribute*)((int&)actorId + 4))->Get();
                            if (obj->GetModelObject() != 0) {
                                const Graphics::IRenderable* renderable = ((const Graphics::IBaseObject*)obj->GetModelObject())->AsRenderable();
                                ((GraphicsStructures::Object*)((Graphics::IRenderable*)renderable)->GetAnimatable())->AppendEntryNames(actor->bindRecord->animationTreeNames);
                                actor->SetModel(obj->GetModelObject(), true);
                            }
                        }
                        actor->bindRecord->objectId = ((SmartData::Attribute*)((char*)obj + 4))->Get();
                        actor->bindRecord->position = obj->position;
                        actor->bindRecord->facing = obj->facing;
                        actor->bindRecord->putBack = putBack;
                        actor->bindRecord->finalPos = actor->finalPos;
                        actor->bindRecord->finalOri = actor->finalOri;
                        bindRecords.push_back(actor->bindRecord);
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
