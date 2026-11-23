#include "ECBase/ECString.h"
#include <vector>

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const T&);
    ~Attribute();
    int pad[10];
};
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                            SmartData::InternalStorage, SmartData::ObserverNotification> AttrS;

class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii();
};

class AddInRecord {
public:
    AddInRecord(const AddInRecord&);
    ~AddInRecord();
    const ECBase::ECString& GetLocalizedText();

    int pad0[0x1c / 4];
    String uid;
    int pad38[(0x2A4 - 0x38) / 4];
};

// These vector operations are out of line in the game.
template<> std::vector<AddInRecord>::vector(const std::vector<AddInRecord>&);
template<> std::vector<AddInRecord>::~vector();
template<> void std::vector<AttrS>::push_back(const AttrS&);
template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool);
    static T s_default;
    T& operator[](unsigned i) {
        return !this->_Myfirst || i >= this->size() ? s_default : this->_Myfirst[i];
    }
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
    ECBase::ECDynArray<AddInRecord>* GetAddInManager();
};

class LocString {
public:
    LocString(unsigned);
    const ECBase::ECString& GetText();
    int pad[2];
    ECBase::ECString text;
    int unk24;
};

namespace ECResMan {
class ResMan {
public:
    bool HasResource(const ECBase::ECString&);
};
ResMan* Manager();
}

class Stub {
public:
    ECBase::ECDynArray<AttrS>* GetAddress_0xC();
};

class GameModePregame {
public:
    int pad0[0x9c / 4];
    Stub member9C;
    char pad9D[27];
    ECBase::ECDynArray<ECBase::ECString> memberB8;

    static ECBase::ECString MakeCreditsFileName(const ECBase::ECString&);
    bool HandleMessage_RefreshCreditEntriesMessage(const struct RefreshCreditEntriesMessage& msg);
};

__forceinline void AppendCredit(ECBase::ECDynArray<AttrS>* entries, const ECBase::ECString& text)
{
    AttrS entry(text);
    entries->push_back(entry);
}

__forceinline void AppendCreditsFile(ECBase::ECDynArray<ECBase::ECString>* files, const ECBase::ECString& name)
{
    files->push_back(GameModePregame::MakeCreditsFileName(name));
}

// FUNCTION: 0x0064D7A0
bool GameModePregame::HandleMessage_RefreshCreditEntriesMessage(const struct RefreshCreditEntriesMessage& msg)
{
    ECBase::ECDynArray<AttrS>* entries = member9C.GetAddress_0xC();
    entries->Clear(false);
    ECBase::ECDynArray<ECBase::ECString>* files = &memberB8;
    files->Clear(false);
    AppendCredit(entries, LocString(0x63788).GetText());
    AppendCreditsFile(files, L"dao");

    ECBase::ECDynArray<AddInRecord> records(*EclipseGame::Get()->GetAddInManager());
    int count = records.size();
    for (int i = 0; i < count; ++i) {
        ECBase::ECString lower = records[i].uid.ToLowerAscii();
        ECBase::ECString filename = MakeCreditsFileName(lower);
        if (ECResMan::Manager()->HasResource(filename)) {
            AppendCredit(entries, records[i].GetLocalizedText());
            files->push_back(filename);
        }
    }
    return true;
}
