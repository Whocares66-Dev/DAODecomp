namespace ECBase {
class ECString {
public:
    bool operator==(const wchar_t* text);
};
}

namespace std {
class wstring : public ECBase::ECString {
public:
    wchar_t pad[14];
    wstring(const wstring& other);
    void* operator=(const wstring& source);
    ~wstring();
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

class Stub {
public:
    void* GetAddress_0xC();
};

struct CClientOptions {
    char pad0[0x118];
    Stub stub118;
};
extern CClientOptions* g_ClientOptions;

struct PrereqItem;

class AddInRecord {
public:
    std::wstring w00;
    std::wstring w1c;
    std::wstring w38;
    std::wstring w54;
    std::wstring w70;
    std::wstring w8c;
    std::wstring wa8;
    std::wstring wc4;
    std::wstring we0;
    std::wstring wfc;
    std::wstring w118;
    std::wstring w134;
    int pad150;
    int sortKey;
    int pad158;
    unsigned char pad15c;
    unsigned char pad15d;
    unsigned char b15e;
    unsigned char b15f;
    unsigned char b160;
    unsigned char pad161;
    unsigned char pad162;
    unsigned char pad163;
    int i164;
    int pad168;
    unsigned char b16c;
    unsigned char pad16d;
    unsigned char pad16e;
    unsigned char pad16f;
    int pad170;
    unsigned char b174;
    unsigned char b175;
    unsigned char b176;
    unsigned char b177;
    int i178;
    std::wstring w17c;
    std::wstring w198;
    std::wstring w1b4;
    std::wstring w1d0;
    std::wstring w1ec;
    std::wstring w208;
    std::wstring w224;
    std::wstring w240;
    std::wstring w25c;
    std::wstring w278;
    int pad2a4[0];
    void* GetLocalizedText();
};

// FUNCTION: 0x005EDEE0
void* AddInRecord::GetLocalizedText()
{
    std::wstring s(*(std::wstring*)g_ClientOptions->stub118.GetAddress_0xC());
    s = ((String*)&s)->ToLowerAscii();
    if (s == L"fr-fr") return &this->w198;
    if (s == L"it-it") return &this->w1b4;
    if (s == L"de-de") return &this->w1d0;
    if (s == L"es-es") return &this->w1ec;
    if (s == L"pl-pl") return &this->w208;
    if (s == L"ru-ru") return &this->w224;
    if (s == L"pseudo") return &this->w240;
    if (s == L"cs-cz") return &this->w25c;
    if (s == L"hu-hu") return &this->w278;
    return &this->w17c;
}
