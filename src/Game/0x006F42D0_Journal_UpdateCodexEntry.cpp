// Updates a codex description, posts its notification, and raises the script event.
#include <windows.h>
#include <new>

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int pad0;
    T* first;
    T* last;
    unsigned int size();
    __forceinline unsigned count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
struct wstring {
    wchar_t buf[8];
    int pad[3];
    wstring(const wstring& other);
    wstring(const char* text);
    ~wstring();
    int find(const wstring& sub, unsigned int pos);
    wstring substr(unsigned int pos, unsigned int count) const;
};
}

class Stub {
public:
    void* GetAddress_0xC();
    char GetByte_0xC();
};

struct TlkString { int unk0; int flags; };

namespace ECBase {
class ECString;
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < this->count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CodexEntry;

class CodexGroup {
public:
    char pad0[0x8c];
    Stub dirty;   // +0x8C
    CodexEntry* FindEntry(ECBase::ECString* resRef);
};

class CodexEntry {
public:
    char pad0[0x58];
    Stub resRef;  // +0x58 std::wstring
    char pad1[0x80 - 0x59];
    Stub name;    // +0x80 LocString
    char pad2[0xC4 - 0x81];
    Stub locked;  // +0xC4
    void SetDescription(unsigned int index, const TlkString& text, bool markUpdated);
};

class Notifications {
public:
    void AddCodexAlert(unsigned int entry, unsigned int flag);
    void AddUberCodexAlert(ECBase::ECString* resRef, std::wstring* name);
};

class CCParty {
public:
    char pad0[0x330];
    Notifications notifications;  // +0x330
};

namespace SmartData { template<class T> struct Attribute { T Get(); }; }

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int> field_0x4;
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;  // +0x1AC
    CCParty* GetParty();
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int a, unsigned int b, std::wstring* s, int c);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class LocString {
public:
    int unk0;
    int stringId;
    std::wstring* GetText();
};

class CDataArrays {
public:
    char pad0[0x20];
    void SetString(int index, ECBase::ECString* value);
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    int pad28[(0x50 - 0x28)/4];
};

class Journal {
public:
    char pad0[0xBC];
    Stub codexGroups;   // +0xBC
    char pad1[0xF8 - 0xBD];
    Stub codexUpdated;  // +0xF8
    void UpdateCodexEntry(ECBase::ECString* resref, unsigned int flag, const TlkString* text, bool updated, bool notify, bool uber);
};

// FUNCTION: 0x006F42D0
void Journal::UpdateCodexEntry(ECBase::ECString* resref, unsigned int flag, const TlkString* text, bool updated, bool notify, bool uber)
{
    ECBase::ECString* entryResRef = resref;
    const TlkString* description = text;
    ECBase::ECDynArray<CodexGroup*>* list;
    unsigned int i;
    CodexEntry* entry;
    char locked;

    list = (ECBase::ECDynArray<CodexGroup*>*)codexGroups.GetAddress_0xC();
    for (i = 0; i < list->size(); i++) {
        {
            if ((*list)[i] != 0) {
                entry = (*list)[i]->FindEntry(entryResRef);
                if (entry != 0) {
                    locked = entry->locked.GetByte_0xC();
                    entry->SetDescription(flag, *description, updated);
                    if (updated) {
                        *(char*)(*list)[i]->dirty.GetAddress_0xC() = 1;
                        *(char*)this->codexUpdated.GetAddress_0xC() = 1;
                    }
                    if (notify) {
                        CCParty* party = g_clientExoApp->GetParty();
                        if (party != 0) {
                            if (locked == 0) goto normalAlert;
                            {
                                std::wstring copy(*(std::wstring*)entry->resRef.GetAddress_0xC());
                                int pos;
                                {
                                    std::wstring tmp("cod_aow_spellcombo");
                                    pos = copy.find(tmp, 0);
                                }
                                if (pos != -1) {
                                    std::wstring sub = copy.substr(0x12, 0xffffffff);
                                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43445343, &sub, 0);
                                }
                            }
                            if (uber) {
                                party = g_clientExoApp->GetParty();
                                LocString* ls = (LocString*)entry->name.GetAddress_0xC();
                                std::wstring* lt = ls->GetText();
                                party->notifications.AddUberCodexAlert(entryResRef, lt);
                            }
                            else {
normalAlert:
                                party = g_clientExoApp->GetParty();
                                party->notifications.AddCodexAlert((unsigned int)entryResRef, 0);
                            }

                            AIMaster* ai;
                            if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 &&
                                (ai = g_clientExoApp->aiMaster) != 0) {
                                CCModule* mod = g_clientExoApp->GetModule();
                                unsigned int attr = mod->field_0x4.Get();
                                CScriptEvent* ev = new CScriptEvent();
                                ev->type = 0x64;
                                ev->creator = attr;
                                ev->SetString(0, entryResRef);
                                if (locked != 0 && entry->locked.GetByte_0xC() == 0)
                                    ev->SetInteger(0, 1);
                                else
                                    ev->SetInteger(0, 0);
                                LocString* name = (LocString*)entry->name.GetAddress_0xC();
                                ev->SetInteger(1, name->stringId);
                                ev->SetInteger(2, description->flags);
                                ai->AddEventDeltaTime(0, 0, (int)attr, (int)attr, 10, (int)ev);
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
}
