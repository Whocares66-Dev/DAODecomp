#define STDWSTRING_GS_BUFFER
#include <LocString.h>

namespace std { template<class T> class vector { public: __declspec(noalias) void push_back(T const& value); }; }

class PlotManager {
public:
    bool GetPlotGuidByResRef(void* resRef, void* guidOut);
    bool GetPlotFlag(void* guid, int flag, char runScript, int owner);
    LocString GetPlotName(void* guid);
    LocString GetFlagJournalText(void* plotGuid, int flagId);
};

class CCParty {
public:
    char pad[0x210];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

namespace SmartData {
template<class T> class Attribute {
public:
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
    virtual void SetValue(T v);
    void* GetAddress_0xC();
};
}

class ChanterEntry {
public:
    ChanterEntry();
    int pad0[0x58 / 4];
    SmartData::Attribute<void*> a58;
    int pad1[(0x8c - 0x58 - 4) / 4];
    SmartData::Attribute<void*> a8c;
    int pad2[(0xc0 - 0x8c - 4) / 4];
    SmartData::Attribute<bool> ac0;
    int pad3[(0xd0 - 0xc0 - 4) / 4];
    SmartData::Attribute<void*> ad0;
    int pad4[(0xf8 - 0xd0 - 4) / 4];
    int acceptFlag;
    int pad5[(0x124 - 0xfc) / 4];
};

namespace SmartData {
class SmartObject {
public:
    ~SmartObject();
    int pad[0x58 / 4];
};
}

class ChanterBoard : public SmartData::SmartObject {
public:
    ~ChanterBoard();
    void AddEntry(void* plotRef, int visibleFlag, int acceptedFlag, bool accepted);
    SmartData::Attribute<void*> field58;
};

struct PlotNameTemp {
    int a;
    int b;
    char raw[0x1c];
    char spare[0x4];
};

// FUNCTION: 0x006F3370
void ChanterBoard::AddEntry(void* plotRef, int visibleFlag, int acceptedFlag, bool accepted)
{
    std::wstring guid;
    PlotManager* pm = g_clientExoApp->GetParty()->plotManager;
    if (pm != 0) {
        if (pm->GetPlotGuidByResRef(plotRef, &guid)) {
            if (pm->GetPlotFlag(&guid, visibleFlag, 0, -1)) {
                ChanterEntry* entry = new ChanterEntry();
                entry->a58.SetValue(&pm->GetPlotName(&guid));
                entry->a8c.SetValue(&pm->GetFlagJournalText(&guid, visibleFlag));
                entry->ad0.SetValue(plotRef);
                entry->ac0.SetValue(accepted);
                entry->acceptFlag = acceptedFlag;
                std::vector<ChanterEntry*>* entries = (std::vector<ChanterEntry*>*)field58.GetAddress_0xC();
                entries->push_back(entry);
                field58.vf9();
            }
        }
    }
}
