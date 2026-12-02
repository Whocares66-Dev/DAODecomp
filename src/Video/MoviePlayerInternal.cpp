// The original translation unit of the object 0x00468250..0x00469470 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x00468250..0x00469470 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x00468250..0x00469470 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "BINK.h"
#include "BinkVideo.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "Renderer/MoviePlayerInternal.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include <windows.h>

namespace BinkVideo
{
void ReleaseDrawResources(Graphics::GraphicsDriver *driver);

}

extern "C" __declspec(dllimport) BINK *__stdcall BinkOpen(const char *name, unsigned flags);

extern "C" __declspec(dllimport) void __stdcall BinkClose(BINK *bink);

extern "C" __declspec(dllimport) void *__stdcall BinkOpenDirectSound(unsigned int param);

extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void *open, void *param);

extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(BINK *bink, int track, int volume);

extern "C" __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(BINK *bink, BINKFRAMEBUFFERS *info);

extern "C" __declspec(dllimport) void __stdcall BinkRegisterFrameBuffers(BINK *bink, BINKFRAMEBUFFERS *buffers);

extern "C" __declspec(dllimport) void __stdcall BinkGetSummary(BINK *bink, void *summary);

extern "C" __declspec(dllimport) unsigned __stdcall BinkGetKeyFrame(BINK *bink, unsigned frame, int flags);

extern "C" __declspec(dllimport) int __stdcall BinkGoto(BINK *bink, unsigned frame, int flags);

extern "C" __declspec(dllimport) void __stdcall BinkPause(BINK *bink, int pause);

extern "C" __declspec(dllimport) int __stdcall BinkWait(BINK *bink);

extern "C" __declspec(dllimport) void __stdcall BinkDoFrame(BINK *bink);

extern "C" __declspec(dllimport) int __stdcall BinkShouldSkip(BINK *bink);

extern "C" __declspec(dllimport) void __stdcall BinkNextFrame(BINK *bink);

// FUNCTION: 0x00468250
int Renderer::MoviePlayerInternal::SetDirectSound(void *sound)
{
    if (sound != 0)
    {
        return BinkSetSoundSystem(BinkOpenDirectSound, sound);
    }
    return -1;
}

// FUNCTION: 0x00468270
void Renderer::MoviePlayerInternal::ApplyVolume()
{
    int vol;
    if (hasVolume)
    {
        vol = volume;
    }
    else
    {
        vol = 0;
    }
    if (binkHandle != 0)
    {
        void(__stdcall * setVol)(BINK *, int, int) = BinkSetVolume;
        for (int i = 0; i < binkHandle->soundTrackCount; ++i)
        {
            setVol(binkHandle, binkHandle->soundTrackIds[i], vol);
        }
    }
}

// FUNCTION: 0x004682D0
void Renderer::MoviePlayerInternal::SetCropToFill(bool cover)
{
    {
        Multithreading::ScopedLock lock(&mutex, true);
        cropToFill = cover;
    }
}

// FUNCTION: 0x00468300
void Renderer::MoviePlayerInternal::CreateFrameBuffers()
{
    Multithreading::ScopedLock lock(&mutex, true);
    if (binkHandle != 0 && field4 != 0 && frameBuffers == 0)
    {
        frameBuffers = new BinkVideo::FrameBuffers;
        memset(frameBuffers, 0, sizeof(*frameBuffers));
        BinkGetFrameBuffersInfo(binkHandle, &frameBuffers->info);
        if (!BinkVideo::CreatePlaneTextures(Graphics::GetDirectDriver(), frameBuffers))
        {
            Stop();
        }
    }
}

// FUNCTION: 0x004683C0
void Renderer::MoviePlayerInternal::DestroyFrameBuffers()
{
    Multithreading::ScopedLock lock(&mutex, true);
    if (field4 != 0)
    {
        BinkVideo::FrameBuffers *h = frameBuffers;
        if (h != 0)
        {
            BinkVideo::DestroyPlaneTextures(Graphics::GetSubmitDriver(), h->textures);
            delete frameBuffers;
            frameBuffers = 0;
        }
    }
}

// From src/Video/0x00468450_Graphics_IMoviePlayer_IMoviePlayer.cpp
// FUNCTION: 0x00468450
inline Graphics::IMoviePlayer::~IMoviePlayer()
{
}

