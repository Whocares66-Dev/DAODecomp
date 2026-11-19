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

#define DAO_VF(n) virtual void unk##n();
class Graphics {
public:
    DAO_VF(0) DAO_VF(1) DAO_VF(2) DAO_VF(3) DAO_VF(4) DAO_VF(5) DAO_VF(6) DAO_VF(7)
    DAO_VF(8) DAO_VF(9) DAO_VF(10) DAO_VF(11) DAO_VF(12) DAO_VF(13) DAO_VF(14) DAO_VF(15)
    DAO_VF(16) DAO_VF(17) DAO_VF(18) DAO_VF(19) DAO_VF(20) DAO_VF(21) DAO_VF(22) DAO_VF(23)
    DAO_VF(24) DAO_VF(25) DAO_VF(26) DAO_VF(27) DAO_VF(28) DAO_VF(29) DAO_VF(30) DAO_VF(31)
    DAO_VF(32) DAO_VF(33) DAO_VF(34) DAO_VF(35) DAO_VF(36) DAO_VF(37) DAO_VF(38) DAO_VF(39)
    DAO_VF(40) DAO_VF(41) DAO_VF(42) DAO_VF(43) DAO_VF(44) DAO_VF(45) DAO_VF(46) DAO_VF(47)
    virtual GfxObj* vf48();
};
extern Graphics* g_graphics;

class GameModeMovie {
public:
    static bool __stdcall StartMovie(std::wstring* name);
};

// FUNCTION: 0x006DBEF0
bool __stdcall GameModeMovie::StartMovie(std::wstring* name)
{
    if (g_graphics->vf48() != 0) {
        std::wstring local(*name);
        if (name->find(0x3a, 0) >= 0 || ECResMan::Manager()->ResolveFilePath(&local)) {
            GfxObj* obj = g_graphics->vf48();
            return obj->vf1(&local, 0);
        }
        return false;
    }
    return false;
}
