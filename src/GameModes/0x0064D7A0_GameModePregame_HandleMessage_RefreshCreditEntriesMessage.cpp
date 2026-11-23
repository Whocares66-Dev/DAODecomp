#define DAO_EXTERNAL_WSTRING_OPERATIONS
#define DAO_CREDITS_WSTRING_OPERATIONS
#include "ECBase/ECString.h"
#include "AddInRecord.h"

namespace SmartData {
class NoMemberLookup; class IndexedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute {
public:
    Attribute(void*);
    ~Attribute();
    int pad[10];
};
}
namespace std {
template<> class vector<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>, allocator<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > > {
public:
    void push_back(const SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>&);
    int pad[4];
};
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AttrS;
class LocString { public:
    LocString(unsigned);
    void* GetText();
    int pad[2]; std::wstring text; int unk24;
};
namespace ECResMan { class ResMan { public: bool HasResource(const std::wstring&); }; ResMan* Manager(); }
class GameModePregame { public:
    int pad0[0x9c/4]; Stub member9C; char pad9D[27]; ECBase::ECDynArray<std::wstring> memberB8;
    static ECBase::ECString MakeCreditsFileName(const std::wstring&);
    bool HandleMessage_RefreshCreditEntriesMessage(const struct RefreshCreditEntriesMessage& msg);
};
__forceinline void AppendCredit(ECBase::ECDynArray<AttrS>* entries, void* text) { AttrS entry(text); entries->push_back(entry); }
// FUNCTION: 0x0064D7A0
bool GameModePregame::HandleMessage_RefreshCreditEntriesMessage(const struct RefreshCreditEntriesMessage& msg)
{
    ECBase::ECDynArray<AttrS>* entries = (ECBase::ECDynArray<AttrS>*)member9C.GetAddress_0xC();
    entries->Clear(false);
    ECBase::ECDynArray<std::wstring>* files = &memberB8;
    files->Clear(false);
    AppendCredit(entries, LocString(0x63788).GetText());
    { std::wstring dao(L"dao"); files->push_back(MakeCreditsFileName(dao)); }
    std::vector<AddInRecord> records(*EclipseGame::Get()->GetAddInManager());
    int count = records.size();
    for (int i=0; i<count; ++i) {
        ECBase::ECDynArray<AddInRecord>& addins = (ECBase::ECDynArray<AddInRecord>&)records;
        ECBase::ECString lower = ((String&)addins[i].w1c).ToLowerAscii();
        ECBase::ECString filename = MakeCreditsFileName(lower);
        if (ECResMan::Manager()->HasResource(filename)) {
            { AttrS entry(addins[i].GetLocalizedText()); entries->push_back(entry); }
            files->push_back(filename);
        }
    }
    return 1;
}