// FUNCTION: 0x00468480
bool Renderer::MoviePlayerInternal::IsPlaying()
{
    bool result;
    {
        Multithreading::ScopedLock lock(&mutex, true);
        result = playing;
    }
    return result;
}

// FUNCTION: 0x004684B0
void Renderer::MoviePlayerInternal::SetHidden(bool suspended)
{
    Multithreading::ScopedLock lock(&mutex, true);
    hidden = suspended;
}

// FUNCTION: 0x004684E0
void Renderer::MoviePlayerInternal::Pause(bool pause)
{
    Multithreading::ScopedLock lock(&mutex, true);
    if (binkHandle != 0)
    {
        BinkPause(binkHandle, pause ? 1 : 0);
    }
}

// FUNCTION: 0x00468520
void Renderer::MoviePlayerInternal::Close()
{
    Multithreading::ScopedLock lock(&mutex, true);
    if (binkHandle != 0)
    {
        BinkClose(binkHandle);
        binkHandle = 0;
        DestroyFrameBuffers();
        flag46 = false;
        playing = false;
    }
}

// FUNCTION: 0x004685A0
bool Renderer::MoviePlayerInternal::Update(bool noWait)
{
    Multithreading::ScopedLock lock(&mutex, true);
    field4 = Graphics::GetCurrentDriver();
    BINK *bink = binkHandle;
    if (bink == 0 || frameBuffers == 0)
    {
        return false;
    }
    if (hidden == true)
    {
        return true;
    }
    unsigned skip = 0;
    if (!noWait)
    {
        if (field48 != 0.0f && field4C != -1)
        {
            unsigned target = (unsigned)(bink->frameRate * field48 / bink->frameRateDiv + 0.5);
            if (target > (unsigned)(field4C + bink->frameNum))
            {
                skip = target - bink->frameNum;
            }
        }
        if (BinkWait(bink) != 0)
        {
            return true;
        }
    }
    BinkVideo::LockPlaneTextures(frameBuffers);
    BinkRegisterFrameBuffers(binkHandle, &frameBuffers->info);
    void(__stdcall * doFrame)(BINK *) = BinkDoFrame;
    int(__stdcall * shouldSkip)(BINK *) = BinkShouldSkip;
    void(__stdcall * nextFrame)(BINK *) = BinkNextFrame;
    doFrame(binkHandle);
    while (shouldSkip(binkHandle) != 0)
    {
        nextFrame(binkHandle);
        doFrame(binkHandle);
    }
    BinkVideo::UnlockPlaneTextures(frameBuffers, binkHandle);
    bink = binkHandle;
    if (bink->frameNum == bink->frames)
    {
        if (flag46 == false)
        {
            playing = false;
        }
        else
        {
            unsigned k = BinkGetKeyFrame(bink, 0, 2);
            BinkGoto(binkHandle, k, 0);
        }
    }
    else
    {
        if (skip > 0)
        {
            unsigned u = bink->frameNum + skip;
            unsigned f = BinkGetKeyFrame(bink, u, 0x81);
            if (f > u)
            {
                BinkGoto(binkHandle, f, 2);
            }
            else
            {
                nextFrame(binkHandle);
            }
        }
        else
        {
            nextFrame(bink);
        }
    }
    return true;
}

// FUNCTION: 0x004687A0
void Renderer::MoviePlayerInternal::Draw()
{
    Multithreading::ScopedLock lock(&mutex, true);
    if (hidden != true)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        field4 = drv;
        if (drv != 0)
        {
            drv->SetClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            field4->Clear(1);
            BINK *bink = binkHandle;
            if (bink != 0 && frameBuffers != 0)
            {
                BinkVideo::DrawFrame(field4, frameBuffers, bink->width, bink->height, field38, field3C, field30,
                                     field34, 1.0f);
            }
        }
        if (playing == false)
        {
            Close();
        }
    }
}

// FUNCTION: 0x004688A0
void Renderer::MoviePlayerInternal::OnDeviceReset()
{
    int summary[(0xac - 0x30) / 4];
    Multithreading::ScopedLock lock(&mutex, true);
    if (field4 != 0)
    {
        if (frameBuffers != 0)
        {
            BinkVideo::DestroyPlaneTextures(Graphics::GetSubmitDriver(), frameBuffers->textures);
        }
        BinkVideo::ReleaseDrawResources(Graphics::GetSubmitDriver());
        BinkVideo::CreateDrawResources(Graphics::GetDirectDriver(), field4->GetDisplaySettings().width,
                                       field4->GetDisplaySettings().height);
        if (frameBuffers != 0 && binkHandle != 0)
        {
            memset(frameBuffers, 0, sizeof(*frameBuffers));
            BinkGetFrameBuffersInfo(binkHandle, &frameBuffers->info);
            BinkVideo::CreatePlaneTextures(Graphics::GetDirectDriver(), frameBuffers);
            BinkGetSummary(binkHandle, summary);
            unsigned key = BinkGetKeyFrame(binkHandle, summary[9], 2);
            BinkGoto(binkHandle, key, 0);
        }
    }
}

