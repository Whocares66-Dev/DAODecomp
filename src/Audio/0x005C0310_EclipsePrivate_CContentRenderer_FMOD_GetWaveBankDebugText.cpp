#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>

namespace std {
struct wstring {
    char unk0[20];
    unsigned capacity;
    __forceinline unsigned length() const { return capacity; }
    int unk18;
    wstring();
    wstring(const char* text);
    ~wstring();
    void append(const wstring& s);
    void append(const wchar_t* s);
    void FUN_004C3700(int value);
};
}

namespace ECBase {
class ECString { public:
static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

extern FMOD::EventSystem* g_fmodEventSystem;

namespace EclipsePrivate {

class CContentRenderer_FMOD {
public:
    bool GetWaveBankDebugText(std::wstring* outText, bool streamsOnly);
};
}

__forceinline bool ShouldAppendNewline(std::wstring* outText, unsigned lines) {
    return outText->length() / 100 > lines;
}

__forceinline bool FmodSucceeded(int result) { return result == 0; }

// FUNCTION: 0x005C0310
bool EclipsePrivate::CContentRenderer_FMOD::GetWaveBankDebugText(std::wstring* outText, bool streamsOnly)
{
    if (g_fmodEventSystem == 0) {
        return false;
    }
    int total = 0;
    std::wstring line;
    FMOD_EVENT_SYSTEMINFO list;
    memset(&list, 0, sizeof(list));
    FMOD_EVENT_WAVEBANKINFO buffer[0x50];
    list.wavebankinfo = buffer;
    list.maxwavebanks = 0x50;
    if (FmodSucceeded(g_fmodEventSystem->getInfo(&list))) {
    if (list.maxwavebanks > 0x50) {
        list.maxwavebanks = 0x50;
    }
    int lines = 0;
    int idx = 0;
    if (list.maxwavebanks > 0) {
        int off = 0;
        do {
            FMOD_EVENT_WAVEBANKINFO* e = (FMOD_EVENT_WAVEBANKINFO*)((char*)list.wavebankinfo + off);
            if (!streamsOnly) {
                int kb = (e->samplememory + e->streammemory) >> 10;
                if (kb > 0) {
                    ECBase::ECString::Format(&line, (unsigned short*)L"'%hs.fsb' mem=%dKB, ", e, kb);
                    outText->append(line);
                    if (ShouldAppendNewline(outText, lines)) {
                        outText->append(L"\n");
                        ++lines;
                    }
                }
            }
            total += e->streamsinuse;
            idx++;
            off += sizeof(FMOD_EVENT_WAVEBANKINFO);
        } while (idx < list.maxwavebanks);
    }
    outText->append("\nActive streams = ");
    outText->FUN_004C3700(total);
    return true;
    }
    return false;
}
