#include "Renderer/MoviePlayerInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "Multithreading/ScopedLock.h"

namespace BinkVideo
{
void ReleaseDrawResources(Graphics::GraphicsDriver *driver);
}

// From src/Video/0x00468450_Graphics_IMoviePlayer_IMoviePlayer.cpp
// FUNCTION: 0x00468450
inline Graphics::IMoviePlayer::~IMoviePlayer()
{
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
