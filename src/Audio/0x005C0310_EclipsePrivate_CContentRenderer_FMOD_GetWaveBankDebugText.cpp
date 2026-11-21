#include <windows.h>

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

extern void* g_fmodEventSystem;

namespace EclipsePrivate {

struct WaveBankEntry {
    char pad0[0x110];
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
};

struct WaveBankList {
    int unk0;
    int unk4;
    int count;
    WaveBankEntry* entries;
    int unk10;
    int unk14;
};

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
    WaveBankList list;
    memset(&list, 0, sizeof(list));
    WaveBankEntry buffer[0x50];
    list.entries = buffer;
    list.count = 0x50;
    typedef int (__stdcall *GetListFn)(void* self, WaveBankList* out);
    if (FmodSucceeded(((GetListFn)(*(void***)g_fmodEventSystem)[6])(g_fmodEventSystem, &list))) {
    if (list.count > 0x50) {
        list.count = 0x50;
    }
    int lines = 0;
    int idx = 0;
    if (list.count > 0) {
        int off = 0;
        do {
            WaveBankEntry* e = (WaveBankEntry*)((char*)list.entries + off);
            if (!streamsOnly) {
                int kb = (unsigned)(e->unk118 + e->unk114) >> 10;
                if (kb > 0) {
                    ECBase::ECString::Format(&line, (unsigned short*)L"'%hs.fsb' mem=%dKB, ", e, kb);
                    outText->append(line);
                    if (ShouldAppendNewline(outText, lines)) {
                        outText->append(L"\n");
                        ++lines;
                    }
                }
            }
            total += e->unk110;
            idx++;
            off += 0x120;
        } while (idx < list.count);
    }
    outText->append("\nActive streams = ");
    outText->FUN_004C3700(total);
    return true;
    }
    return false;
}
