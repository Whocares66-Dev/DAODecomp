#include <windows.h>
#include "ECBase/ECString.h"

namespace Core
{
template <class T> class ListQueue
{
  public:
    int unk0;
    void *head;
    unsigned int count;
    T defaultValue;

    explicit ListQueue(T fallback = T());
    ~ListQueue() throw();
};
} // namespace Core
namespace std
{
template <class T> class vector
{
  public:
    int pad[4];
    explicit vector(unsigned int count);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

namespace Math
{
class Vector4f
{
  public:
    float v[4];
    Vector4f(bool unitW);
};
} // namespace Math

#include "Multithreading/Mutex.h"

namespace Eclipse
{
class PlatformWin32;
void *__cdecl CreateGraphics();
} // namespace Eclipse

class CClientExoApp
{
  public:
    static CClientExoApp *__cdecl CreateInstance();
};

class EclipseGame;

class EngineServices
{
  public:
    // The sole caller passes the game in ECX in both the GOG and EA builds.
    // The factory uses no stack arguments and does not inspect the context.
    static bool __fastcall CreateServices(EclipseGame *game);
};

#include "EC/ITimer.h"
namespace Graphics
{
class ISceneInstance;
}
class EclipseGame
{
  public:
    static float s_infinity;

    __forceinline void ResetTimers(double gameTime, double renderTime)
    {
        frameDeltaSeconds = static_cast<float>(gameTime);
        renderDeltaSeconds = static_cast<float>(renderTime);
        timerB4 = 0;
        timerB8 = 0;
    }

    int level;                           // +0x00
    ECBase::ECString str4;               // +0x04
    ECBase::ECString str20;              // +0x20
    Core::ListQueue<void *> scenes;      // +0x3c
    Graphics::ISceneInstance *mainScene; // +0x4c
    void *guiScene;                      // +0x50
    Math::Vector4f vec54;                // +0x54
    char pad64[0x70 - 0x64];
    float unk70;
    float unk74;
    float unk78;
    float unk7C;
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    Multithreading::Mutex mutex90; // +0x90
    float unkB0;
    EC::ITimer *timerB4;
    EC::ITimer *timerB8;
    float frameDeltaSeconds;
    float renderDeltaSeconds;
    int exitCodeField;                // +0xc4
    Eclipse::PlatformWin32 *platform; // +0xc8
    char padCC;
    unsigned char exitRequested;
    unsigned char applyGammaPending;
    unsigned int tickCount; // +0xd0
    ECBase::ECString strD4; // +0xd4
    ECBase::ECString strF0;
    ECBase::ECString str10C;
    ECBase::ECString startupScript;
    ECBase::ECString str144;
    ECBase::ECString str160;
    ECBase::ECString str17C; // +0x17c
    unsigned char unk198;
    unsigned char f199;
    int pendingStartupAction;
    ECBase::ECString str1A0; // +0x1a0
    unsigned int restartRequested;
    char pad1C0[4];
    ECBase::ECString str1C4; // +0x1c4
    unsigned char autosavingForRestart;
    int unk1E4;
    int f1E8;
    unsigned char unk1EC;
    unsigned char rendererReloadPending;
    bool unk1EE;
    char pad1EF;
    unsigned char unk1F0;
    unsigned char unk1F1;
    char pad1F2[2];
    unsigned char singleCore;
    char pad1F5[3];
    std::vector<unsigned int> vec1F8; // +0x1f8
    unsigned char f208;
    unsigned char f209;
    unsigned char f20a;
    unsigned char pausedForPendingChunks;
    unsigned char unk20C;
    char pad20D;
    unsigned char unk20E;
    unsigned char unk20F;
    int screenWidth;
    int screenHeight;
    ECBase::ECString voLanguage; // +0x218
    ECBase::ECString locale;     // +0x234
    unsigned char f250;
    unsigned char f251;
    char pad252[2];
    float captureFrameRate;
    unsigned char f258;
    unsigned char f259;
    unsigned char unk25A;
    unsigned char shutdownStarted;
    int frameCount;
    struct
    {
        Core::ListQueue<void *> list260;
    } pending; // +0x260
    unsigned char f270;

    void NoOp();
    EclipseGame(Eclipse::PlatformWin32 *platform);
};

// Constructs game state and creates the engine, graphics, and client services.
// FUNCTION: 0x0040DCB0
EclipseGame::EclipseGame(Eclipse::PlatformWin32 *platform)
    : level(-1), str4(), str20(), scenes(0), vec54(true), unk70(0.0f), unk74(4.0f), unk78(1.0f), unk7C(1.0f),
      unk80(0.0f), unk84(0.0f), unk88(0.0f), unk8C(1.0f), mutex90(true, 0), unkB0(60.0f),
      exitCodeField((ResetTimers(s_infinity, s_infinity), -1)), platform(platform), exitRequested(0),
      applyGammaPending(1), strD4(), strF0(), str10C(), startupScript(), str144(), str160(), str17C(), unk198(0),
      f199(0), pendingStartupAction(0), str1A0(), restartRequested(0), str1C4(), autosavingForRestart(0), unk1E4(0),
      f1E8(1), unk1EC(0), rendererReloadPending(0), unk1EE(0), unk1F0(0), unk1F1(0), singleCore(0), vec1F8(0), f208(0),
      f20a(0), pausedForPendingChunks(0), unk20C(0), unk20E(0), unk20F(0), screenWidth(0), screenHeight(0),
      voLanguage(L""), locale(L""), f250(0), f251(0), captureFrameRate(0.0f), f258(0), f259(0), unk25A(0),
      shutdownStarted(0), frameCount(0), f270(0)
{
    EngineServices::CreateServices(this);
    NoOp();
    tickCount = GetTickCount();
    Eclipse::CreateGraphics();
    CClientExoApp::CreateInstance();
}
