#define WIN32_LEAN_AND_MEAN
#include <windows.h>

struct in_addr { union { struct { unsigned char s_b1, s_b2, s_b3, s_b4; } S_un_b; struct { unsigned short s_w1, s_w2; } S_un_w; unsigned long S_addr; } S_un; };
extern "C" __declspec(dllimport) char* __stdcall inet_ntoa(struct in_addr in);
extern "C" __declspec(dllimport) int __stdcall gethostname(char* name, int namelen);
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short version, void* data);
extern "C" __declspec(dllimport) int __stdcall WSACleanup(void);

struct hostent_stub {
    char* h_name;
    char** h_aliases;
    short h_addrtype;
    short h_length;
    char** h_addr_list;
};
extern "C" __declspec(dllimport) hostent_stub* __stdcall gethostbyname(const char* name);

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const char* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

class CNetLayerInternal {
public:
    void* GetLocalHostAddressString();
};

// FUNCTION: 0x00A44020
void* CNetLayerInternal::GetLocalHostAddressString()
{
    static std::wstring s_text;
    ((ECBase::ECString*)&s_text)->Assign(L"");
    int started = 0;
    char buf[256];
    struct { char pad[0x190]; } wsa;
    if (gethostname(buf, 0xff) != 0) {
        if (WSAStartup(2, &wsa) != 0)
            return &s_text;
        started = 1;
        if (gethostname(buf, 0xff) != 0)
            return &s_text;
    }
    {
        hostent_stub* h = gethostbyname(buf);
        if (h != 0) {
            char* text = inet_ntoa(*(struct in_addr*)h->h_addr_list[0]);
            std::wstring tmp(text);
            s_text = tmp;
        }
    }
done:
    if (started)
        WSACleanup();
    return &s_text;
}
