#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Adapter for the out-of-line string lifetime routines used by this caller.
// The owned value retains the verified standard string size and alignment.
class StringTemporary {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    void FUN_004C2480(const wchar_t* text);
    void FUN_004C4140(const char* text);
    void FUN_004C0DB0();
public:
    __forceinline StringTemporary(const wchar_t* text) { FUN_004C2480(text); }
    __forceinline StringTemporary(const char* text) { FUN_004C4140(text); }
    __forceinline ~StringTemporary() { FUN_004C0DB0(); }
    __forceinline void* data() { return const_cast<wchar_t*>(((ECBase::ECString*)this)->c_str()); }
    __forceinline unsigned size() { return ((ECBase::ECString*)this)->size(); }
};

class EclipseGame {
public:
    static EclipseGame* Get();
    StringTemporary GetVOLanguageOverride();
    StringTemporary GetLocaleOverride();
};

unsigned int Crc32Wide(void* data, int length);
void* operator new(unsigned int size);

namespace SmartData {
class TokenInner {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Register(ECBase::ECString* name, unsigned int hash);
};
class TokenManager {
public:
    int unk0;
    TokenInner inner4;
    static TokenManager* Get();
    void SetObject(unsigned int hash, void* obj);
};
}

class OptionBlock {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void SetOverride(void* s);
};

class CClientOptions {
public:
    char pad0[0x118];
    OptionBlock block118;
    char pad1[0x140 - 0x118 - sizeof(OptionBlock)];
    OptionBlock block140;
    char pad2[0x57c - 0x140 - sizeof(OptionBlock)];
    char pad3[0x940 - 0x57c];
    CClientOptions();
    static void CreateGlobals(void);
    void LoadFromDragonAgeIni();
    void CopyToSaved(bool keep);
};

extern CClientOptions* g_ClientOptions;
extern CClientOptions* g_ClientOptionsSaved;
extern CClientOptions* g_ClientOptionsDefaults;

// FUNCTION: 0x005EC7A0
void __cdecl CClientOptions::CreateGlobals(void)
{
    g_ClientOptions = new CClientOptions();
    {
        StringTemporary name(L"ClientOptions");
        CClientOptions* obj = g_ClientOptions;
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = Crc32Wide(name.data(), name.size());
        tm->SetObject(h, obj);
        tm->inner4.Register((ECBase::ECString*)&name, h);
    }
    {
        StringTemporary name(L"DebugOptions");
        void* sub = (char*)g_ClientOptions + 0x57c;
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = Crc32Wide(name.data(), name.size());
        tm->SetObject(h, sub);
        tm->inner4.Register((ECBase::ECString*)&name, h);
    }
    g_ClientOptionsSaved = new CClientOptions();
    g_ClientOptionsDefaults = new CClientOptions();
    g_ClientOptions->LoadFromDragonAgeIni();
    bool b;
    {
        StringTemporary s("");
        b = ((ECBase::ECString*)&EclipseGame::Get()->GetVOLanguageOverride())->operator!=((ECBase::ECString*)&s);
    }
    if (b) {
        g_ClientOptions->block140.SetOverride(&EclipseGame::Get()->GetVOLanguageOverride());
    }
    {
        StringTemporary s("");
        b = ((ECBase::ECString*)&EclipseGame::Get()->GetLocaleOverride())->operator!=((ECBase::ECString*)&s);
    }
    if (b) {
        g_ClientOptions->block118.SetOverride(&EclipseGame::Get()->GetLocaleOverride());
    }
    g_ClientOptions->CopyToSaved(false);
}
