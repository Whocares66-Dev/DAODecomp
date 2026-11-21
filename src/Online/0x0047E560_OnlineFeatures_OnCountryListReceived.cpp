// Candidate for 0x0047E560 OnlineFeatures::OnCountryListReceived. Check: python tools/daocheck.py <this file>

namespace std {
class string {
public:
 int pad; union { char buf[16]; char* ptr; } data; unsigned size_, cap_;
 ~string() { if (cap_ >= 16) operator delete(data.ptr); cap_ = 15; size_ = 0; data.buf[0] = 0; }
 const char* c_str() const { return cap_ >= 16 ? data.ptr : data.buf; }
};
class wstring {
public:
    wstring();
    wstring(const wstring& source);
    wstring(const char* text);
    ~wstring();
    string FUN_004C3AE0();
    int pad; wchar_t buf[8]; unsigned size_, cap_;
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    char pad[8];
    std::wstring text;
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
namespace SmartData { class IAttribute { public:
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
 virtual void vf54(bool);
}; }
class OnlineFeatures {
public:
    virtual void OnCountryListReceived(void* countryList);
    char pad0[0x90];
    SmartData::IAttribute unk94;
    char pad98[0xe6-0x98];
    bool unkE6;
    char padE7[0x6c20-0xe7];
    std::wstring unk6C20;
};

// FUNCTION: 0x0047E560
void OnlineFeatures::OnCountryListReceived(void* countryList)
{
    GuiSystem* gs = 0;
    GUI::GUILogin* gui = 0;
    if (g_clientExoApp != 0) {
        gs = g_clientExoApp->guiSystem;
    }
    if (gs != 0) {
        gui = gs->vf60(0x27);
    }
    if (gui != 0) {
        gui->ClearCountryList();
        gui->ClearLanguageList();
        int count = ((CountryList*)countryList)->GetCount();
        std::wstring selected(*(const std::wstring*)LocString(0x5c05b).GetText());
        int i = 0;
        if (count > 0) {
            do {
                void* entry = ((CountryList*)countryList)->GetEntry(i);
                bool isSel = false;
                if ((*(ECBase::ECString*)&std::wstring((const char*)((char*)entry + 0x80)) == *(ECBase::ECString*)&selected)) isSel = true;
                gui->AddCountryEntry((const char*)((char*)entry + 0x80), entry, isSel);
                i = i + 1;
            } while (i < count);
        }
        gui->FillLanguageList();
        gui->flag308 = true;
    }
    Target* target = FUN_0041E260();
    target->vf40(unk6C20.FUN_004C3AE0().c_str());
    unkE6 = true;
    unk94.vf54(true);
}
