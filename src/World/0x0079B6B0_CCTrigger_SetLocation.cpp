// best attempt, score 102 (0 = match), Claude Sonnet (subscription): Best score 102 (best.cpp): all instructions and calls line up (275 bytes). Remaining diffs: (1) original has NO extra local (no push ecx; add esp,0xc at end): the EH temp for the raw operator_new result lives in the parameter slot [esp+0x20], the same slot as the push_back temp; mine always allocates a separate local at [esp+0x10] for the new-temp (frame +4, state var at 0x1c, ret add esp 0x10). (2) original loads spawnHandled into eax then test eax,eax; `int handled = this->spawnHandled; if (!handled)` reproduces that (kept in candidate, score 243 there only because of the slot shift). Tried: param copy + area reused as Get temp / event temp (v1), ev as function-scope var shared with Get temp, placement new + operator_new (drops EH, worse), Get() passed directly to push_back, ev typed pun. Suspect original source makes the new-temp coincide with an address-taken variable that is the parameter slot (Ghidra shows param_1 = raw new, pvVar3 = ctor result); could not reproduce a way to get the compiler to reuse the param slot for the new temp.
// Candidate for 0x0079B6B0 CCTrigger::SetLocation.

void* operator_new(unsigned int size);

namespace SmartData {
class Attribute {
public:
    int pad[4];
    void* Get();
};
}

class CScriptEvent {
public:
    CScriptEvent();
    int pad0[8];
    int field20;
    int pad1[(0x50 - 0x24) / 4];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    int pad[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

namespace std {
template<class T> class vector {
public:
    __declspec(noalias) void push_back(const T& v);
};
}

class CCArea;

class CCObject {
public:
    void SetLocation(CCArea* area, void* position, int flag);
    int IsEventEnabled(unsigned int key);
};

class CCArea {
public:
    int pad[0x1c0 / 4];
    std::vector<CCArea*> list1c0;
};

class CCTrigger {
public:
    virtual ~CCTrigger();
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
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void SetLocation(CCArea* area, void* position, int flag);
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual void vf1C0();
    virtual void vf1C4();
    virtual void vf1C8();
    virtual int vf1CC();
    virtual int vf1D0();
    virtual int vf1D4();
    virtual int vf1D8();

    SmartData::Attribute attr4;
    int pad1[(0x500 - 0x14) / 4];
    int spawnHandled;
};

// FUNCTION: 0x0079B6B0
void CCTrigger::SetLocation(CCArea* area, void* position, int flag)
{
    if (area != 0) {
        if (this->vf1D4() == 0) {
            if (this->vf1D8() == 0) {
                void* id = this->attr4.Get();
                area->list1c0.push_back((CCArea*)id);
            }
        }
        int handled = this->spawnHandled;
        if (!handled) {
            if (((CCObject*)this)->IsEventEnabled(3) == 1) {
                CScriptEvent* ev = new CScriptEvent();
                ev->field20 = 3;
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)this->attr4.Get(), (int)this->attr4.Get(), 10, (int)ev);
            }
        }
        this->spawnHandled = 1;
        ((CCObject*)this)->SetLocation(area, position, flag);
    }
}

