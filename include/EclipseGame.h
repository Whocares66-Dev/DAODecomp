#pragma once
// EclipseGame: the game application object (0x280 bytes: Create 0x0040DF70
// pushes 0x280 before operator new, then the constructor 0x0040DCB0). Every
// member below is stored by the constructor or read by the function named at
// it.
#include "Eclipse/IPlatform.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Core/ListQueue.h"
#include "Destroyer.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include "EC/ITimer.h"
#include "Graphics/IBaseObject.h"
class Rect;

class AddInsManager;
class OnlineFeatures;
namespace Graphics
{
class ISceneInstance;
}
namespace GraphicsStructures
{
class Object;
}
namespace Eclipse
{
class PlatformWin32;
}

class EclipseGame
{
  public:
    EclipseGame(Eclipse::PlatformWin32 *platform);                           // 0x0040DCB0
    ~EclipseGame();                                                          // 0x00406E10
    void InitDebugHooks();                                                   // 0x005BDCF0 (folded no-op)
    static EclipseGame *Create(Eclipse::PlatformWin32 *platform);            // 0x0040DF70
    static void __cdecl Destroy();                                           // 0x00407E00
    static EclipseGame *Get();                                               // 0x00401F30: mov eax,[0x00C1D0A0]
    bool AreCoreRimFilesLoaded();                                            // 0x004021C0 (never reads this)
    ECBase::ECString ReadInstalledCode();                                    // 0x00402270 (never reads this)
    ECBase::ECString CodeToLocaleName(const ECBase::ECString &languageCode); // 0x00402390 (never reads this)
    bool FindLanguageEntry(const ECBase::ECString &path, const ECBase::ECString &label, ECBase::ECString &wanted,
                           ECBase::ECDynArray<ECBase::ECString> &fallbacks, ECBase::ECString &out); // 0x00409EA0
    AddInsManager *GetAddInManager();    // 0x004028F0: the AddInsManager global's address
    void LoadAddInsXml(bool skipRescan); // 0x00402CE0
    OnlineFeatures *GetOnlineFeatures(); // 0x00402900: the OnlineFeatures global's address
    void DispatchInput();                // 0x004025B0
    bool LaunchDebugServer();            // 0x004027F0

    int Run(const ECBase::ECString &commandLine); // 0x00410D30
    bool Update();                                // 0x00412EB0
    void FrameStep();                             // 0x004025C0
    bool UpdateRenderTimer();                     // 0x00402690
    void RequestExit(int exitCode)                // 0x00401BD0
    {
        Multithreading::ScopedLock lock(&exitMutex, false);
        lock.Lock(-1);
        exitCodeField = exitCode;
        exitRequested = 1;
    }
    void Restart(bool restart);                                                    // 0x00403E30
    void Shutdown();                                                               // 0x004031F0
    bool IsConsoleEnabled();                                                       // 0x0054F810 (folded getter)
    bool IsInputSuspended();                                                       // 0x004028A0
    int IsCapturingMovie();                                                        // 0x0068CD60
    void PauseWhileChunksPending();                                                // 0x00405000
    Rect GetClientRect();                                                          // 0x004027C0
    void SetDisplayMode(int width, int height, bool fullscreen);                   // 0x004027E0
    void SetTextureQuality(int level);                                             // 0x00402E30
    void SetCurrentScene(Graphics::ISceneInstance *scene);                         // 0x004028C0
    Graphics::ISceneInstance *CreateScene(bool createCamera, bool createGuiScene); // 0x0040AE60
    void CreateScenes();                                                           // 0x0040AFE0
    void DestroyScene(Graphics::ISceneInstance *scene);                            // 0x004068C0
    void RemoveQueuedSceneObjects();                                               // 0x00410F00
    bool CreateGUISystem();                                                        // 0x004063B0
    void ProcessCommandLine(const ECBase::ECString &commandLine,
                            bool applyDirs); // 0x00407E30
    void ProcessCommandLineOption(ECBase::ECString *key, ECBase::ECString *value,
                                  bool applyDirs); // 0x00404B10
    void ProcessCommandIni();                      // 0x00405A40
    void SetUpFileAliases();                       // 0x0040F000
    ECBase::ECString GetLocaleOverride();          // 0x005DD800
    ECBase::ECString GetVOLanguageOverride();      // 0x005DD7D0
    ECBase::ECString &GetAutoLoginModule()
    {
        return autoLoginModule;
    }
    ECBase::ECString GetStartupScript();            // 0x006C5370
    void SetStartupScript(ECBase::ECString script); // 0x006C5310