// FUNCTION: 0x004689F0
void Renderer::MoviePlayerInternal::SetElapsedTime(float seconds)
{
    Multithreading::ScopedLock lock(&mutex, true);
    field48 = seconds;
}

// FUNCTION: 0x00468A20
void Renderer::MoviePlayerInternal::Stop()
{
    {
        Multithreading::ScopedLock lock(&mutex, true);
        Close();
    }
}

// FUNCTION: 0x00468A90
void *Renderer::MoviePlayerInternal::OpenBink(const ECBase::ECString &path, unsigned flags)
{
    ECBase::ECString &p = const_cast<ECBase::ECString &>(path);
    int slash = (int)p.rfind(L"\\") + 1;
    ECBase::ECString dir = p.Left(slash);
    int length = (int)p.size();
    int idx = (int)p.rfind(L"\\");
    ECBase::ECString file = p.Right((length - idx) - 1);
    wchar_t cwd[0x104];
    GetCurrentDirectoryW(0x104, cwd);
    SetCurrentDirectoryW(dir.c_str());
    BINK *h = BinkOpen(file.ToNarrow().c_str(), flags);
    SetCurrentDirectoryW(cwd);
    return h;
}

// FUNCTION: 0x00468BF0
float Renderer::MoviePlayerInternal::GetDuration(const ECBase::ECString &name)
{
    float result = -1.0f;
    Multithreading::ScopedLock lock(&mutex, true);
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(name);
    BINK *bink = (BINK *)OpenBink(path, 0x400);
    if (bink != 0)
    {
        result = (float)bink->frames / ((float)bink->frameRate / (float)bink->frameRateDiv);
        BinkClose(bink);
    }
    return result;
}

// FUNCTION: 0x00468D00
Renderer::MoviePlayerInternal::MoviePlayerInternal(void *renderer)
    : field4((Graphics::GraphicsDriver *)renderer), mutex(true, 0), binkHandle(0), frameBuffers(0), field30(1.0f),
      field34(1.0f), field38(0.0f), field3C(0.0f), field40(1.0f), cropToFill(false), playing(false), flag46(false),
      hidden(false), field48(0.0f), volume(0x8000), hasVolume(true), preloaded(0)
{
    Multithreading::ScopedLock lock(&mutex, true);
    BinkVideo::CreateDrawResources(Graphics::GetDirectDriver(), field4->GetDisplaySettings().width,
                                   field4->GetDisplaySettings().height);
}

// FUNCTION: 0x00468E10
void Renderer::MoviePlayerInternal::SetSoundEnabled(bool enabled)
{
    hasVolume = enabled;
}

// FUNCTION: 0x00468E20
bool Renderer::MoviePlayerInternal::Preload(void *name)
{
    Multithreading::ScopedLock lock(&mutex, true);
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(*(const ECBase::ECString *)name);
    void *bink;
    void *handle = field4 != 0 ? (bink = OpenBink(path, 0x400)) : 0;
    if (handle == 0)
    {
        return false;
    }
    preloaded.Insert(path, (unsigned int &)bink);
    return true;
}

typedef StringMap<unsigned int, ECBase::ECString>::Map PreloadedMap;

// ClearPreloaded's hash_map::clear keeps the list's clear and the bucket
// vector's assign inline (erase and _Insert_n stay out of line).
template <> __forceinline void std::list<PreloadedMap::value_type>::clear()
{
    _Nodeptr _Pnext;
    _Nodeptr _Pnode = _Nextnode(_Myhead);
    _Nextnode(_Myhead) = _Myhead;
    _Prevnode(_Myhead) = _Myhead;
    _Mysize = 0;
    for (; _Pnode != _Myhead; _Pnode = _Pnext)
    {
        _Pnext = _Nextnode(_Pnode);
        this->_Alnod.destroy(_Pnode);
        this->_Alnod.deallocate(_Pnode, 1);
    }
}

