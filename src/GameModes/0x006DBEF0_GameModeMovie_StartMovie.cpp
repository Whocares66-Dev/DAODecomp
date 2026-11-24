#include "ECBase/ECString.h"
#include "Graphics.h"  // verified class header (tools/adopt.py)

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

// Graphics exposes its vtable word, but not the movie-interface slot.
typedef GfxObj* (__thiscall *GetMovieInterface)(Graphics*);
extern Graphics* g_graphics;

class GameModeMovie {
public:
    static bool __stdcall StartMovie(ECBase::ECString* name);
};

// FUNCTION: 0x006DBEF0
bool __stdcall GameModeMovie::StartMovie(ECBase::ECString* name)
{
    if (reinterpret_cast<GetMovieInterface*>(g_graphics->unk0)[48](g_graphics) != 0) {
        ECBase::ECString local(*name);
        if ((int)name->find(L':', 0) >= 0 || ECResMan::Manager()->ResolveFilePath(&local)) {
            GfxObj* obj = reinterpret_cast<GetMovieInterface*>(g_graphics->unk0)[48](g_graphics);
            return obj->vf1(&local, 0);
        }
        return false;
    }
    return false;
}
