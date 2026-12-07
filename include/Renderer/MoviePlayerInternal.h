#pragma once
// Renderer::MoviePlayerInternal: the Bink movie player behind
// Renderer::Renderer+0x78. 0xA0 bytes (operator new 0xA0 at 0x0045A972),
// constructor 0x00468D00, destructor 0x00469070 (deleting 0x00469370). vftable:
// IMoviePlayer's 15 slots (0 to 14, the destructor last), then ApplyVolume at
// slot 15.
#include <stddef.h>
#include "Graphics/IMoviePlayer.h"
#include "Multithreading/Mutex.h"
#include "ECBase/ECString.h"
#include "StringMap.h"

namespace Graphics
{
class GraphicsDriver;
}
struct BINK;
namespace BinkVideo
{
struct FrameBuffers;
}

namespace Renderer
{
class MoviePlayerInternal : public Graphics::IMoviePlayer
{
  public:
    MoviePlayerInternal(Graphics::GraphicsDriver *renderer); // 0x00468D00
    virtual bool Preload(ECBase::ECString *name);    // slot 0, 0x00468E20
    virtual bool Play(const ECBase::ECString &name,
                      bool loop);                            // slot 1, 0x00469390
    virtual void Pause(bool pause);                          // slot 2, 0x004684E0
    virtual int SetDirectSound(void *sound);                 // slot 3, 0x00468250
    virtual void SetSoundEnabled(bool enabled);              // slot 4, 0x00468E10
    virtual void SetVolume(int volume);                      // slot 5, 0x00510400
    virtual void Stop();                                     // slot 6, 0x00468A20
    virtual void SetHidden(bool suspended);                  // slot 7, 0x004684B0
    virtual bool IsPlaying();                                // slot 8, 0x00468480
    virtual void SetElapsedTime(float seconds);              // slot 9, 0x004689F0
    virtual void ClearPreloaded();                           // slot 10, 0x00468F20
    virtual float GetDuration(const ECBase::ECString &name); // slot 11, 0x00468BF0
    virtual void SetCropToFill(bool cover);                  // slot 12, 0x004682D0
    virtual void OnDeviceReset();                            // slot 13, 0x004688A0
    virtual ~MoviePlayerInternal();                          // slot 14, 0x00469070
    virtual void ApplyVolume();                              // slot 15, 0x00468270

    void Close();               // 0x00468520
    void CreateFrameBuffers();  // 0x00468300
    void DestroyFrameBuffers(); // 0x004683C0
    void Draw();                // 0x004687A0
    BINK *OpenBink(const ECBase::ECString &path,
                   unsigned flags); // 0x00468A90: GetDuration passes the
                                    // Aliases::Path result
    void OpenMovie(const ECBase::ECString &path,
                   bool loop); // 0x00469120: Play passes the Aliases::Path result
    bool Update(bool noWait);  // 0x004685A0

    Graphics::GraphicsDriver *field4;                    // +0x4: OnDeviceReset 0x004688A0 calls its
                                                         // GetDisplaySettings (vftable +0x18)
    Multithreading::Mutex mutex;                         // +0x8 (ScopedLock'ed by CreateFrameBuffers,
                                                         // OnDeviceReset, GetDuration, Play)
    BINK *binkHandle;                                    // +0x28 (binkw32 handle)
    BinkVideo::FrameBuffers *frameBuffers;               // +0x2C: the plane set allocated by CreateFrameBuffers
    float field30;                                       // +0x30
    float field34;                                       // +0x34
    float field38;                                       // +0x38
    float field3C;                                       // +0x3C
    float field40;                                       // +0x40
    bool cropToFill;                                     // +0x44
    bool playing;                                        // +0x45 (IsPlaying 0x00468480)
    bool flag46;                                         // +0x46
    bool hidden;                                         // +0x47
    float field48;                                       // +0x48
    int field4C;                                         // +0x4C (Update 0x004685A0 compares it with -1 and adds it to
                                                         // the current frame)
    int volume;                                          // +0x50
    bool hasVolume;                                      // +0x54
    char pad_0055[0x3];                                  // +0x55
    StringMap<unsigned int, ECBase::ECString> preloaded; // +0x58: name -> BINK* (constructor 0x00468D00 passes 0;
                                                         // Preload 0x00468E20 inserts, ClearPreloaded 0x00468F20 closes
                                                         // and clears)
};
typedef char MoviePlayerInternal_off_field4[offsetof(MoviePlayerInternal, field4) == 0x4 ? 1 : -1];
typedef char MoviePlayerInternal_off_mutex[offsetof(MoviePlayerInternal, mutex) == 0x8 ? 1 : -1];
typedef char MoviePlayerInternal_off_binkHandle[offsetof(MoviePlayerInternal, binkHandle) == 0x28 ? 1 : -1];
typedef char MoviePlayerInternal_off_frameBuffers[offsetof(MoviePlayerInternal, frameBuffers) == 0x2C ? 1 : -1];
typedef char MoviePlayerInternal_off_cropToFill[offsetof(MoviePlayerInternal, cropToFill) == 0x44 ? 1 : -1];
typedef char MoviePlayerInternal_off_volume[offsetof(MoviePlayerInternal, volume) == 0x50 ? 1 : -1];
typedef char MoviePlayerInternal_off_hasVolume[offsetof(MoviePlayerInternal, hasVolume) == 0x54 ? 1 : -1];
typedef char MoviePlayerInternal_off_preloaded[offsetof(MoviePlayerInternal, preloaded) == 0x58 ? 1 : -1];
typedef char MoviePlayerInternal_size[sizeof(MoviePlayerInternal) == 0xA0 ? 1 : -1];
} // namespace Renderer
