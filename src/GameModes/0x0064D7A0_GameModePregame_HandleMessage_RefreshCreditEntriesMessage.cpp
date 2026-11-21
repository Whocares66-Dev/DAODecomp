namespace std {
class wstring {
public:
    wstring(const wchar_t*);
    ~wstring();
    int pad[7];
};
template<class T> class vector {
public:
    vector(const vector&);
    void push_back(const T&);
    void _Tidy();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* capacity;
    unsigned size() const { return first == 0 ? 0 : last-first; }
};
}
namespace ECBase { class ECString { public: char pad[28]; ~ECString() { ((std::wstring*)this)->~wstring(); } operator const std::wstring&() const { return *(const std::wstring*)this; } }; }
class String { public: ECBase::ECString ToLowerAscii(); };
class AddInRecord { public:
    int pad0[7]; String name; char pad20[0x2a4-0x20];
    void* GetLocalizedText();
};
namespace ECBase {
class ECString;
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool);
    static T s_default;
    T& operator[](unsigned i) { return !this->first || i>=this->size() ? s_default : this->first[i]; }
};
}
namespace SmartData {
class NoMemberLookup; class IndexedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute {
public:
    Attribute(void*);
    ~Attribute();
    int pad[10];
};
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AttrS;
class Stub { public: ECBase::ECDynArray<AttrS>* GetAddress_0xC(); int pad[7]; };
class LocString { public:
    LocString(unsigned);
    void* GetText();
    int pad[2]; std::wstring text; int unk24;
};
class EclipseGame { public: static EclipseGame* Get(); std::vector<AddInRecord>* GetAddInManager(); };
namespace ECResMan { class ResMan { public: bool HasResource(const std::wstring&); }; ResMan* Manager(); }
class GameModePregame { public:
    int pad0[0x9c/4]; Stub member9C; ECBase::ECDynArray<std::wstring> memberB8;
    static ECBase::ECString MakeCreditsFileName(const std::wstring&);
    bool HandleMessage_RefreshCreditEntriesMessage(const struct RefreshCreditEntriesMessage& msg);
};
__forceinline void AppendCredit(ECBase::ECDynArray<AttrS>* entries, void* text) { AttrS entry(text); entries->push_back(entry); }
// FUNCTION: 0x0064D7A0
bool GameModePregame::HandleMessage_RefreshCreditEntriesMessage(const struct RefreshCreditEntriesMessage& msg)
{
    ECBase::ECDynArray<AttrS>* entries = member9C.GetAddress_0xC();
    entries->Clear(false);
    ECBase::ECDynArray<std::wstring>* files = &memberB8;
    files->Clear(false);
    AppendCredit(entries, LocString(0x63788).GetText());
    { std::wstring dao(L"dao"); files->push_back(MakeCreditsFileName(dao)); }
    std::vector<AddInRecord> records(*EclipseGame::Get()->GetAddInManager());
    int count = records.size();
    for (int i=0; i<count; ++i) {
        ECBase::ECDynArray<AddInRecord>& addins = (ECBase::ECDynArray<AddInRecord>&)records;
        ECBase::ECString lower = addins[i].name.ToLowerAscii();
        ECBase::ECString filename = MakeCreditsFileName(lower);
        if (ECResMan::Manager()->HasResource(filename)) {
            { AttrS entry(addins[i].GetLocalizedText()); entries->push_back(entry); }
            files->push_back(filename);
        }
    }
    return 1;
}