template <>
__forceinline void std::vector<PreloadedMap::_Myvec_value_type>::_Assign_n(size_type _Count,
                                                                           const PreloadedMap::_Myvec_value_type &_Val)
{
    PreloadedMap::_Myvec_value_type _Tmp = _Val;
    erase(begin(), end());
    insert(begin(), _Count, _Tmp);
}

template <>
__forceinline void std::vector<PreloadedMap::_Myvec_value_type>::assign(size_type _Count,
                                                                        const PreloadedMap::_Myvec_value_type &_Val)
{
    _Assign_n(_Count, _Val);
}

template <> __forceinline void PreloadedMap::_Mybase::clear()
{
    _List.clear();
    _Vec.assign(min_buckets + 1, end());
    _Mask = 1;
    _Maxidx = 1;
}

// From src/Video/0x00468F20_Renderer_MoviePlayerInternal_ClearPreloaded.cpp
// FUNCTION: 0x00468F20
void Renderer::MoviePlayerInternal::ClearPreloaded()
{
    Multithreading::ScopedLock lock(&mutex, true);
    StringMap<unsigned int, ECBase::ECString>::Cursor cursor = preloaded.First();
    while (cursor.second)
    {
        BINK *bink = (BINK *)preloaded.GetValue(cursor);
        if (bink)
            BinkClose(bink);
        preloaded.Next(cursor);
    }
    preloaded.map.clear();
}

// FUNCTION: 0x00469070
Renderer::MoviePlayerInternal::~MoviePlayerInternal()
{
    Multithreading::ScopedLock lock(&mutex, true);
    Stop();
    ClearPreloaded();
    BinkVideo::ReleaseDrawResources(Graphics::GetSubmitDriver());
    field4 = 0;
}

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}

} // namespace ECBase

template <> unsigned int &PreloadedMap::operator[](const ECBase::ECString &);

template <> PreloadedMap::size_type PreloadedMap::erase(const ECBase::ECString &);

static __forceinline float PixelExtent(int pixels)
{
    return static_cast<float>(static_cast<unsigned>(pixels));
}

// FUNCTION: 0x00469120
void Renderer::MoviePlayerInternal::OpenMovie(const ECBase::ECString &path, bool loop)
{
    Multithreading::ScopedLock lock(&mutex, true);
    field4C = -1;
    if (preloaded.HasKey(path))
    {
        binkHandle = reinterpret_cast<BINK *>(preloaded.map[path]);
        preloaded.map.erase(path);
    }
    else
    {
        binkHandle = static_cast<BINK *>(OpenBink(path, 0x400));
    }
    if (!binkHandle)
    {
        return;
    }

    DisplaySettings frame = field4->GetDisplaySettings();
    float displayWidth = PixelExtent(frame.width);
    float displayHeight = PixelExtent(frame.height);
    BINK *bink = binkHandle;
    field40 = (displayWidth / displayHeight) / (PixelExtent(bink->width) / PixelExtent(bink->height));
    double ratio = field40;
    if ((ratio > 1.0f && !cropToFill) || (ratio < 1.0f && cropToFill))
    {
        double bound = displayWidth;
        float scaled = static_cast<float>(displayWidth / ratio);
        field38 = (bound - scaled) * 0.5;
        field3C = 0.0f;
        field30 = (displayWidth / PixelExtent(bink->width)) / field40;
        field34 = displayHeight / PixelExtent(bink->height);
    }
    else
    {
        double bound = displayHeight;
        float scaled = static_cast<float>(displayHeight * ratio);
        field3C = (bound - scaled) * 0.5;
        field38 = 0.0f;
        field30 = displayWidth / PixelExtent(bink->width);
        field34 = (displayHeight / PixelExtent(bink->height)) * field40;
    }
    playing = true;
    flag46 = loop;
    unsigned int key = BinkGetKeyFrame(bink, 1, 0x81);
    if (key > 1)
    {
        field4C = key - 1;
    }
}

// FUNCTION: 0x00469390
bool Renderer::MoviePlayerInternal::Play(const ECBase::ECString &name, bool loop)
{
    Multithreading::ScopedLock lock(&mutex, true);
    Stop();
    field48 = 0.0f;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(name);
    if (field4 != 0)
    {
        OpenMovie(path, loop);
        CreateFrameBuffers();
        playing = true;
    }
    ApplyVolume();
    return true;
}
