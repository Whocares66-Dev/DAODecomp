#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}
namespace Core {
template<class T> class ListQueue {
public:
    int unk0;
    void* head;
    unsigned int count;
    T defaultValue;

    explicit ListQueue(T fallback = T());
    ~ListQueue() throw();
};
}
namespace std {
template<class T> class vector {
public:
    int pad[4];
    explicit vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Math {
class Vector4f {
public:
    float v[4];
    Vector4f(bool unitW);
};
}

#include "Multithreading/Mutex.h"

namespace Eclipse {
class PlatformWin32;
void* __cdecl CreateGraphics();
}

class CClientExoApp {
public:
    static CClientExoApp* __cdecl CreateInstance();
};

class EclipseGame;

class EngineServices {
public:
    // The sole caller passes the game in ECX in both the GOG and EA builds.
    // The factory uses no stack arguments and does not inspect the context.
    static bool __fastcall CreateServices(EclipseGame* game);
};

#include "EC/ITimer.h"
namespace Graphics { class ISceneInstance; }
class EclipseGame {
public:
    static float s_infinity;

    __forceinline void ResetTimers(double gameTime, double renderTime) {
        unkBC = static_cast<float>(gameTime);
        unkC0 = static_cast<float>(renderTime);
        timerB4 = 0;
        timerB8 = 0;
    }

    int level;                       // +0x00
    std::wstring str4;                // +0x04
    std::wstring str20;               // +0x20
    Core::ListQueue<void*> scenes;          // +0x3c
    Graphics::ISceneInstance* mainScene; // +0x4c
    void* guiScene;                   // +0x50
    Math::Vector4f vec54;             // +0x54
    char pad64[0x70 - 0x64];
    float unk70;
    float unk74;
    float unk78;
    float unk7C;
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    Multithreading::Mutex mutex90;    // +0x90
    float unkB0;
    EC::ITimer* timerB4;
    EC::ITimer* timerB8;
    float unkBC;
    float unkC0;
    int exitCodeField;                // +0xc4
    Eclipse::PlatformWin32* platform; // +0xc8
    char padCC;
    unsigned char unkCD;
    unsigned char unkCE;
    unsigned int tickCount;           // +0xd0
    std::wstring strD4;               // +0xd4
    std::wstring strF0;
    std::wstring str10C;
    std::wstring startupScript;
    std::wstring str144;
    std::wstring str160;
    std::wstring str17C;              // +0x17c
    unsigned char unk198;
    unsigned char f199;
    int unk19C;
    std::wstring str1A0;              // +0x1a0
    unsigned int unk1BC;
    char pad1C0[4];
    std::wstring str1C4;              // +0x1c4
    unsigned char unk1E0;
    int unk1E4;
    int f1E8;
    unsigned char unk1EC;
    unsigned char unk1ED;
    bool unk1EE;
    char pad1EF;
    unsigned char unk1F0;
    unsigned char unk1F1;
    char pad1F2[2];
    unsigned char field1F4;
    char pad1F5[3];
    std::vector<unsigned int> vec1F8; // +0x1f8
    unsigned char f208;
    unsigned char f209;
    unsigned char f20a;
    unsigned char unk20B;
    unsigned char unk20C;
    char pad20D;
    unsigned char unk20E;
    unsigned char unk20F;
    int unk210;
    int unk214;
    std::wstring voLanguage;              // +0x218
    std::wstring locale;              // +0x234
    unsigned char f250;
    unsigned char f251;
    char pad252[2];
    float unk254;
    unsigned char f258;
    unsigned char f259;
    unsigned char unk25A;
    unsigned char field25b;
    int field25c;
    struct {
        Core::ListQueue<void*> list260;
    } pending;                        // +0x260
    unsigned char f270;

    void NoOp();
    EclipseGame(Eclipse::PlatformWin32* platform);
};

// Constructs game state and creates the engine, graphics, and client services.
// FUNCTION: 0x0040DCB0
EclipseGame::EclipseGame(Eclipse::PlatformWin32* platform)
    : level(-1), str4(), str20(), scenes(0), vec54(true),
      unk70(0.0f), unk74(4.0f), unk78(1.0f), unk7C(1.0f), unk80(0.0f), unk84(0.0f), unk88(0.0f), unk8C(1.0f),
      mutex90(true, 0), unkB0(60.0f),
      exitCodeField((ResetTimers(s_infinity, s_infinity), -1)), platform(platform),
      unkCD(0), unkCE(1),
      strD4(), strF0(), str10C(), startupScript(), str144(), str160(), str17C(),
      unk198(0), f199(0), unk19C(0), str1A0(), unk1BC(0), str1C4(),
      unk1E0(0), unk1E4(0), f1E8(1), unk1EC(0), unk1ED(0), unk1EE(0), unk1F0(0), unk1F1(0), field1F4(0),
      vec1F8(0),
      f208(0), f20a(0), unk20B(0), unk20C(0), unk20E(0), unk20F(0), unk210(0), unk214(0),
      voLanguage(L""), locale(L""),
      f250(0), f251(0), unk254(0.0f), f258(0), f259(0), unk25A(0), field25b(0), field25c(0),
      f270(0)
{
    EngineServices::CreateServices(this);
    NoOp();
    tickCount = GetTickCount();
    Eclipse::CreateGraphics();
    CClientExoApp::CreateInstance();
}

