#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "EclipsePrivate/CContentBank_FMOD.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <fmod_event.hpp>
#include <new>
#include "EclipsePrivate/CContent_FMOD.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include <math.h>
#include "EclipsePrivate/CContentRenderer.h"
#include "EclipsePrivate/CategoryData.h"
#include "EclipsePrivate/CMusicThemeContent_FMOD.h"  // verified class header (tools/adopt.py)

extern FMOD::System* g_fmodSystem;

int FUN_0090916c();

extern char g_fmodUp;

extern FMOD::EventSystem* g_fmodEventSystem;

__forceinline bool ShouldAppendNewline(ECBase::ECString* outText, unsigned lines) {
    return outText->length() / 100 > lines;
}

__forceinline bool FmodSucceeded(int result) { return result == 0; }

void* __cdecl GetReverbChannelGroup(unsigned int index);

namespace EclipsePrivate {
static __forceinline void ApplyCategory(CategoryData* cat, const float* gain, const float* volume, const float* pitch)
{
    if (gain && cat->duckVolume > *gain) cat->duckVolume = *gain;
    if (volume) cat->pitch = *volume;
    if (pitch && (float)fabs(cat->duckPitch) < (float)fabs(*pitch)) cat->duckPitch = *pitch;
}
}


// From src/Audio/0x005BE4B0_EclipsePrivate_CContentRenderer_FMOD_CreateContentBank.cpp
// FUNCTION: 0x005BE4B0
EclipsePrivate::CContentBank* EclipsePrivate::CContentRenderer_FMOD::CreateContentBank()
{
    return new CContentBank_FMOD;
}

// From src/Audio/0x005BE540_EclipsePrivate_CContentRenderer_FMOD_GetSpeakerModeName.cpp
// FUNCTION: 0x005BE540
bool EclipsePrivate::CContentRenderer_FMOD::GetSpeakerModeName(ECBase::ECString* outName)
{
    if (unk40 < 0) {
        return false;
    }
    switch (unk40) {
    case 0:
        outName->Assign(L"RAW");
        return true;
    case 1:
        outName->Assign(L"Mono");
        return true;
    case 2:
        outName->Assign(L"Stereo");
        return true;
    case 3:
        outName->Assign(L"Quad");
        return true;
    case 4:
        outName->Assign(L"Surround");
        return true;
    case 5:
        outName->Assign(L"5.1");
        return true;
    case 6:
        outName->Assign(L"7.1");
        return true;
    case 7:
        outName->Assign(L"ProLogic");
        return true;
    default:
        outName->Assign(L"Other");
        return true;
    }
}

// From src/Audio/0x005BE630_EclipsePrivate_CContentRenderer_FMOD_GetOutputHandle.cpp
// FUNCTION: 0x005BE630
void* EclipsePrivate::CContentRenderer_FMOD::GetOutputHandle()
{
    void* handle = 0;
    if (g_fmodSystem != 0) {
        g_fmodSystem->getOutputHandle(&handle);
    }
    return handle;
}

