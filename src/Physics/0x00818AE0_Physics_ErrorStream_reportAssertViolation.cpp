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
    static int __stdcall reportAssertViolation(char* param_1, char* param_2, int line);
};
}

// FUNCTION: 0x00818AE0
int __stdcall Physics::ErrorStream::reportAssertViolation(char* param_1, char* param_2, int line)
{
    if (g_physicsReportErrors != 0) {
        std::wstring msg(L"access violation : ");
        msg.append(param_1);
        msg.append(L"(");
        msg.append(param_2);
        msg.append(L" line ");
        msg.FUN_004C3700(line);
        msg.append(L")");
    }
    return 0;
}
