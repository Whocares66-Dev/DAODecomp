// The original translation unit of the object 0x00468250..0x00469470 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "BinkVideo.h"
#include "Multithreading/ScopedLock.h"
#include "ECFileAccess/Aliases.h"
#include "Renderer/MoviePlayerInternal.h"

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
    const int vol = hasVolume ? volume : 0;
    if (binkHandle != 0)
    {
        for (int i = 0; i < binkHandle->soundTrackCount; ++i)
        {
            BinkSetVolume(binkHandle, binkHandle->soundTrackIds[i], vol);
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
    if (binkHandle != 0 && driver != 0 && frameBuffers == 0)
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
    if (driver != 0)
    {
        BinkVideo::FrameBuffers *h = frameBuffers;
        if (h != 0)
        {
            BinkVideo::DestroyPlaneTextures(Graphics::GetSubmitDriver(), h);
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
        looping = false;
        playing = false;
    }
}

// FUNCTION: 0x004685A0
bool Renderer::MoviePlayerInternal::Update(bool noWait)
{
    Multithreading::ScopedLock lock(&mutex, true);
    driver = Graphics::GetCurrentDriver();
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
        if (elapsedTime != 0.0f && keyFrameInterval != -1)
        {
            unsigned target = static_cast<unsigned>(bink->frameRate * elapsedTime / bink->frameRateDiv + 0.5);
            if (target > (keyFrameInterval + bink->frameNum))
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
    BinkDoFrame(binkHandle);
    while (BinkShouldSkip(binkHandle) != 0)
    {
        BinkNextFrame(binkHandle);
        BinkDoFrame(binkHandle);
    }
    BinkVideo::UnlockPlaneTextures(frameBuffers, binkHandle);
    bink = binkHandle;
    if (bink->frameNum == bink->frames)
    {
        if (looping == false)
        {
            playing = false;
        }
        else
        {
            unsigned k = BinkGetKeyFrame(bink, 0, BINKGETKEYCLOSEST);
            BinkGoto(binkHandle, k, 0);
        }
    }
    else
    {
        if (skip > 0)
        {
            unsigned u = bink->frameNum + skip;
            unsigned f = BinkGetKeyFrame(bink, u, BINKGETKEYNEXT | BINKGETKEYNOTEQUAL);
            if (f > u)
            {
                BinkGoto(binkHandle, f, BINKGOTOQUICKSOUND);
            }
            else
            {
                BinkNextFrame(binkHandle);
            }
        }
        else
        {
            BinkNextFrame(bink);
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
        driver = drv;
        if (drv != 0)
        {
            drv->SetClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            driver->Clear(1);
            BINK *bink = binkHandle;
            if (bink != 0 && frameBuffers != 0)
            {
                BinkVideo::DrawFrame(driver, frameBuffers, bink->width, bink->height, offsetX, offsetY, scaleX, scaleY,
                                     1.0f);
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
    BINKSUMMARY summary;
    Multithreading::ScopedLock lock(&mutex, true);
    if (driver != 0)
    {
        if (frameBuffers != 0)
        {
            BinkVideo::DestroyPlaneTextures(Graphics::GetSubmitDriver(), frameBuffers);
        }
        BinkVideo::ReleaseDrawResources(Graphics::GetSubmitDriver());
        BinkVideo::CreateDrawResources(Graphics::GetDirectDriver(), driver->GetDisplaySettings().width,
                                       driver->GetDisplaySettings().height);
        if (frameBuffers != 0 && binkHandle != 0)
        {
            memset(frameBuffers, 0, sizeof(*frameBuffers));
            BinkGetFrameBuffersInfo(binkHandle, &frameBuffers->info);
            BinkVideo::CreatePlaneTextures(Graphics::GetDirectDriver(), frameBuffers);
            BinkGetSummary(binkHandle, &summary);
            unsigned key = BinkGetKeyFrame(binkHandle, summary.TotalPlayedFrames, BINKGETKEYCLOSEST);
            BinkGoto(binkHandle, key, 0);
        }
    }
}

// FUNCTION: 0x004689F0
void Renderer::MoviePlayerInternal::SetElapsedTime(float seconds)
{
    Multithreading::ScopedLock lock(&mutex, true);
    elapsedTime = seconds;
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
BINK *Renderer::MoviePlayerInternal::OpenBink(const ECBase::ECString &path, unsigned flags)
{
    ECBase::ECString dir = path.Left(path.rfind(L"\\") + 1);
    const unsigned length = path.size();
    ECBase::ECString file = path.Right(length - path.rfind(L"\\") - 1);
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
    BINK *bink = OpenBink(path, BINKNOFRAMEBUFFERS);
    if (bink != 0)
    {
        result = bink->frames / (static_cast<float>(bink->frameRate) / bink->frameRateDiv);
        BinkClose(bink);
    }
    return result;
}

// ClearPreloaded inlines the VC8 hash reset, list destruction and bucket assignment.
typedef ECBase::ECHashMap<ECBase::ECString, BINK *>::Base PreloadedMap;

// These two instantiations use normal STL inlining in Renderer.cpp.
extern template ECBase::ECHashMap<ECBase::ECString, BINK *>::~ECHashMap();
extern template PreloadedMap::iterator PreloadedMap::_Mybase::erase(PreloadedMap::iterator, PreloadedMap::iterator);

template __forceinline void PreloadedMap::_Mylist::clear();
template __forceinline void PreloadedMap::_Myvec::assign(PreloadedMap::_Myvec::size_type,
                                                         const PreloadedMap::_Myvec::value_type &);
template __forceinline void PreloadedMap::_Myvec::_Assign_n(PreloadedMap::_Myvec::size_type,
                                                            const PreloadedMap::_Myvec::value_type &);
template __forceinline void PreloadedMap::_Mybase::clear();

// FUNCTION: 0x00468D00
Renderer::MoviePlayerInternal::MoviePlayerInternal(Graphics::GraphicsDriver *renderer)
    : driver(renderer), mutex(true, 0), binkHandle(0), frameBuffers(0), scaleX(1.0f), scaleY(1.0f), offsetX(0.0f),
      offsetY(0.0f), aspectRatio(1.0f), cropToFill(false), playing(false), looping(false), hidden(false),
      elapsedTime(0.0f), volume(0x8000), hasVolume(true), preloaded(0)
{
    Multithreading::ScopedLock lock(&mutex, true);
    BinkVideo::CreateDrawResources(Graphics::GetDirectDriver(), driver->GetDisplaySettings().width,
                                   driver->GetDisplaySettings().height);
}

// FUNCTION: 0x00468E10
inline void Renderer::MoviePlayerInternal::SetSoundEnabled(bool enabled)
{
    hasVolume = enabled;
}

// folded in the exe with Graphics::TemplateShaderParamRef<Math::Vector4f>::SetValueReference (0x00510400)
void Renderer::MoviePlayerInternal::SetVolume(int volume)
{
    this->volume = volume;
}

// FUNCTION: 0x00468E20
bool Renderer::MoviePlayerInternal::Preload(ECBase::ECString *name)
{
    Multithreading::ScopedLock lock(&mutex, true);
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(*name);
    BINK *bink = driver != 0 ? OpenBink(path, BINKNOFRAMEBUFFERS) : 0;
    if (bink == 0)
    {
        return false;
    }
    preloaded.Insert(path, bink);
    return true;
}

// From src/Video/0x00468F20_Renderer_MoviePlayerInternal_ClearPreloaded.cpp
// FUNCTION: 0x00468F20
void Renderer::MoviePlayerInternal::ClearPreloaded()
{
    Multithreading::ScopedLock lock(&mutex, true);
    ECBase::ECHashMap<ECBase::ECString, BINK *>::Cursor cursor = preloaded.First();
    while (cursor.second)
    {
        BINK *bink = preloaded.GetValue(cursor);
        if (bink)
            BinkClose(bink);
        preloaded.Next(cursor);
    }
    preloaded.clear();
}

// FUNCTION: 0x00469070
Renderer::MoviePlayerInternal::~MoviePlayerInternal()
{
    Multithreading::ScopedLock lock(&mutex, true);
    Stop();
    ClearPreloaded();
    BinkVideo::ReleaseDrawResources(Graphics::GetSubmitDriver());
    driver = 0;
}

static inline float PixelExtent(unsigned pixels)
{
    return static_cast<float>(pixels);
}

// FUNCTION: 0x00469120
void Renderer::MoviePlayerInternal::OpenMovie(const ECBase::ECString &path, bool loop)
{
    Multithreading::ScopedLock lock(&mutex, true);
    keyFrameInterval = -1;
    if (preloaded.HasKey(path))
    {
        binkHandle = preloaded[path];
        preloaded.erase(path);
    }
    else
    {
        binkHandle = OpenBink(path, BINKNOFRAMEBUFFERS);
    }
    if (!binkHandle)
    {
        return;
    }

    DisplaySettings frame = driver->GetDisplaySettings();
    float displayWidth = PixelExtent(frame.width);
    float displayHeight = PixelExtent(frame.height);
    BINK *bink = binkHandle;
    aspectRatio = (displayWidth / displayHeight) / (PixelExtent(bink->width) / PixelExtent(bink->height));
    double ratio = aspectRatio;
    if ((ratio > 1.0f && !cropToFill) || (ratio < 1.0f && cropToFill))
    {
        double bound = displayWidth;
        float scaled = static_cast<float>(displayWidth / ratio);
        offsetX = (bound - scaled) * 0.5;
        offsetY = 0.0f;
        scaleX = (displayWidth / PixelExtent(bink->width)) / aspectRatio;
        scaleY = displayHeight / PixelExtent(bink->height);
    }
    else
    {
        double bound = displayHeight;
        float scaled = static_cast<float>(displayHeight * ratio);
        offsetY = (bound - scaled) * 0.5;
        offsetX = 0.0f;
        scaleX = displayWidth / PixelExtent(bink->width);
        scaleY = (displayHeight / PixelExtent(bink->height)) * aspectRatio;
    }
    playing = true;
    looping = loop;
    unsigned int key = BinkGetKeyFrame(bink, 1, BINKGETKEYNEXT | BINKGETKEYNOTEQUAL);
    if (key > 1)
    {
        keyFrameInterval = key - 1;
    }
}

// FUNCTION: 0x00469390
bool Renderer::MoviePlayerInternal::Play(const ECBase::ECString &name, bool loop)
{
    Multithreading::ScopedLock lock(&mutex, true);
    Stop();
    elapsedTime = 0.0f;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(name);
    if (driver != 0)
    {
        OpenMovie(path, loop);
        CreateFrameBuffers();
        playing = true;
    }
    ApplyVolume();
    return true;
}