    bool Initialize();                // 0x0040E850
    bool InitializeGame();            // 0x00404350
    void LoadCoreRimFiles();          // 0x00402100
    bool InitializeGraphics();        // 0x0040E4F0
    bool InitializeSound();           // 0x00404260
    bool InitializeInput();           // 0x00402E10
    bool InitializeConsole();         // 0x00402E20
    bool InitializePhysics();         // 0x00401FD0
    bool InitializeFacialAnimation(); // 0x00401FF0
    bool InitializeGUISounds();       // 0x00402060
    bool InitializeWorldDatabase();   // 0x00401FB0
    bool InitializeOnlineFeatures();  // 0x00403220
    bool ShutdownStart();             // 0x00401FA0
    bool ShutdownWorldDatabase();     // 0x00401FC0
    bool ShutdownPhysics();           // 0x00401FE0
    bool ShutdownFacialAnimation();   // 0x00402000
    bool ShutdownGraphics();          // 0x00402010
    bool ShutdownGUI();               // 0x00402070
    bool ShutdownSound();             // 0x00402080
    bool ShutdownGame();              // 0x00402090
    bool ShutdownUtilities();         // 0x00402CB0
    bool ShutdownResourceManager();   // 0x00403E70
    bool ShutdownSystems();           // 0x004044F0

    static int s_exitCode;   // 0x00C1D094
    static float s_infinity; // 0x00C1D190: the frame timers' reset value (constructor 0x0040DCB0)

