#include "ECBase/ECString.h"
#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"

namespace ECResMan {
class ResMan {
public:
    bool ResolveFilePath(ECBase::ECString* inOutName);
};
ResMan* __cdecl Manager();
}

class GfxObj {
public:
    virtual void vf0();
    virtual bool vf1(ECBase::ECString* name, int flag);
};

extern Eclipse::IGraphicsInternal* g_graphics;

class GameModeMovie {
public:
    static bool __stdcall StartMovie(ECBase::ECString* name);
};

// FUNCTION: 0x006DBEF0
bool __stdcall GameModeMovie::StartMovie(ECBase::ECString* name)
{
    if (g_graphics->GetMoviePlayer() != 0) {
        ECBase::ECString local(*name);
        if ((int)name->find(L':', 0) >= 0 || ECResMan::Manager()->ResolveFilePath(&local)) {
            GfxObj* obj = (GfxObj*)g_graphics->GetMoviePlayer();
            return obj->vf1(&local, 0);
        }
        return false;
    }
    return false;
}
