namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> class list {
public:
    int pad[4];
    ~list() throw();
};
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
class Mutex {
public:
    char pad[0x34];
    ~Mutex();
};
}

namespace Eclipse {
void __cdecl DestroyGraphics();
}

class CClientExoApp {
public:
    static void __cdecl DestroyInstance();
};

class EclipseGame {
public:
    int pad0;
    std::wstring str4;                // +0x04
    std::wstring str20;               // +0x20
    std::list<void*> scenes;          // +0x3c
    void* mainScene;                  // +0x4c
    void* guiScene;                   // +0x50
    char pad1[0x90 - 0x54];
    Multithreading::Mutex mutex90;    // +0x90
    char pad2[0xd4 - 0xc4];
    std::wstring strD4;
    std::wstring strF0;
    std::wstring str10C;
    std::wstring str128;
    std::wstring str144;
    std::wstring str160;
    std::wstring str17C;
    char pad3[0x1a0 - 0x198];
    std::wstring str1A0;
    char pad4[0x1c4 - 0x1bc];
    std::wstring str1C4;
    char pad5[0x1f8 - 0x1e0];
    std::vector<void*> vec1F8;
    char pad6[0x218 - 0x208];
    std::wstring str218;
    std::wstring str234;
    char pad7[0x260 - 0x250];
    std::list<void*> list260;
    ~EclipseGame();
};

// FUNCTION: 0x00406E10
EclipseGame::~EclipseGame()
{
    CClientExoApp::DestroyInstance();
    Eclipse::DestroyGraphics();
}
