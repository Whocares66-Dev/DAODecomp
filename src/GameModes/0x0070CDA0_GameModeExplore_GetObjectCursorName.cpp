extern "C" void __cdecl _ReadWriteBarrier();
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)



namespace std {
template<> wstring operator+<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >(const wstring&, const wchar_t*);
}

// The executable's concatenation uses an LTCG result-buffer convention.
void DestroyString(std::wstring*);
typedef void (__thiscall *DestroyStringProc)(std::wstring*);
typedef std::wstring& (__thiscall *AssignStringProc)(std::wstring*, const std::wstring&);
struct ConcatTemporary {
    char storage[sizeof(std::wstring)];
    __forceinline ConcatTemporary(const std::wstring& lhs, const wchar_t* rhs, std::wstring*& result) {
        typedef std::wstring (__cdecl *StandardConcat)(const std::wstring&, const wchar_t*);
        typedef std::wstring* (__thiscall *ConcatProc)(const std::wstring&, void*, const wchar_t*);
        result = ((ConcatProc)(StandardConcat)&std::operator+)(lhs, storage, rhs);
    }
    __forceinline ~ConcatTemporary() { ((DestroyStringProc)&DestroyString)((std::wstring*)storage); }
};
__forceinline const std::wstring& ConcatValue(const ConcatTemporary&, std::wstring* const& result) {
    return *result;
}

class CCPlaceable;
class CCCreature;
class GameObject;

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CCCreature {
public:
    char pad0[0x4f8];
    Stub sub4f8;
    char pad1[0xc94 - 0x4f9];
    unsigned char unkC94;
    bool CanPerformPlaceableAction(CCPlaceable* placeable);
};

class CCParty {
public:
    unsigned GetCommonEffectFlags();
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetControlledCreature();
};
extern CClientExoApp* g_clientExoApp;

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};






extern CRules* g_rules;

class GameObject {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual CCCreature* vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual CCPlaceable* vf9();
    int pad4[4];
    unsigned char type14;
    unsigned char pad15[3];
};
class CCPlaceable : public GameObject {
public:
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
    virtual unsigned short GetAction(int which);
    char pad18[0x42c - 0x18];
    unsigned char field42c;
};

class GameModeExplore {
public:
    static int GetPrimaryActionKind(GameObject* object);
    static int GetSecondaryActionKind(void* object);
    static void GetObjectCursorName(GameObject* volatile obj, ECBase::ECString* out);
};

// FUNCTION: 0x0070CDA0
void GameModeExplore::GetObjectCursorName(GameObject* volatile obj, ECBase::ECString* out)
{
    ECBase::ECString* str = out;
    str->Assign(L"standard");
    GameObject* self = obj;
    int key;
    unsigned char t = self->type14;
    if (t == 6) {
        GameObject* object = self;
        CCCreature* creature = (CCCreature*)object->vf4();
        obj = (GameObject*)0x32;
        bool down = Input::Get()->IsDown((int*)&obj);
        int action;
        if (!down) {
            action = GetPrimaryActionKind(object);
        } else {
            action = GetSecondaryActionKind(object);
        }
        if (action == 4) {
            unsigned flags = 0;
            if (g_clientExoApp->GetParty() != 0) {
                flags = g_clientExoApp->GetParty()->GetCommonEffectFlags();
            }
            if (flags & 4) {
                out->Assign(L"standard");
            } else {
                out->Assign(L"attack");
            }
        } else if (action == 3) {
            if (creature->unkC94 == 0) {
                out->Assign(L"converse");
            } else {
                out->Assign(L"examine");
            }
        } else if (action == 8) {
            out->Assign(L"chest");
        } else {
            if (creature->sub4f8.GetByte_0xC()) { out->Assign(L"standard"); _ReadWriteBarrier(); } else if (action == -1) { _ReadWriteBarrier(); out->Assign(L"invalid"); } else { out->Assign(L"standard"); _ReadWriteBarrier(); }
        }
    } else if (t == 0xa) {
        CCPlaceable* p = self->vf9();
        if (p->field42c != 0) {
            unsigned short a = p->GetAction(0);
            obj = (GameObject*)0x32;
            bool down = Input::Get()->IsDown((int*)&obj);
            C2DASource* table;
            unsigned columnHash;
            unsigned short act;
            if (!down) {
                table = g_rules->gdaStore->FindTable(100);
                CCCreature* cr = (CCCreature*)g_clientExoApp->GetControlledCreature();
                bool ok = cr->CanPerformPlaceableAction(p);
                if (ok) {
                    table->GetStringByRowId(a, 0x4f6f860f, out);
                } else {
                    table->GetStringByRowId(a, 0xd930276d, out);
                }
                columnHash = 0;
                act = a;
                table = 0;
            } else {
                act = p->GetAction(1);
                table = g_rules->gdaStore->FindTable(100);
                columnHash = 0x4f6f860f;
            }
            if (down) table->GetStringByRowId(act, columnHash, out);
        }
    }
    if (str->operator==(L"standard")) {
        obj = (GameObject*)0x49;
        if (Input::Get()->IsDown((int*)&obj)) {
            std::wstring* result;
            union {
                std::wstring& (std::wstring::*member)(const std::wstring&);
                AssignStringProc proc;
            } assignment;
            assignment.member = &std::wstring::operator=;
            assignment.proc(str, ConcatValue(ConcatTemporary(*str, L"_pressed", result), result));
        }
    }
}