    int level;                           // +0x0: -1 0x0040DCDC
    ECBase::ECString textureQualityName; // +0x4: 0x0040DCE2; SetTextureQuality 0x00402E30 assigns "high" or
                                         // "medium", the packages\core\textures\<name> folder
    ECBase::ECString installDirectory;   // +0x20: 0x0040DCF0; ".\" or the directory holding modules\,
                                         // the root of the PACKAGES and BUILD_ADDINS aliases
    Core::ListQueue<Graphics::ISceneInstance *> scenes; // +0x3C: CreateScene calls push_back at 0x0040AFB9
    Graphics::ISceneInstance *mainScene; // +0x4C: CreateScenes stores the CreateScene result at 0x0040AFF3
    Graphics::ISceneInstance *guiScene;  // +0x50: the main camera's GetScene result at 0x0040B013
    Quaternion vec54;                    // +0x54: 0x0040DD0D Quaternion(true)
    int unk64;                           // +0x64
    int unk68;                           // +0x68
    int unk6C;                           // +0x6C
    float unk70;                         // +0x70: 0x0040DD14 fst (0.0)
    float unk74;                         // +0x74: 0x0040DD20 from [0xadef1c]
    float unk78;                         // +0x78: 0x0040DD2B (1.0)
    float unk7C;                         // +0x7C: 0x0040DD2E (1.0)
    float unk80;                         // +0x80: 0x0040DD37 (1.0)
    float unk84;                         // +0x84: 0x0040DD3D (1.0)
    float unk88;                         // +0x88: 0x0040DD49 (1.0)
    float unk8C;                         // +0x8C: 0x0040DD31 (1.0)
    Multithreading::Mutex exitMutex;     // +0x90: 0x0040DD49 Mutex(true, 1); RequestExit 0x00401BD0 locks it
    float unkB0;                         // +0xB0: 0x0040DD58 from [0xadef18]
    EC::ITimer *frameTimer;            // +0xB4: 0x0040DD7B zeroed; FrameStep 0x004025C0 sets frameDeltaSeconds from it
    EC::ITimer *renderTimer;           // +0xB8: 0x0040DD81 zeroed; UpdateRenderTimer 0x00402690 sets renderDeltaSeconds
    float frameDeltaSeconds;           // +0xBC: 0x0040DD6A from s_infinity
    float renderDeltaSeconds;          // +0xC0: 0x0040DD75 from s_infinity
    int exitCodeField;                 // +0xC4: 0x00401C1F in RequestExit
    Eclipse::IPlatform *platform;      // +0xC8: 0x007EDFF3 (the explore camera's input read)
    unsigned char unkCC;               // +0xCC
    unsigned char exitRequested;       // +0xCD: 0x0040DD97 cleared; RequestExit sets it
    unsigned char applyGammaPending;   // +0xCE: 0x0040DD9D set to 1
    unsigned int tickCount;            // +0xD0: 0x0040DF48 GetTickCount
    ECBase::ECString writeDirectory;   // +0xD4: 0x0040DDA4; the writedir option
    ECBase::ECString autoLoginModule;  // +0xF0, command-line autologin value
    ECBase::ECString str10C;           // +0x10C: 0x0040DDC4
    ECBase::ECString startupScript;    // +0x128: 0x0040DDD4
    ECBase::ECString startupCutscene;  // +0x144: 0x0040DDE4; the runcutscene option
    ECBase::ECString cutsceneStage;    // +0x160: 0x0040DDF4; the cutscenestage option
    ECBase::ECString startAreaTag;     // +0x17C: 0x0040DE04; GameModeLoading's arrival area
    unsigned char blueScreen;          // +0x198: 0x0040DE14
    unsigned char greenScreen;         // +0x199: 0x00404E64 in ProcessCommandLineOption
    int pendingStartupAction;          // +0x19C: 0x0040DE20
    ECBase::ECString externalSaveName; // +0x1A0: 0x0040DE26; Update passes it to SendLoadExternalSave
    unsigned int restartRequested;     // +0x1BC: 0x0040DE36
    int hasPendingUpdate;              // +0x1C0
    ECBase::ECString updateArguments;  // +0x1C4: 0x0040DE3C; WinMain restarts with them
    unsigned char autosavingForRestart;  // +0x1E0: 0x0040DE4D
    int unk1E4;                          // +0x1E4: 0x0040DE53
    int startMenuEnabled;                // +0x1E8: 0x00404BED in ProcessCommandLineOption (1 in the
                                         // constructor; autologin and autoload clear it)
    unsigned char unk1EC;                // +0x1EC
    unsigned char rendererReloadPending; // +0x1ED
    unsigned char consoleActive;         // +0x1EE
    unsigned char unk1EF;                // +0x1EF
    unsigned char isInitialized;         // +0x1F0
    unsigned char unk1F1;                // +0x1F1
    unsigned char unk1F2;                // +0x1F2
    unsigned char unk1F3;                // +0x1F3
    bool singleCore;                     // +0x1F4: 0x00410E18 in Run
    ECBase::ECDynArray<Graphics::IBaseObject *> queuedSceneObjects; // +0x1F8: 0x0040DE87 (RemoveQueuedSceneObjects
                                                                    // 0x00410F00 deletes its elements)
    unsigned char disableCutscenes;                                 // +0x208: 0x00404462 in InitializeGame
    unsigned char disableIntroMovies;                               // +0x209: 0x0040447B in InitializeGame
    unsigned char stfu;                                             // +0x20A: 0x0040445B in InitializeGame
    bool pausedForPendingChunks;                                    // +0x20B: set while paused for pending chunks
    unsigned char unk20C;                                           // +0x20C
    unsigned char unk20D;                                           // +0x20D
    unsigned char unk20E;                                           // +0x20E
    unsigned char unk20F;                                           // +0x20F
    int screenWidth;                                                // +0x210
    int screenHeight;                                               // +0x214
    ECBase::ECString voLanguage;                                    // +0x218: 0x0040DECC
    ECBase::ECString locale;                                        // +0x234: 0x0040DEE1
    unsigned char hideGui;                  // +0x250: 0x00404DE9 in ProcessCommandLineOption (capturemovie)
    unsigned char startupCutsceneRequested; // +0x251: 0x00404ED3 in ProcessCommandLineOption (runcutscene)
    float captureFrameRate;                 // +0x254: 0x0040DEEE
    unsigned char forceFullDetail;          // +0x258: 0x00404E25 in ProcessCommandLineOption (capturemovie)
    unsigned char capturingMovie;           // +0x259: 0x00404CEA in ProcessCommandLineOption (capturemovie)
    unsigned char unk25A;                   // +0x25A
    unsigned char shutdownStarted;          // +0x25B: 0x0040DF18
    int frameCount;                         // +0x25C: 0x0040DF1E
    Destroyer pending;            // +0x260: 0x0040DF24 constructs its queue, 0x0062CFEA adds an ability instance.
    bool developerConsoleEnabled; // +0x270: 0x00404F56 in ProcessCommandLineOption
    int unk274;                   // +0x274
    int unk278;                   // +0x278
    int unk27C;                   // +0x27C

  private:
    bool OnInitializeConsole(); // 0x004137C0 (folded with Stub::ReturnTrue)
    bool ShutdownConsole();     // 0x004137C0 (folded with Stub::ReturnTrue)
    bool ShutdownInput();       // 0x004137C0 (folded with Stub::ReturnTrue)
};

EclipseGame *GetEclipseGame(); // 0x00402CA0
