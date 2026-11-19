extern unsigned char g_physicsReportErrors;

namespace std {
struct wstring {
    wchar_t buf[8];
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wstring(const wchar_t* s);
    wstring(const char* s);
    ~wstring();
    void append(const wstring& other);
    void append(const wchar_t* s);
    void FUN_004C3700(int v);
};
}

namespace Physics {
class ErrorStream {
public:
    static void __stdcall reportError(int code, char* param_2, char* param_3, long param_4);
};
}

// FUNCTION: 0x00818870
void __stdcall Physics::ErrorStream::reportError(int code, char* param_2, char* param_3, long param_4)
{
    if (g_physicsReportErrors != 0) {
        std::wstring msg(L"");
        msg.append(param_3);
        msg.append(L" (");
        msg.FUN_004C3700(param_4);
        msg.append(L") :");
        switch (code) {
        case 1: msg.append(L"Invalid Parameter"); break;
        case 2: msg.append(L"Invalid Operation"); break;
        case 3: msg.append(L"Out of Memory"); break;
        case 4: msg.append(L"Internal Error"); break;
        default: msg.append(L"Unknown Error"); break;
        case 0x6b: msg.append(L"Assertion"); break;
        case 0xcd: msg.append(L"DB Info"); break;
        case 0xce: msg.append(L"DB Warning"); break;
        case 0xd0: msg.append(L"DB Print"); break;
        }
        msg.append(L": ");
        msg.append(param_2);
    }
}
