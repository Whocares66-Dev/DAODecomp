// Candidate for 0x0047E560 OnlineFeatures::OnCountryListReceived. Check: python tools/daocheck.py <this file>

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Preserve the game's out-of-line string lifetime and conversion operations.
class StringTemporary_FUN_004C2510 {
    int pad; wchar_t buffer[8]; unsigned size, capacity;
    void FUN_004C2510(const std::wstring&);
    ECBase::ECString* FUN_004C4140(const char*);
    void FUN_004C0DB0();
public:
    StringTemporary_FUN_004C2510(const std::wstring& value);
    __forceinline StringTemporary_FUN_004C2510() {}
    __forceinline ECBase::ECString* Init(const char* value) { return FUN_004C4140(value); }
    __forceinline ~StringTemporary_FUN_004C2510() { FUN_004C0DB0(); }
};
class NarrowStringTemporary_FUN_004C4140 {
    int pad; wchar_t buffer[8]; unsigned size, capacity;
    void FUN_004C0DB0();
public:
    NarrowStringTemporary_FUN_004C4140(const char*);
    __forceinline ~NarrowStringTemporary_FUN_004C4140() { FUN_004C0DB0(); }
};
struct StringOperations {
    std::string FUN_004C3AE0();
};
#pragma strict_gs_check(on)

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    char pad[8];
    StringTemporary_FUN_004C2510 text;
    int tail;
};

class CountryList {
public:
    virtual int GetCount();
    virtual void* GetEntry(int index);
};

namespace GUI {
class GUILogin {
public:
    void ClearCountryList();
    void ClearLanguageList();
    void AddCountryEntry(const char* code, void* entry, bool select);
    void FillLanguageList();
    char pad0[0x308];
    bool flag308;
};
}

class GuiSystem {
public:
    virtual void vf00();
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
    virtual GUI::GUILogin* vf60(int id);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class Target {
public:
 virtual void vf00();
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
 virtual void vf40(const char*);
};
Target* FUN_0041E260();
namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void Set(T value);
    int storage[3];
};
}
class OnlineFeatures {
public:
    virtual void OnCountryListReceived(void* countryList);
    char pad0[0x90];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk94;
    char padA4[0xe6-0xa4];
    bool unkE6;
    char padE7[0x6c20-0xe7];
    ECBase::ECString unk6C20;
};

// FUNCTION: 0x0047E560
void OnlineFeatures::OnCountryListReceived(void* countryList)
{
    GUI::GUILogin* gui = 0;
    GuiSystem* gs = 0;
    CountryList* countries = (CountryList*)countryList;
    if (g_clientExoApp != 0) {
        gs = g_clientExoApp->guiSystem;
    }
    if (gs != 0) {
        gui = gs->vf60(0x27);
    }
    if (gui != 0) {
        gui->ClearCountryList();
        gui->ClearLanguageList();
        int count = countries->GetCount();
        StringTemporary_FUN_004C2510 selected(*(const std::wstring*)LocString(0x5c05b).GetText());
        int i = 0;
        if (count > 0) {
            do {
                const char* code;
                void* entry = countries->GetEntry(i);
                code = (const char*)((char*)entry + 0x80);
                bool isSel = false;
                if ((*(ECBase::ECString*)&NarrowStringTemporary_FUN_004C4140(code) == *(ECBase::ECString*)&selected)) isSel = true;
                gui->AddCountryEntry(code, entry, isSel);
                i = i + 1;
            } while (i < count);
        }
        gui->FillLanguageList();
        gui->flag308 = true;
    }
    Target* target = FUN_0041E260();
    target->vf40(((StringOperations*)&unk6C20)->FUN_004C3AE0().c_str());
    unkE6 = true;
    unk94.Set(true);
}

