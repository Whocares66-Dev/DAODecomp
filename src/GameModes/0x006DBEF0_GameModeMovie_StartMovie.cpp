#include "Graphics.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    int find(int ch, int pos);
    int pad0[3];
    wchar_t buf[8];
};
}

namespace ECResMan {
class ResMan {
public:
    bool ResolveFilePath(std::wstring* inOutName);
};
ResMan* __cdecl Manager();
}

class GfxObj {
public:
    virtual void vf0();
    virtual bool vf1(std::wstring* name, int flag);
};

// Graphics exposes its vtable word, but not the movie-interface slot.
typedef GfxObj* (__thiscall *GetMovieInterface)(Graphics*);
extern Graphics* g_graphics;

class GameModeMovie {
public:
    static bool __stdcall StartMovie(std::wstring* name);
};

// FUNCTION: 0x006DBEF0
bool __stdcall GameModeMovie::StartMovie(std::wstring* name)
{
    if (reinterpret_cast<GetMovieInterface*>(g_graphics->unk0)[48](g_graphics) != 0) {
        std::wstring local(*name);
        if (name->find(0x3a, 0) >= 0 || ECResMan::Manager()->ResolveFilePath(&local)) {
            GfxObj* obj = reinterpret_cast<GetMovieInterface*>(g_graphics->unk0)[48](g_graphics);
            return obj->vf1(&local, 0);
        }
        return false;
    }
    return false;
}
