#pragma once

#include "CMusicThemeContent.h"
#include <vector>
#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>

#include "ECBase/ECDynArray.h"

namespace EclipsePrivate
{
class CMusicThemeContent_FMOD : public EclipsePrivate::CMusicThemeContent
{
  public:
    virtual ~CMusicThemeContent_FMOD(); // slot 0, 0x005C3E40
    virtual bool SetTheme(const ECBase::ECString &name,
                          int delay); // override slot 1, matched, 0x005C0E20
    virtual bool SetTrack(ECBase::ECString *name, bool p2,
                          bool p3);                          // override slot 2, matched, 0x005BFDF0
    virtual void Update(float dt, bool mode);                // override slot 3, 0x005C4B10
    virtual void Restart();                                  // override slot 4, matched, 0x005C4060
    virtual void SetPaused(bool paused);                     // override slot 5, matched, 0x005BFF20
    virtual void SetVolume(float volume);                    // override slot 6, matched, 0x005BFFC0
    virtual bool SetMusicState(float value);                 // override slot 7, matched, 0x005C0150
    virtual bool GetReturnToMainOnEnd();                     // override slot 8, matched, 0x005C3A50
    virtual void Stop(int unused);                           // override slot 9, matched, 0x005C1010
    virtual bool IsPlaying(bool needChannels);               // override slot 10, matched, 0x005C01B0
    virtual bool HasTrackEnded();                            // override slot 11, matched, 0x005C0200
    virtual void GetDebugText(ECBase::ECString *out);        // override slot 12, matched, 0x005C13A0
    virtual bool GetCurrentTrackName(ECBase::ECString *out); // override slot 13, matched, 0x005C3A60
    void StopAllEvents(bool param_1);
    void StopMusicEvent(void *event, bool immediate);
    void SetMusicEventVolume(void *event, float volume);
    void SetMusicEventPitch(void *event, float pitch);
    void SetPitch(float pitch);
    void SetMusicStateParameter(FMOD::Event *ev, float value);
    bool IsMusicEventPlaying(void *event, bool needChannels);
    bool HasProjectFileChanged();
    CMusicThemeContent_FMOD();
    void UpdateVolumeAndPitch(float param_1);
    bool CollectSyncPoints(FMOD::ChannelGroup *group);
    bool LoadTheme();                         // 0x005C27A0
    bool SwitchTrack(ECBase::ECString *name); // 0x005C2D00
    ECBase::ECString unk04;                   // +0x4 own, 4 files
    FMOD::EventProject *unk20;                // +0x20 own, 4 files
    FMOD::EventGroup *unk24;                  // +0x24 own, 4 files
    FMOD::EventGroup *unk28;                  // +0x28 own, 4 files
    FMOD::Event *unk2C;
    FMOD::Event *unk30;
    FMOD::Event *unk34;
    FMOD::Event *unk38;
    FMOD::Event *unk3C;
    FMOD::Event *unk40;
    FMOD::Event *unk44;     // +0x44 own, 3 files; also: int unk44 (own, 3 files),
                            // void* unk44 (own, 2 files)
    FMOD::Event *unk48;     // +0x48 own, 3 files; also: int unk48 (own, 3 files),
                            // void* unk48 (own, 1 files)
    ECBase::ECString unk4C; // +0x4C own, 6 files; overlapped by weaker: int unk60 +0x60
    ECBase::ECString unk68; // +0x68 own, 6 files
    ECBase::ECString unk84; // +0x84 own, 4 files
    ECBase::ECString unkA0; // +0xA0 own, 6 files; also: ECBase::ECString unkA0 (own, 1 files)
    ECBase::ECString unkBC; // +0xBC own, 5 files
    ECBase::ECString unkD8; // +0xD8 own, 6 files; also: ECBase::ECString unkD8 (own, 2 files)
    ECBase::ECString unkF4; // +0xF4 own, 6 files
    float unk110;           // +0x110 own, 4 files
    float unk114;           // +0x114 own, 4 files
    float unk118;           // +0x118 own, 4 files
    float unk11C;           // +0x11C own, 4 files
    int unk120;             // +0x120 own, 8 files
    float unk124;           // +0x124 own, 4 files; also: int unk124 (own, 3 files)
    int unk128;             // +0x128 own, 11 files
    union {
        char pad_012C[0xC]; // +0x12C
        struct
        {
            float unk12C;
            unsigned int unk130;
            unsigned int unk134;
        };
    };
    float unk138;                      // +0x138 own, 4 files
    int unk13C;                        // +0x13C own, 3 files
    int unk140;                        // +0x140 own, 3 files
    int unk144;                        // +0x144 own, 3 files
    int unk148;                        // +0x148 own, 3 files
    ECBase::ECDynArray<void *> unk14C; // +0x14C: built by ECDynArray<?>::ECDynArray(unsigned) 0x00519A40
                                       // (constructor 0x005C4680)
    bool unk15C;                       // +0x15C own, 3 files; also: bool unk15C (own, 1 files)
    bool unk15D;                       // +0x15D own, 4 files
};
} // namespace EclipsePrivate
