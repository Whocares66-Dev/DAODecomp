#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
struct StringRef { const ECBase::ECString* ptr; };
extern ECBase::ECString* __fastcall FUN_004C2AB0(ECBase::ECString* dest, StringRef source);
class String : public ECBase::ECString {
public:
    String(const ECBase::ECString& s) : ECBase::ECString(*(const ECBase::ECString*)&s) {}
    ~String();
    String ToUpperAscii();
    String& operator=(const String& s) {
        StringRef source = { &s };
        FUN_004C2AB0(this, source);
        return *this;
    }
};
class LocaleString {
    __declspec(align(4)) char storage[sizeof(ECBase::ECString)];
    ECBase::ECString* FUN_004C4140(const char*);
public:
    LocaleString(const char* s) { FUN_004C4140(s); }
    ~LocaleString() { value().~ECString(); }
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
};
#pragma strict_gs_check(on)
class Stub { public: void* GetAddress_0xC(); };
class CClientOptions { public: char pad[0x118]; Stub locale; };
extern CClientOptions* g_ClientOptions;
extern const char* g_localeCodes[];
class OnlineFeatures { public: static const char* GetLocaleLanguageCode(); };
// FUNCTION: 0x004791B0
const char* OnlineFeatures::GetLocaleLanguageCode()
{
    String s(*(ECBase::ECString*)g_ClientOptions->locale.GetAddress_0xC());
    s = s.ToUpperAscii();
    if (s == LocaleString("EN-US").value()) return g_localeCodes[0];
    if (s == LocaleString("FR-FR").value()) return g_localeCodes[8];
    if (s == LocaleString("DE-DE").value()) return g_localeCodes[9];
    if (s == LocaleString("PL-PL").value()) return g_localeCodes[16];
    if (s == LocaleString("RU-RU").value()) return g_localeCodes[19];
    if (s == LocaleString("IT-IT").value()) return g_localeCodes[12];
    if (s == LocaleString("ES-ES").value()) return g_localeCodes[20];
    if (s == LocaleString("HU-HU").value()) return g_localeCodes[11];
    if (s == LocaleString("CS-CZ").value()) return g_localeCodes[4];
    return g_localeCodes[0];
}




