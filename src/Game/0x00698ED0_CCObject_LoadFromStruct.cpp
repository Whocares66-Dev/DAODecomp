#include <xmmintrin.h>
namespace std { class wstring { public: char buf[20]; unsigned size, capacity; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); }; template<class T> class list { public: void push_back(const T&); int pad[4]; }; }
namespace ECBase { class ECString: public std::wstring { public: ECString(const wchar_t* s): std::wstring(s) {} bool operator!=(ECString*); }; }
struct __declspec(align(16)) Aligned { float v[4]; }; struct Vector4 { float x,y,z,w; };
class Quaternion { public: float x,y,z,w; Aligned GetYAxis(); Quaternion& operator=(const Quaternion& q) { x=q.x; y=q.y; z=q.z; w=q.w; return *this; } };
class LocString { public: int a,b; std::wstring text; unsigned char tlkFlag, hasText, isLiteral, pad27; LocString(); LocString& operator=(const LocString&); };
namespace Gff4 { class BlockRef { public: int a,b,c; bool HasField(unsigned); void* GetField(unsigned); Aligned ReadVector3ById(unsigned,const Vector4&); Quaternion GetQuaternion(unsigned,const Quaternion&); unsigned GetRawDword(unsigned,unsigned*); unsigned char GetUInt8(unsigned,unsigned char*); float GetFloat(unsigned,float*); std::wstring GetStringById(unsigned,const void*); LocString GetTlkString(unsigned,const LocString&); BlockRef GetStructListField(unsigned); BlockRef GetStructField(unsigned); BlockRef GetStructListElement(unsigned); unsigned GetListCount(); }; }
class AnimBase { public: int pad[80]; int anim; void SetCurrentAnimation(int,float,float,float,void*,void*,bool); };
class EffectsHolder { public: static bool HasEffectListField(void*); };
class SEffectsHolder { public:
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual AnimBase* GetAnimation(); void ReadFromSave(void*,void*,void*); int pad[17]; };
class ScriptVariableTable { public: static bool SaveStructHasList(void*); void ReadFromSave(void*,int,bool); };
class Command { public: int Read(void*,int,void*); };
class CommandPool { public: Command* New(); void Release(Command**); };
class CurrentActionQueue { public: int Read(void*); };
class CSCommandHandler { public: int pad; CommandPool pool; Command* New(); };
class AIMaster { public: char pad[0x6c]; CSCommandHandler* commandHandler; };
struct LoadingData { char pad[0x68]; bool loading; };
class CClientExoApp { public: char pad[0x1ac]; AIMaster* aiMaster; LoadingData* GetLoadingData(); }; extern CClientExoApp* g_clientExoApp;
class Stub { public: void SetAttribute_0xD4(const std::wstring&); };
class CCObject { public:
virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void vf29();
virtual void vf30();
virtual void vf31();
virtual void vf32();
virtual void vf33();
virtual void vf34();
virtual void vf35();
virtual void vf36();
virtual void vf37();
virtual void vf38();
virtual void vf39();
virtual void vf40();
virtual void vf41();
virtual void vf42();
virtual void vf43();
virtual void vf44();
virtual void vf45();
virtual void vf46();
virtual void vf47();
virtual void vf48();
virtual void vf49();
virtual void vf50();
virtual void vf51();
virtual void vf52();
virtual void vf53();
virtual void vf54();
virtual void vf55();
virtual void vf56();
virtual void vf57();
virtual void vf58();
virtual void vf59();
virtual void vf60();
virtual void vf61();
virtual void vf62();
virtual void vf63();
virtual void vf64();
virtual void vf65();
virtual void vf66();
virtual void vf67();
virtual void vf68();
virtual void vf69();
virtual void vf70();
virtual void vf71();
virtual void vf72();
virtual void vf73();
virtual void vf74();
virtual void vf75();
virtual void ForScript_SetLocName(const LocString&);
char pad04[0x6c]; SEffectsHolder fx; ECBase::ECString tagText; char padd4[0x120-0xd4]; Vector4 position; char pad130[0x10]; Quaternion placementRotation; char pad150[0x7c]; std::wstring resource; char pad1e8[0x84]; ECBase::ECString eventScriptName; bool eventScriptSet; char pad289[0x37]; int immortal; bool plot, active; char pad2c6[6]; std::list<Command*> commandQueue; CurrentActionQueue* currentActionQueue; ScriptVariableTable scriptVariables; char pad2e1[0x3c4-0x2e1]; unsigned teamId; int pad3c8; float interactionRadius;
void SetPosition(const Aligned*,bool); void SetOrientation(const Aligned*); void SetTag(void*); int LoadFromStruct(Gff4::BlockRef*);
};
// FUNCTION: 0x00698ED0
int CCObject::LoadFromStruct(Gff4::BlockRef* s)
{
    if (s->a) {
        SetPosition(&s->ReadVector3ById(4, position), false);
        if (s->HasField(5)) {
            placementRotation = s->GetQuaternion(5, placementRotation);
            SetOrientation(&placementRotation.GetYAxis());
        }
        if (s->HasField(0x3f80) && fx.GetAnimation()) {
            unsigned def = 0;
            unsigned id = s->GetRawDword(0x3f80, &def);
            fx.GetAnimation()->anim = id;
            std::wstring tree(L"");
            std::wstring name(L"");
            fx.GetAnimation()->SetCurrentAnimation(id, 1.0f, 2.5f, 0.0f, &name, &tree, true);
        }
        if (EffectsHolder::HasEffectListField(s))
            fx.ReadFromSave(0, 0, s);
        if (s->HasField(0x3f49)) {
            unsigned char d = active;
            active = s->GetUInt8(0x3f49, &d) != 0;
        }
        if (s->HasField(0x3f5c)) {
            unsigned char d = (unsigned char)immortal;
            immortal = s->GetUInt8(0x3f5c, &d) != 0;
        }
        if (s->HasField(0x3f7a)) {
            unsigned char d = plot;
            plot = s->GetUInt8(0x3f7a, &d) != 0;
        }
        if (ScriptVariableTable::SaveStructHasList(s))
            scriptVariables.ReadFromSave(s, 0, true);
        if (s->HasField(0x3f5d)) {
            int d = 0;
            std::wstring v = s->GetStringById(0x3f5d, &d);
            if (v.size && ((ECBase::ECString&)v).operator!=(&eventScriptName)) {
                (std::wstring&)eventScriptName = v;
                eventScriptSet = 1;
            }
        }
        if (s->HasField(0x3f7f)) {
            int* f = (int*)s->GetField(0x3f7f);
            if (f) {
                if (f[1] == 14) {
                    std::wstring v = s->GetStringById(0x3f7f, &ECBase::ECString(L""));
                    if (v.size)
                        ((Stub*)this)->SetAttribute_0xD4(v);
                } else {
                    LocString v;
                    v = s->GetTlkString(0x3f7f, v);
                    ForScript_SetLocName(v);
                }
            }
        }
        std::wstring res;
        if (s->HasField(3)) {
            int d = 0;
            res = s->GetStringById(3, &d);
        }
        resource = res;
        int d = 0;
        std::wstring tag = s->GetStringById(0x3f5e, &d);
        if (!tag.size)
            tag = res;
        if (((ECBase::ECString&)tag).operator!=(&tagText))
            SetTag(&tag);
        teamId = s->GetRawDword(0x4045, &teamId);
        if (s->HasField(0x3f86))
            interactionRadius = s->GetFloat(0x3f86, &interactionRadius);
        if (g_clientExoApp->GetLoadingData()->loading) {
            if (s->HasField(0x4151)) {
                Gff4::BlockRef list = s->GetStructListField(0x4151);
                if (list.a && list.GetListCount() > 0) {
                    AIMaster* ai = g_clientExoApp->aiMaster;
                    CSCommandHandler* h = ai->commandHandler;
                    for (unsigned i = 0; i < list.GetListCount(); ++i) {
                        Gff4::BlockRef item = list.GetStructListElement(i);
                        if (item.a) {
                            Command* c = ((CommandPool*)h)->New();
                            if (c->Read(0, 0, &item))
                                commandQueue.push_back(c);
                            else
                                h->pool.Release(&c);
                        }
                    }
                }
            }
            if (s->HasField(0x4164) && currentActionQueue) {
                Gff4::BlockRef item = s->GetStructField(0x4164);
                if (item.a)
                    currentActionQueue->Read(&item);
            }
        }
        return 1;
    }
    return 0;
}
