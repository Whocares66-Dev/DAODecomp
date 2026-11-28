#include "Renderer/MoviePlayerInternal.h"
#include "Multithreading/ScopedLock.h"
#include "Graphics/GraphicsDriver.h"
#include <BINK.h>

extern "C" __declspec(dllimport) unsigned __stdcall BinkGetKeyFrame(BINK *bink, unsigned frame, int flags);

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}
} // namespace ECBase

typedef StringMap<unsigned int, ECBase::ECString>::Map MovieMap;
template <> unsigned int &MovieMap::operator[](const ECBase::ECString &);
template <> MovieMap::size_type MovieMap::erase(const ECBase::ECString &);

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
