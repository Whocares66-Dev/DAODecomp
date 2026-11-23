#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
class LocString {
public:
    int resolved; int stringId; ECBase::ECString text; char flags[4];
};

class Tutorial;
namespace std {
template<class T> class vector<T, allocator<T> > {
public:
    int unk0;
    T* begin;
    T* end;
    unsigned size();
    void push_back(const T& value);
};
}
namespace ECBase {
template<class T> class ECDynArray;
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
 static __forceinline T& Element(T*& p,unsigned i) { return p[i]; }
    void InsertAt(const T& value, unsigned index);
    __forceinline T& operator[](unsigned i) {
        unsigned n = this->begin ? (unsigned)(this->end-this->begin) : 0; if(i<n) { T*& p = this->begin; return Element(p,i); } return s_default;
    }
};
}
class Tutorial {
public:
    char pad[0xe8];
    Tutorial(void* title, void* text, void* codex);
};
class PlotManager {
public:
    LocString GetPlotName(void* guid);
    LocString GetFlagJournalText(void* guid, int flag);
    bool GetPlotAllowPausing(void* guid);
    ECBase::ECString GetPlotResRef(void* guid);
};
class CCParty { public: char pad[0x210]; PlotManager* plotManager; };
class Window {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void Hide();
    char pad[0xbc-4]; unsigned char hidden;
};
class IGUISystem {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual Window* GetWindow(int id);
};
class CClientExoApp {
public:
    char pad[0x158]; IGUISystem* guiSystem;
    CCParty* GetParty(); int GetGameMode(); void SetPaused(int, int);
};
extern CClientExoApp* g_clientExoApp;
class Stub { public: void* GetAddress_0xC(); };
namespace SmartData {
struct IndexedPointerMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void NotifyObservers();
    char pad[0x18];
};
}
class TutorialControl {
public:
    char pad0[0x58];
    SmartData::Attribute<ECBase::ECDynArray<Tutorial*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr58;
    char pad1[0x10]; unsigned char b84;
    __forceinline void InsertTutorial(Tutorial* tut, ECBase::ECString& resRef, unsigned index);
    void AddTutorial(ECBase::ECString guid, int flag);
};
__forceinline void TutorialControl::InsertTutorial(Tutorial* tut, ECBase::ECString& resRef, unsigned index) {
    ECBase::ECDynArray<Tutorial*>* arr = (ECBase::ECDynArray<Tutorial*>*)((Stub*)&attr58)->GetAddress_0xC();
    if (((std::vector<unsigned int>*)arr)->size() > 0) {
        do {
            if (((ECBase::ECString*)((Stub*)((char*)(*arr)[index] + 0xc0))->GetAddress_0xC())->operator!=(&resRef)) { ((ECBase::ECDynArray<void*>*)arr)->InsertAt((void*&)tut, index); return; }
            ++index;
        } while (index < ((std::vector<unsigned int>*)arr)->size());
    }
    arr->push_back(tut);
}
#pragma inline_depth(1)
// FUNCTION: 0x00693F10
void TutorialControl::AddTutorial(ECBase::ECString guid, int flag)
{
    unsigned index = 0;
    PlotManager* pm = g_clientExoApp->GetParty()->plotManager;
    if (pm) {
        LocString name = pm->GetPlotName(&guid);
        LocString text = pm->GetFlagJournalText(&guid, flag);
        bool allow = pm->GetPlotAllowPausing(&guid);
        ECBase::ECString resRef = pm->GetPlotResRef(&guid);
        InsertTutorial(new Tutorial(&name, &text, &resRef), resRef, index);
        attr58.NotifyObservers();
        Window* w = g_clientExoApp->guiSystem->GetWindow(0x1e);
        if (w && !w->hidden) w->Hide();
        if (allow) {
            int mode = g_clientExoApp->GetGameMode();
            if (mode == 0 || mode == 1) { b84 = 1; g_clientExoApp->SetPaused(1, 0); }
        }
    }
}





