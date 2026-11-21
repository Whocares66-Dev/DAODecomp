// Candidate for 0x006EB850 Journal::HandleMessage_AcceptChantersQuestMessage.

namespace std {
struct wstring {
    char pad[0x1c];
    wstring();
    ~wstring();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class ChanterBoard {
public:
    char pad0[0x58];
};

namespace SmartData {
struct PointerMemberLookup {};
struct NoMemberLookup {};
template<class T, class L = NoMemberLookup, int N = 0x10>
class Attribute {
public:
    T Get();
    virtual void FindMember();
    virtual ~Attribute();
    virtual void HasMember();
    virtual void AddMember();
    virtual void RemoveMember();
    virtual void SetMemberName();
    virtual void GetMemberId();
    virtual void GetMemberName();
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText();
    virtual void GetTextInto();
    virtual void GetText();
    virtual void GetNumber();
    virtual void GetTypeTag();
    virtual void SetFromAttribute();
    virtual void GetMemberCount();
    virtual void CreateMemberIterator();
    virtual void vf48();
    virtual void GetOwner();
    virtual void RefreshData();
    virtual void Set(T);
    int unk4[3];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int unk0; T* first; T* last; T* end;
 unsigned size() const { return first == 0 ? 0 : last-first; }
 T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 T& operator[](unsigned i) { if (i < size()) return std::vector<T>::operator[](i); return s_default; }
};
}


class ChanterEntry {
public:
    char pad0[0xc0];
    SmartData::Attribute<bool> accepted;
    char padD0[0x28];
    int acceptFlag;
};

class PlotManager {
public:
    bool GetPlotGuidByResRef(void* resRef, void* guidOut);
    void SetPlotFlag(void* guid, int flag, bool value, bool callScript, unsigned int owner);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetControlledCreatureId();
};
extern CClientExoApp* g_clientExoApp;

class Journal {
public:
    char pad0[0xe8];
    SmartData::Attribute<ChanterBoard*, SmartData::PointerMemberLookup, 0x10> chanterBoard;
    bool HandleMessage_AcceptChantersQuestMessage(int* message);
};

// FUNCTION: 0x006EB850
bool Journal::HandleMessage_AcceptChantersQuestMessage(int* message)
{
    int count;
    {
        int* arr = (int*)((Stub*)((char*)chanterBoard.Get() + 0x58))->GetAddress_0xC();
        if (arr[1] == 0) {
            count = 0;
        } else {
            count = (arr[2] - arr[1]) >> 2;
        }
    }
    unsigned int idx = message[1];
    if (idx >= (unsigned int)count) return false;
    {
        int* arr2 = (int*)((Stub*)((char*)chanterBoard.Get() + 0x58))->GetAddress_0xC();
        ChanterEntry* entry = (*(ECBase::ECDynArray<ChanterEntry*>*)arr2)[idx];
        if (entry != 0) {
            entry->accepted.Set(true);
            CCParty* party = g_clientExoApp->GetParty();
            if (party != 0 && party->plotManager != 0) {
                PlotManager* pm = party->plotManager;
                std::wstring guid;
                bool ok = pm->GetPlotGuidByResRef(((Stub*)((char*)entry + 0xd0))->GetAddress_0xC(), &guid);
                if (ok) {
                    unsigned int owner = g_clientExoApp->GetControlledCreatureId();
                    pm->SetPlotFlag(&guid, entry->acceptFlag, true, true, owner);
                }
            }
        }
    }
    return true;
}