// From src/Audio/0x005BE740_EclipsePrivate_CContentRenderer_FMOD_GetCPUUsage.cpp
// FUNCTION: 0x005BE740
bool EclipsePrivate::CContentRenderer_FMOD::GetCPUUsage(float* dsp, float* stream, float* update, float* total)
{
    if (g_fmodSystem != 0) {
        if (g_fmodSystem->getCPUUsage(dsp, stream, update, total) == FMOD_OK) {
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BE780_EclipsePrivate_CContentRenderer_FMOD_GetMemoryStats.cpp
// FUNCTION: 0x005BE780
int EclipsePrivate::CContentRenderer_FMOD::GetMemoryStats()
{
    return FUN_0090916c();
}

// From src/Audio/0x005BE790_EclipsePrivate_CContentRenderer_FMOD_SetListenerPosition.cpp
// FUNCTION: 0x005BE790
void EclipsePrivate::CContentRenderer_FMOD::SetListenerPosition(const float* position)
{
    __m128 v = _mm_load_ps(position);
    _mm_store_ps((float*)&this->listenerPosition, v);
    if (g_fmodUp != 0 && g_fmodEventSystem != 0) {
        FMOD_VECTOR p;
        p.x = position[0];
        p.y = position[1];
        p.z = position[2];
        g_fmodEventSystem->set3DListenerAttributes(0, &p, 0, 0, 0);
    }
}

// From src/Audio/0x005C0260_EclipsePrivate_CContentRenderer_FMOD_CreateContent.cpp
// FUNCTION: 0x005C0260
void* EclipsePrivate::CContentRenderer_FMOD::CreateContent()
{
    return new CContent_FMOD();
}

// From src/Audio/0x005C0310_EclipsePrivate_CContentRenderer_FMOD_GetWaveBankDebugText.cpp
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
                    ECBase::ECString::Format(&line, L"'%hs.fsb' mem=%dKB, ", e, kb);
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

// From src/Audio/0x005C1BC0_EclipsePrivate_CContentRenderer_FMOD_Pause.cpp
// FUNCTION: 0x005C1BC0
void EclipsePrivate::CContentRenderer_FMOD::Pause()
{
    if (g_fmodUp != 0) {
        FMOD::ChannelGroup** group = (FMOD::ChannelGroup**)GetReverbChannelGroup(0);
        if (group != 0 && *group != 0) {
            (*group)->setPaused(true);
        }
    }
}

// From src/Audio/0x005C1BF0_EclipsePrivate_CContentRenderer_FMOD_Resume.cpp
// FUNCTION: 0x005C1BF0
void EclipsePrivate::CContentRenderer_FMOD::Resume()
{
    if (g_fmodUp != 0) {
        FMOD::ChannelGroup** group = (FMOD::ChannelGroup**)GetReverbChannelGroup(0);
        if (group != 0 && *group != 0) {
            (*group)->setPaused(false);
        }
    }
}

// From src/Audio/0x005C3A80_EclipsePrivate_CContentRenderer_FMOD_SetCategory.cpp
namespace EclipsePrivate {
// FUNCTION: 0x005C3A80
bool CContentRenderer_FMOD::SetCategory(const ECBase::ECString& name, const float* gain, const float* volume,
                                        const float* pitch)
{
    if (name.empty()) {
        WStringMap<CategoryData*>::Iterator cur;
        g_audioCategoryTable.Begin(cur);
        while (cur.valid) {
            CategoryData* cat = g_audioCategoryTable.Value(cur);
            if (gain) cat->duckVolume = *gain;
            if (volume) cat->pitch = *volume;
            if (pitch) cat->duckPitch = *pitch;
            g_audioCategoryTable.Next(cur);
        }
        return true;
    }
    // assigned, not initialised: the second lookup's result is copied out of its temporary into registers (the first
    // lookup's result is not used; the exe makes both calls)
    WStringMap<CategoryData*>::FindResult result;
    g_audioCategoryTable.Find(name);
    result = g_audioCategoryTable.Find(name);
    if (result.found) {
        CategoryData* cat = result.it->second;
        ApplyCategory(cat, gain, volume, pitch);
        if (cat->children) {
            WStringMap<CategoryData*>::Iterator child;
            cat->children->Begin(child);
            while (child.valid) {
                ApplyCategory(cat->children->Value(child), gain, volume, pitch);
                cat->children->Next(child);
            }
        }
        return true;
    }
    return false;
}
}

// From src/Audio/0x005C4910_EclipsePrivate_CContentRenderer_FMOD_CreateMusicThemeContent.cpp
// FUNCTION: 0x005C4910
EclipsePrivate::CMusicThemeContent_FMOD* EclipsePrivate::CContentRenderer_FMOD::CreateMusicThemeContent()
{
    return new CMusicThemeContent_FMOD();
}

// From src/Audio/0x005C5430_EclipsePrivate_CContentRenderer_FMOD_CContentRenderer_FMOD.cpp
// FUNCTION: 0x005C5430
EclipsePrivate::CContentRenderer_FMOD::~CContentRenderer_FMOD()
{
    Shutdown();
}
