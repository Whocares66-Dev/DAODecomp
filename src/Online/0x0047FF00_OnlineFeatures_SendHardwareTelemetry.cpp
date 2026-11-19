#include <windows.h>
#include <psapi.h>
namespace ECBase { class ECString; }
namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t*);
    wstring(long);
    wstring(int (*get)());
    wstring(unsigned long);
    wstring(double);
    ~wstring();
    unsigned find(wchar_t, unsigned) const;
    wstring& operator=(const wstring&);
};
}
namespace ECBase {
class ECString {
public:
    void FromLong(long, const wchar_t*);
    void FromUnsignedLong(unsigned long, const wchar_t*);
    void FromDouble(double, const wchar_t*);
    std::wstring Left(unsigned);
    static void __cdecl Format(void*, const wchar_t*, ...);
};
}
inline std::wstring::wstring(long n) { ((ECBase::ECString*)this)->FromLong(n, 0); }
inline std::wstring::wstring(unsigned long n) { ((ECBase::ECString*)this)->FromUnsignedLong(n, 0); }
inline std::wstring::wstring(double n) { ((ECBase::ECString*)this)->FromDouble(n, 0); }
class Stub { public: long GetDword_0x0(); };
inline std::wstring::wstring(int (*get)()) { ((ECBase::ECString*)this)->FromLong(((Stub*)get())->GetDword_0x0(), 0); }
class EngineServices { public: static int GetBuildVersion(); };
class ScriptBackend { public: void ForScript_SendOnlineTelemetry(unsigned, unsigned, std::wstring*, int); };
namespace D3DDriver { class D3DGraphicsDriverManager { public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual unsigned GetDword_0x8C();
    static D3DGraphicsDriverManager* Get();
}; }
namespace SmartData { class Attribute { public: int Get(); char pad[16]; }; }
class CClientOptions { public: char pad[0x420]; SmartData::Attribute unk420; SmartData::Attribute unk430; };
extern CClientOptions* g_ClientOptions;
class SoundManager { public: static SoundManager* Get(); bool GetSpeakerModeName(void*); };
class OnlineFeatures { public: void SendHardwareTelemetry(); };
// FUNCTION: 0x0047FF00
void OnlineFeatures::SendHardwareTelemetry() {
    std::wstring version(EngineServices::GetBuildVersion);
    {
    PROCESS_MEMORY_COUNTERS counters;
    ((ScriptBackend*)this)->ForScript_SendOnlineTelemetry(0x47414d45, 0x47564552, &version, 0);
    HKEY key;
    DWORD size = 256, type = 1;
    wchar_t data[256];
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, 1, &key) == 0) {
        LONG result = RegQueryValueExW(key, L"~MHz", 0, &type, (BYTE*)data, &size);
        RegCloseKey(key);
        if (result == 0 && size - 1 <= 255) {
            unsigned mhz = *(DWORD*)data;
            std::wstring text;
            ECBase::ECString::Format(&text, L"%u", mhz);
            ((ScriptBackend*)this)->ForScript_SendOnlineTelemetry(0x48445752, 0x48435055, &text, 0);
        }
    }
    size = 256;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\DirectX", 0, 1, &key) == 0) {
        type = 1;
        LONG result = RegQueryValueExW(key, L"Version", 0, &type, (BYTE*)data, &size);
        RegCloseKey(key);
        if (result == 0 && size - 1 <= 255) {
            std::wstring text((wchar_t*)data);
            ((ScriptBackend*)this)->ForScript_SendOnlineTelemetry(0x48445752, 0x48445856, &text, 0);
        }
    }
    unsigned gpu = D3DDriver::D3DGraphicsDriverManager::Get()->GetDword_0x8C();
    if (gpu > 0) {
        std::wstring text((unsigned long)gpu);
        ((ScriptBackend*)this)->ForScript_SendOnlineTelemetry(0x48445752, 0x48475055, &text, 0);
    }
    CClientOptions* options = g_ClientOptions;
    if (options) {
        int width = options->unk420.Get();
        int height = options->unk430.Get();
        std::wstring text;
        ECBase::ECString::Format(&text, L"%ix%i", width, height);
        ((ScriptBackend*)this)->ForScript_SendOnlineTelemetry(0x48445752, 0x48524553, &text, 0);
    }
    GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters));
    std::wstring memory((double)counters.WorkingSetSize + (double)counters.PagefileUsage);
    memory = ((ECBase::ECString*)&memory)->Left(memory.find(L'.', 0));
    ((ScriptBackend*)this)->ForScript_SendOnlineTelemetry(0x48445752, 0x48435052, &memory, 0);
    std::wstring sound;
    if (SoundManager::Get()->GetSpeakerModeName(&sound))
        ((ScriptBackend*)this)->ForScript_SendOnlineTelemetry(0x47414d45, 0x48415544, &sound, 0);
    }
}








