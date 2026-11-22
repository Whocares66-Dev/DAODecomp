namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    int len, cap;
    wstring(const char*);
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const char* text) : std::wstring(text) {}
    bool operator==(const ECString&);
};
}
class String : public ECBase::ECString {
public:
    String(const std::wstring& s) : ECBase::ECString(*(const ECBase::ECString*)&s) {}
    std::wstring ToUpperAscii();
    using std::wstring::operator=;
};
class Stub { public: void* GetAddress_0xC(); };
class CClientOptions { public: char pad[0x118]; Stub locale; };
extern CClientOptions* g_ClientOptions;
extern const char* g_localeCodes[];
class OnlineFeatures { public: static const char* GetLocaleLanguageCode(); };
// FUNCTION: 0x004791B0
const char* OnlineFeatures::GetLocaleLanguageCode()
{
    String s(*(std::wstring*)g_ClientOptions->locale.GetAddress_0xC());
    s = s.ToUpperAscii();
    if (s == ECBase::ECString("EN-US")) return g_localeCodes[0];
    if (s == ECBase::ECString("FR-FR")) return g_localeCodes[8];
    if (s == ECBase::ECString("DE-DE")) return g_localeCodes[9];
    if (s == ECBase::ECString("PL-PL")) return g_localeCodes[16];
    if (s == ECBase::ECString("RU-RU")) return g_localeCodes[19];
    if (s == ECBase::ECString("IT-IT")) return g_localeCodes[12];
    if (s == ECBase::ECString("ES-ES")) return g_localeCodes[20];
    if (s == ECBase::ECString("HU-HU")) return g_localeCodes[11];
    if (s == ECBase::ECString("CS-CZ")) return g_localeCodes[4];
    return g_localeCodes[0];
}
