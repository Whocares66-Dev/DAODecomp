#include "Multithreading/ScopedLock.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "Renderer/MoviePlayerInternal.h"

// FUNCTION: 0x00469390
bool Renderer::MoviePlayerInternal::Play(const ECBase::ECString& name, bool loop)
{
    Multithreading::ScopedLock lock(&mutex, true);
    Stop();
    field48 = 0.0f;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(name);
    if (field4 != 0) {
        OpenMovie(path, loop);
        CreateFrameBuffers();
        playing = true;
    }
    ApplyVolume();
    return true;
}
