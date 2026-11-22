#include <windows.h>
#include <psapi.h>
#include "ECBase/ECString.h"

class Stub { public: long GetDword_0x0(); };
#pragma inline_depth(1)
// Keep the original protected stack storage while using the shared string type.
class TelemetryText {
    char storage[sizeof(std::wstring)];
    void FUN_004C2480(const wchar_t*);
    void FUN_004C0DB0();
    void FUN_004C2770(long, const wchar_t*);
    void FUN_004C2840(unsigned long, const wchar_t*);
    void FUN_004C29E0(double, const wchar_t*);
public:
    __forceinline std::wstring* get() const { return (std::wstring*)storage; }
    __forceinline TelemetryText() { get()->std::basic_string<wchar_t>::basic_string(); }
    __forceinline TelemetryText(const wchar_t* s) { FUN_004C2480(s); }
    __forceinline TelemetryText(int (*f)()) { FUN_004C2770(((Stub*)f())->GetDword_0x0(), 0); }
    __forceinline TelemetryText(unsigned long n) { FUN_004C2840(n, 0); }
    __forceinline TelemetryText(double n) { FUN_004C29E0(n, 0); }
    void FUN_004C2AB0(const ECBase::ECString&);
    unsigned FUN_004C1000(wchar_t, unsigned) const;
    __forceinline ~TelemetryText() { FUN_004C0DB0(); }
};
#pragma inline_depth(0)
#pragma strict_gs_check(on)
class EngineServices { public: static int GetBuildVersion(); };
namespace D3DDriver { class D3DGraphicsDriverManager { public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual unsigned GetDword_0x8C();
    static D3DGraphicsDriverManager* Get();
}; }
namespace SmartData { class Attribute { public: int Get(); char pad[16]; }; }
class CClientOptions { public: char pad[0x420]; SmartData::Attribute unk420; SmartData::Attribute unk430; };
extern CClientOptions* g_ClientOptions;
class SoundManager { public: static SoundManager* Get(); bool GetSpeakerModeName(void*); };
class OnlineFeatures { public: void SendOnlineTelemetry(unsigned, unsigned, std::wstring*, int); void SendHardwareTelemetry(); };
// FUNCTION: 0x0047FF00
void OnlineFeatures::SendHardwareTelemetry() {
    TelemetryText version(EngineServices::GetBuildVersion);
    {
    PROCESS_MEMORY_COUNTERS counters;
    SendOnlineTelemetry(0x47414d45, 0x47564552, version.get(), 0);
    struct { DWORD type; DWORD reserved; } value;
    DWORD size = 256;
    value.type = 1;
    { HKEY key;
    wchar_t data[256];
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, 1, &key) == 0) {
        LONG result = RegQueryValueExW(key, L"~MHz", 0, &value.type, (BYTE*)data, &size);
        RegCloseKey(key);
        if (result == 0 && size - 1 <= 255) {
            unsigned mhz = *(DWORD*)data;
            TelemetryText text;
            ECBase::ECString::Format(text.get(), (unsigned short*)L"%u", mhz);
            SendOnlineTelemetry(0x48445752, 0x48435055, text.get(), 0);
        }
    }
    size = 256;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\DirectX", 0, 1, &key) == 0) {
        value.type = 1;
        LONG result = RegQueryValueExW(key, L"Version", 0, &value.type, (BYTE*)data, &size);
        RegCloseKey(key);
        if (result == 0 && size - 1 <= 255) {
            TelemetryText text((wchar_t*)data);
            SendOnlineTelemetry(0x48445752, 0x48445856, text.get(), 0);
        }
    }
    }
    unsigned gpu = D3DDriver::D3DGraphicsDriverManager::Get()->GetDword_0x8C();
    if (gpu > 0) {
        TelemetryText text((unsigned long)gpu);
        SendOnlineTelemetry(0x48445752, 0x48475055, text.get(), 0);
    }
    CClientOptions* options = g_ClientOptions;
    if (options) {
        int width = options->unk420.Get();
        int height = options->unk430.Get();
        TelemetryText text;
        ECBase::ECString::Format(text.get(), (unsigned short*)L"%ix%i", width, height);
        SendOnlineTelemetry(0x48445752, 0x48524553, text.get(), 0);
    }
    GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters));
    TelemetryText memory((double)counters.WorkingSetSize + (double)counters.PagefileUsage);
    memory.FUN_004C2AB0(((ECBase::ECString*)memory.get())->Left(memory.FUN_004C1000(L'.', 0)));
    SendOnlineTelemetry(0x48445752, 0x48435052, memory.get(), 0);
    TelemetryText sound;
    if (SoundManager::Get()->GetSpeakerModeName(sound.get()))
        SendOnlineTelemetry(0x47414d45, 0x48415544, sound.get(), 0);
    }
}
