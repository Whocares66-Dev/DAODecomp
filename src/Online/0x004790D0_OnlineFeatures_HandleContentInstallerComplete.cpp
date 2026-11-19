// Candidate for 0x004790D0 OnlineFeatures::HandleContentInstallerComplete.

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    int size;
    unsigned int cap;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

namespace EngineServices {
    void* Get();
    void* GetLog();
}

namespace Stub {
    bool ReturnFalse();
}

namespace ECBase {
namespace ECString {
    void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

extern unsigned int __security_cookie;

class OnlineFeatures {
public:
    void HandleContentInstallerComplete(void* uid, int error);
};

// FUNCTION: 0x004790D0
void OnlineFeatures::HandleContentInstallerComplete(void* uid, int error)
{
    if (error != 0) {
        std::wstring msg;
        std::wstring* u = (std::wstring*)uid;
        const wchar_t* s;
        if (u->cap >= 8) {
            s = u->u.ptr;
        } else {
            s = (const wchar_t*)&u->u;
        }
        ECBase::ECString::Format(&msg, (unsigned short*)L"OnlineFeatures::HandleContentInstallerComplete() Error! UID:[%ls] Error:[%d]", s, error);
        bool bVar1 = Stub::ReturnFalse();
        if (!bVar1) {
            void* eng = EngineServices::Get();
            if (eng != 0) {
                const wchar_t* m;
                if (msg.cap >= 8) {
                    m = msg.u.ptr;
                } else {
                    m = (const wchar_t*)&msg.u;
                }
                ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x1c5f, 0x2e, m);
            }
        }
    }
}
