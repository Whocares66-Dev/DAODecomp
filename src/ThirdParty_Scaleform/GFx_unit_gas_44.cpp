// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxIMEManager.h"

class GFxIMEManagerImpl;

namespace
{
// Loads the IME status window movie and reports its state to the movie.
class StatusWindowLoader : public GASMovieClipLoader
{
    GFxIMEManager *pIMEManager;
    GFxIMEManagerImpl *pImpl;

  public:
    StatusWindowLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv);

    void NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget); // 0x009AEBF0
    void NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode,
                           int status); // 0x009AECB0
};

// FUNCTION: 0x009AEBC0
StatusWindowLoader::StatusWindowLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv)
    : GASMovieClipLoader(penv), pIMEManager(pimeManager), pImpl(pimImpl)
{
}

// Loads the IME language bar movie and reports its state to the movie.
class LangBarLoader : public GASMovieClipLoader
{
    GFxIMEManager *pIMEManager;
    GFxIMEManagerImpl *pImpl;

  public:
    LangBarLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv);

    void NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget); // 0x009AEF10
    void NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode,
                           int status); // 0x009AEFD0
};

// FUNCTION: 0x009AEEE0
LangBarLoader::LangBarLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv)
    : GASMovieClipLoader(penv), pIMEManager(pimeManager), pImpl(pimImpl)
{
}
} // namespace
