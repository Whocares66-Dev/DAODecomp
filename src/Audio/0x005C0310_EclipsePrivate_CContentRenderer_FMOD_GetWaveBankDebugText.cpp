#include <windows.h>
#include "ECBase/ECString.h"
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>

extern FMOD::EventSystem* g_fmodEventSystem;

namespace EclipsePrivate {

class CContentRenderer_FMOD {
public:
    bool GetWaveBankDebugText(ECBase::ECString* outText, bool streamsOnly);
};
}

__forceinline bool ShouldAppendNewline(ECBase::ECString* outText, unsigned lines) {
    return outText->length() / 100 > lines;
}

__forceinline bool FmodSucceeded(int result) { return result == 0; }

// FUNCTION: 0x005C0310
bool EclipsePrivate::CContentRenderer_FMOD::GetWaveBankDebugText(ECBase::ECString* outText, bool streamsOnly)
{
    if (g_fmodEventSystem == 0) {
        return false;
    }
    int total = 0;
    ECBase::ECString line;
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
    outText->append((long)total);
    return true;
    }
    return false;
}
