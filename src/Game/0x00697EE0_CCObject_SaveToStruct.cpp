#include <intrin.h>
#include "CGameObject.h"
namespace std {
    class wstring {
        public:
        char data[28];
        wstring(const wstring&);
        ~wstring();
        wstring& operator=(const wstring&);
    };
}
namespace ECBase {
    class ECString : public std::wstring {
        public:
        bool operator==(const ECString&);
    };
}
extern std::wstring g_emptyString;
class Vector3 {
    public:
    float x,y,z,w;
    static float Elevation(const Vector3*);
    static float ToAngle(const Vector3*);
};
class Quaternion {
    public:
    float x,y,z,w;
    static Quaternion* FromYawPitchRoll(Quaternion*,float,float,float);
};
class AnimBase {
    public:
    char pad[0x140];
    unsigned int unk140;
    Quaternion* GetOrientation(Quaternion*);
};
namespace Gff4 {
    class BlockRef {
        public:
        void* a;
        int b,c;
        bool HasField(unsigned);
        void SetVector3(unsigned,void*);
        void SetQuaternion(unsigned,void*);
        void SetUInt32(unsigned,void*);
        void SetUInt8(unsigned,void*);
        void SetStringById(unsigned,void*);
        void SetTlkString(unsigned,void*);
        void* GetField(unsigned);
        BlockRef* GetStructField(BlockRef*,unsigned);
        BlockRef* GetStructListField(BlockRef*,unsigned);
        BlockRef* GetStructListElement(BlockRef*,unsigned);
        void ResizeList(unsigned);
    };
}
class LocString {
    public:
    char pad[0x26];
    char isLiteral;
    void* GetText();
};
class Stub {
    public:
    LocString* GetAddress_0xC();
    unsigned GetDword_0x8();
    void ListFrontOrDefault(void*);
};
class EffectsHolder {
    public:
    static bool HasEffectListField(void*);
};
class SEffectsHolder {
    public:
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual AnimBase* GetAnimation();
    void WriteToSave(void*);
};
class ScriptVariableTable {
    public:
    static bool SaveStructHasList(void*);
    void WriteToSave(void*);
};
class Command {
    public:
    void Write(void*,int,Gff4::BlockRef*);
};
class CurrentActionQueue {
    public:
    void Write(Gff4::BlockRef*);
    static void WriteBlank(Gff4::BlockRef*);
};
class CClientExoApp {
    public:
    struct LoadingData {
        char pad[0x70];
        int unk70;
    };
    LoadingData* GetLoadingData();
};
extern CClientExoApp* g_clientExoApp;
extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();
struct Node {
    int a,b;
    Command* command;
};
struct Iterator {
    struct List* list;
    Node* node;
};
namespace std {
    template<class A,class B> struct pair {
        A it;
        B valid;
        __declspec(noalias) pair();
    };
}
typedef std::pair<Iterator,bool> Pair;
struct List {
    int a;
    Node* end;
};
namespace ECBase {
    template<class T> class ECList {
        public:
        __forceinline T& GetCurrent(const Pair& __restrict position) {
            if (position.valid) {
                if (!position.it.list) _invalid_parameter_noinfo();
                if (position.it.node == position.it.list->end) _invalid_parameter_noinfo();
                return position.it.node->command;
            }
            return defaultValue;
        }
        __declspec(noalias) T& GetNext_0xC(Pair*);
        unsigned GetDword_0x8();
        __declspec(noalias) T& ListFrontOrDefault(Pair*);
        int unk0, unk4, unk8; T defaultValue;
    };
}
class CCObject : public CGameObject {
    public:
    char pad0[0x70-sizeof(CGameObject)];
    SEffectsHolder fx70;
    char pad1[0xb8-0x74];
    ECBase::ECString tagText;
    Stub nameAttribute;
    char pad2[0x120-0xd8];
    Vector3 position;
    Vector3 orientation;
    char pad3[0x1cc-0x140];
    ECBase::ECString unk1CC;
    char pad4[0x26c-0x1e8];
    ECBase::ECString eventScriptName;
    char eventScriptSet;
    char pad5[0x2c0-0x289];
    int immortal;
    unsigned char plot,active;
    char pad7[6];
    ECBase::ECList<Command*> commandQueue;
    CurrentActionQueue* currentActionQueue;
    ScriptVariableTable scriptVariables;
    char pad9[0x421-0x2e1];
    unsigned char deactivationPending;
    void SaveToStruct(void*);
};
// FUNCTION: 0x00697EE0
void CCObject::SaveToStruct(void* p) {
    Gff4::BlockRef* out=(Gff4::BlockRef*)p;
    // Optional fields share scratch storage once their previous values are saved.
    union { Quaternion quaternion; Gff4::BlockRef block; } orientationScratch, valueScratch;
    CGameObject::SaveToStruct(p);
    out->SetVector3(4,&position);
    if(out->HasField(5)) {
        Quaternion& temp=orientationScratch.quaternion;
        Quaternion* q;
        AnimBase* anim=fx70.GetAnimation();
        if(anim) q=anim->GetOrientation(&temp);
        else {
            q=Quaternion::FromYawPitchRoll(&temp,Vector3::ToAngle(&orientation),Vector3::Elevation(&orientation),0.0f);
        }
        Quaternion& value=valueScratch.quaternion;
        value.x=q->x;
        value.y=q->y;
        value.z=q->z;
        value.w=q->w;
        out->SetQuaternion(5,&value);
    }
    if(out->HasField(0x3f80) && fx70.GetAnimation()) {
        unsigned n=fx70.GetAnimation()->unk140;
        out->SetUInt32(0x3f80,&n);
    }
    if(EffectsHolder::HasEffectListField(p)) fx70.WriteToSave(p);
    if(out->HasField(0x3f49)) {
        unsigned char b=active && !deactivationPending;
        out->SetUInt8(0x3f49,&b);
    }
    if(out->HasField(0x3f5c)) {
        unsigned char b=immortal;
        out->SetUInt8(0x3f5c,&b);
    }
    if(out->HasField(0x3f7a)) {
        unsigned char b=plot;
        out->SetUInt8(0x3f7a,&b);
    }
    ECBase::ECString name(unk1CC);
    if(out->HasField(3)) out->SetStringById(3,&name);
    if(ScriptVariableTable::SaveStructHasList(p)) scriptVariables.WriteToSave(p);
    if(eventScriptSet && out->HasField(0x3f5d)) out->SetStringById(0x3f5d,&eventScriptName);
    if(out->HasField(0x3f7f)) {
        int* field=(int*)out->GetField(0x3f7f);
        if(field) {
            if(field[1]==14) {
                LocString* s=nameAttribute.GetAddress_0xC();
                if(s->isLiteral) out->SetStringById(0x3f7f,s->GetText());
            }
            else out->SetTlkString(0x3f7f,nameAttribute.GetAddress_0xC());
        }
    }
    ECBase::ECString tag(tagText);
    if(name==tag) (std::wstring&)tag=g_emptyString;
    out->SetStringById(0x3f5e,&tag);
    if(g_clientExoApp->GetLoadingData()->unk70) {
        {
        Gff4::BlockRef& list=orientationScratch.block;
        if(out->HasField(0x4151) && (out->GetStructListField(&list,0x4151), list.a)) {
            list.ResizeList(commandQueue.GetDword_0x8());
            if(commandQueue.GetDword_0x8() > 0) {
                Pair it;
                commandQueue.ListFrontOrDefault(&it);
                unsigned index=0;
                while(it.valid) {
                    Command* cmd = commandQueue.GetCurrent(it);
                    Gff4::BlockRef& element=valueScratch.block;
                    list.GetStructListElement(&element,index);
                    if(cmd && element.a) cmd->Write(0,0,&element);
                    commandQueue.GetNext_0xC(&it);
                    ++index;
                }
            }
        }
        }
        if(out->HasField(0x4164)) {
            Gff4::BlockRef& list=orientationScratch.block;
            out->GetStructField(&list,0x4164);
            if(list.a) {
                CurrentActionQueue* queue = currentActionQueue;
                if(queue) queue->Write(&list);
                else CurrentActionQueue::WriteBlank(&list);
            }
        }
    }
    else {
        {
        Gff4::BlockRef& block=valueScratch.block;
        if(out->HasField(0x4151) && (out->GetStructListField(&block,0x4151), block.a)) block.ResizeList(0);
        }
        if(out->HasField(0x4164)) {
            Gff4::BlockRef& block=valueScratch.block;
            out->GetStructField(&block,0x4164);
            if(block.a) CurrentActionQueue::WriteBlank(&block);
        }
    }
}
