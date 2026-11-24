#include "gfx/GRefCount.h"
#include "GFxState.h"
#include "GFxResource.h"
#include "GFxMovieView.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageReceiver.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"
#include "WStringMap.h"
#include "DefaultSet.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>
extern int DAT_00C3FAE8;

// The loader's three states, as the matched copy constructor 0x00517C50 has them: the game's loader layer is newer
// than include/gfx (dev/2026-11-24-cluster-SG.md, SL section); its root header is still to be settled from the exe.
class GFxJpegSupport : public GFxState { public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            GRefCountBaseImpl::InitNewRefCountMem((GRefCountBaseImpl*)p);
        }
        return p;
    }
    void operator delete(void*);
 GFxJpegSupport(); };
class __declspec(novtable) GFxZlibSupportBase : public GFxState { public: GFxZlibSupportBase() : GFxState(0x1d) {} };
class GFxZlibSupport : public GFxZlibSupportBase { public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            GRefCountBaseImpl::InitNewRefCountMem((GRefCountBaseImpl*)p);
        }
        return p;
    }
    void operator delete(void*);
 virtual void* vfunction2(int); virtual void FUN_0090CDE0(struct GFxStream*, unsigned char*, unsigned); GFxZlibSupport() {} virtual ~GFxZlibSupport() {} };
class __declspec(novtable) GFxFileOpenerBase : public GFxState { public: GFxFileOpenerBase():GFxState(10) { DAT_00C3FAE8=0; } };
class GFxFileOpener : public GFxFileOpenerBase { public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            GRefCountBaseImpl::InitNewRefCountMem((GRefCountBaseImpl*)p);
        }
        return p;
    }
    void operator delete(void*);
 virtual void* vfunction2(const char*); virtual __int64 vfunction3(const char*); virtual struct GFxFile* OpenFileChecked(const char*, struct GFxLog*); GFxFileOpener() {} virtual ~GFxFileOpener() {} };
class GFxLoader { public: GFxLoader(const GPtr<GFxFileOpener>&,const GPtr<GFxZlibSupport>&,const GPtr<GFxJpegSupport>&); ~GFxLoader(); int pad[3]; };

// Their headers still carry their own std (GuiCommands.h, GUI/ScaleformAtlas.h): declared here until they are real.
class GuiCommands { public: GuiCommands(); ~GuiCommands(); int pad[10]; };
namespace GUI { class ScaleformAtlas { public: ScaleformAtlas(); ~ScaleformAtlas(); int pad[26]; }; }

class GuiMovie;
namespace Graphics { class MaterialState; }

namespace GUI {
// 0x204 bytes (GUISystem::Initialize 0x00523E04); the members' offsets are in the address library's structs.csv.
class ScaleformManager : public Messages::MessageReceiver {
public:
    GFxLoader loader;                                          // +0x08
    bool unk14;                                                // +0x14
    bool running;                                              // +0x15
    bool unk16;                                                // +0x16
    // The values are GFxMovieDefs (its constructor 0x00515CE0 adds and drops references through GFxResource's AddRef and
    // Release); gfx/GFxMovieDef.h cannot be included beside the root GFxResource.h yet, so the map holds the base.
    WStringMap<GPtr<GFxResource> > movieDefs;                  // +0x18
    WStringMap<GPtr<GFxMovieView> > movieViews;                // +0x44
    DefaultSet<GuiMovie*> movies;                              // +0x70
    ECBase::ECDynArray<GuiMovie*> hoveredMovies;               // +0x80
    ECBase::ECDynArray<GuiMovie*> draggedMovies;               // +0x90
    GuiMovie* pressedMovie;                                    // +0xA0
    int unkA4;                                                 // +0xA4
    GuiCommands commands;                                      // +0xA8
    ScaleformAtlas atlas;                                      // +0xD0
    SmartData::SmartObject smartObject;                        // +0x138
    SmartData::Attribute<bool> enableDebugMovie;               // +0x190
    SmartData::Attribute<ECBase::ECString> platform;           // +0x1A0
    ECBase::ECString keyboardFilter;                           // +0x1C8
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> > sharedAtlasTextures;  // +0x1E4
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> > iconAtlasTextures;    // +0x1F4
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
    ScaleformManager();
    // The names are by-value strings: each gets its own stack slot and EH state, read in place (0x00517A4B..).
    __forceinline void RegisterObject(ECBase::ECString name) {
        SmartData::TokenManager::Get()->RegisterToken(name, &smartObject);
    }
    __forceinline void RegisterAttribute(ECBase::ECString name, SmartData::IAttribute* attribute) {
        smartObject.AddNamedMember(name, attribute);
    }
    __forceinline void SetPlatform(ECBase::ECString text) { platform.Set(text); }
};
}
extern GUI::ScaleformManager* g_scaleformManager;
// The layout the exe uses (structs.csv), checked at compile time.
typedef char ScaleformManagerSize[sizeof(GUI::ScaleformManager) == 0x204 ? 1 : -1];
typedef char ScaleformManagerMovies[offsetof(GUI::ScaleformManager, movies) == 0x70 ? 1 : -1];
typedef char ScaleformManagerCommands[offsetof(GUI::ScaleformManager, commands) == 0xA8 ? 1 : -1];
typedef char ScaleformManagerSmartObject[offsetof(GUI::ScaleformManager, smartObject) == 0x138 ? 1 : -1];
typedef char ScaleformManagerPlatform[offsetof(GUI::ScaleformManager, platform) == 0x1A0 ? 1 : -1];
typedef char ScaleformManagerKeyboard[offsetof(GUI::ScaleformManager, keyboardFilter) == 0x1C8 ? 1 : -1];
typedef char TokenManagerSize[sizeof(SmartData::TokenManager) == 0xA8 ? 1 : -1];
typedef char TokenManagerLookups[offsetof(SmartData::TokenManager, lookups) == 0x40 ? 1 : -1];

// FUNCTION: 0x00517790
GUI::ScaleformManager::ScaleformManager()
 : loader(*new GFxFileOpener, *new GFxZlibSupport, *new GFxJpegSupport),
   unk14(false), running(true), unk16(false), movieDefs(GPtr<GFxResource>()), movieViews(GPtr<GFxMovieView>()),
   movies(0), hoveredMovies(0), draggedMovies(0), pressedMovie(0), enableDebugMovie(true), platform(ECBase::ECString()),
   sharedAtlasTextures(0), iconAtlasTextures(0)
{
    g_scaleformManager = this;
    RegisterObject(ECBase::ECString(L"Scaleform"));
    RegisterAttribute(ECBase::ECString(L"EnableDebugMovie"), &enableDebugMovie);
    RegisterAttribute(ECBase::ECString(L"Platform"), &platform);
    SetPlatform(ECBase::ECString(L"PC"));
}
