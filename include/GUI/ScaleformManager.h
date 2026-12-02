#pragma once
class MessageRegistry;
#include "NoWinClassMacros.h"
// GUI::ScaleformManager (allocated 0x204 bytes: GUISystem::Initialize
// 0x00523DD0 pushes 0x204 before the constructor 0x00517790): the Scaleform
// movie host, owned by the GUISystem. Base Messages::MessageReceiver (its
// StaticClassInfo links straight to MessageReceiver's, GetClassInfo
// 0x00517BF0). Layout (sizeof 0x204): the extents below are the ones the
// constructor 0x00517790 builds and the methods use; members whose types need
// GFx loader/cache types or other undeclared classes are byte arrays of their
// proven extent. Each offset is cited in the address library's structs.csv with
// its instruction evidence. The constructor, copy constructor, Clone and
// destructor stay in their private-view files.
#include "Messages/MessageReceiver.h"
#include "Messages/ClassInfo.h"
#include "ECBase/ECString.h"
#include "GFxLoader.h"
#include "gfx/GFxPlayer.h"
#include "WStringMap.h"
#include "NoWinClassMacros.h"
#include "DefaultSet.h"
#include "GuiCommands.h"
#include "GUI/ScaleformAtlas.h"
#include "SmartData/SmartObject.h"
#include "Multithreading/SynchSafePointer.h"
namespace Graphics
{
class Texture;
}
#include <vector>
class GUICursorLeftButtonDblClickMessage;
class GUICursorLeftButtonDownMessage;
class GUICursorLeftButtonUpMessage;
class GUICursorMiddleButtonDblClickMessage;
class GUICursorMiddleButtonDownMessage;
class GUICursorMiddleButtonUpMessage;
class GUICursorRightButtonDblClickMessage;
class GUICursorRightButtonDownMessage;
class GUICursorRightButtonUpMessage;
class GUICursorScrollDownMessage;
class GUICursorScrollUpMessage;
class PlayMovieMessage;
class StopMovieMessage;
class GuiMovie;
class GFxMovieDef;
class GFxMovieView;
class GImageInfoBase;
template <class C> class GPtr;
namespace GUI
{
struct ImageCreateInfo;
class ScaleformManager : public Messages::MessageReceiver
{
  public:
    DAO_DECLARE_CLASS_INFO(&Messages::MessageReceiver::s_classInfo)
    void *CreateAtlasImage(ImageCreateInfo &info); // 0x00511A70
    // EclipseGFxImageLoader::LoadImage 0x00517390 forwards its URL here
    // (ret 4; "img://" and "imgps://" URLs, atlas regions first).
    GImageInfoBase *LoadImage(const char *purl);     // 0x00516A20
    ScaleformManager();                              // 0x00517790
    ScaleformManager(const ScaleformManager &other); // 0x00517C50
    virtual Messages::ClassInfo *GetClassInfo();     // slot 0, 0x00517BF0
    virtual Messages::MessageReceiver *Clone();      // slot 1, 0x005182D0
    virtual int RegisterClass();                     // slot 2, 0x00517C20
    virtual void RegisterMessageHandlers();          // slot 3, 0x005166C0
    virtual ~ScaleformManager();                     // slot 4, 0x00518340 (deleting)
    void DeliverAllTokens(bool paused);              // 0x00511CA0
    // No this: StopMovie's call at 0x00511959 sets no ecx and pops its one
    // argument (add esp,4 at 0x0051195E).
    static int *MouseToViewport(int *pos); // 0x00510850
    // Members called with this in ecx: MapKeyCode at 0x00514E33 (mov ecx,edi),
    // SetKeyboardFilter at 0x0051C7B0 (g_scaleformManager), ResizeView at
    // 0x00514AB1 (OpenMovie's this), OpenMovie at 0x00514C7E (ecx kept) and
    // 0x00523C3F, the movie-name ones at 0x0052402B, 0x00523CDF, 0x00523C9F,
    // 0x005240AE (GUISystem's manager); FindMovie keeps ecx (mov ebx,ecx at
    // 0x00511738).
    int MapKeyCode(int key);                                   // 0x00510930
    void DispatchFSCommand(void *source, char *name, int arg); // 0x00510980
    void DispatchExternalInterface(void *obj, char *name, int a3,
                                   int a4);                 // 0x005109B0
    void SetKeyboardFilter(const ECBase::ECString &filter); // 0x005110F0
    void ResizeView(GFxMovieView *view);                    // 0x005111B0
    ::GuiMovie *FindMovie(const ECBase::ECString &name);    // 0x00511730
    void StopMovie(const ECBase::ECString &name);           // 0x00511940
    void PlayOutro(const ECBase::ECString &name);           // 0x005119F0
    void OpenMovie(int sceneId, const ECBase::ECString &name, int layer,
                   unsigned int flags);                   // 0x00514B10
    void DispatchMouseDown(int button, bool doubleClick); // 0x00512340
    void DispatchMouseUp(int button);                     // 0x00512480
    // The movie definition by hidden return pointer (PreloadMovieDef passes it at
    // 0x00514AF5 and releases it with GFxResource::Release 0x0090BB60).
    GPtr<GFxMovieDef> GetMovieDef(const ECBase::ECString &name);      // 0x005146E0
    GPtr<GFxMovieView> CreateMovieView(const ECBase::ECString &name); // 0x00514940
    void PreloadMovieDef(const ECBase::ECString &name);               // 0x00514AF0
    void *CreateAtlasImage(ImageCreateInfo &createInfo);              // 0x00511A70
    GImageInfoBase *LoadImage(const char *purl);                      // 0x00516A20
    void PreloadSharedAtlases();                                      // 0x00518060
    void SetRunning(bool on);                                         // 0x005118C0 (ret 4; writes [ecx+0x15])
    bool MouseOverInterface();                                        // 0x00511420
    bool HasMovie(const ECBase::ECString &name);                      // 0x005117C0
    void HideMovie(const ECBase::ECString &name);                     // 0x00511990
    void RemoveMovie(const ECBase::ECString &name, bool alsoUnload);  // 0x005151C0
    void CollectUnshownMovies(void *outVector);                       // 0x00515290
    void RemoveUnshownMovies();                                       // 0x00515320
    void MoviesUnderPoint(const int *point,
                          std::vector<GuiMovie *> &outVector); // 0x00515560
    void SendKeysAndText();                                    // 0x00514C90
    void SendMouseMoves();                                     // 0x00515680
    void LoadAtlasDescriptors();                               // 0x00515A70
    void Initialize(const ECBase::ECString &language);         // 0x00515FE0
    void Update(float a, float b, bool paused);                // 0x00516760
    void LoadIconAtlases();                                    // 0x00518190
    void ClearTextureList1F4();                                // 0x005182C0
    void UpdateAllLayouts();                                   // 0x00511D20
    void StopAllMovies();                                      // 0x005151F0
    void StartDragging(void *movie);                           // 0x005159A0
    void StopDragging(void *movie);                            // 0x005129F0
    bool HandleMessage_GUICursorLeftButtonDblClickMessage(
        const ::GUICursorLeftButtonDblClickMessage &message);                                           // 0x00512980
    bool HandleMessage_GUICursorLeftButtonDownMessage(const ::GUICursorLeftButtonDownMessage &message); // 0x00512960
    bool HandleMessage_GUICursorLeftButtonUpMessage(const ::GUICursorLeftButtonUpMessage &message);     // 0x00512970
    bool HandleMessage_GUICursorMiddleButtonDblClickMessage(
        const ::GUICursorMiddleButtonDblClickMessage &message); // 0x005129E0
    bool HandleMessage_GUICursorMiddleButtonDownMessage(
        const ::GUICursorMiddleButtonDownMessage &message);                                             // 0x005129C0
    bool HandleMessage_GUICursorMiddleButtonUpMessage(const ::GUICursorMiddleButtonUpMessage &message); // 0x005129D0
    bool HandleMessage_GUICursorRightButtonDblClickMessage(
        const ::GUICursorRightButtonDblClickMessage &message);                                            // 0x005129B0
    bool HandleMessage_GUICursorRightButtonDownMessage(const ::GUICursorRightButtonDownMessage &message); // 0x00512990
    bool HandleMessage_GUICursorRightButtonUpMessage(const ::GUICursorRightButtonUpMessage &message);     // 0x005129A0
    bool HandleMessage_GUICursorScrollDownMessage(const ::GUICursorScrollDownMessage &message);           // 0x005126F0
    bool HandleMessage_GUICursorScrollUpMessage(const ::GUICursorScrollUpMessage &message);               // 0x005125E0
    bool HandleMessage_PlayMovieMessage(const ::PlayMovieMessage &message);                               // 0x00514C70
    bool HandleMessage_StopMovieMessage(const ::StopMovieMessage &message);                               // 0x00511A50
    static void __fastcall RegisterHandler_GUICursorLeftButtonDblClickMessage(
        ::MessageRegistry *registry);                                                                   // 0x00512EB0
    static void __fastcall RegisterHandler_GUICursorLeftButtonDownMessage(::MessageRegistry *registry); // 0x00512E20
    static void __fastcall RegisterHandler_GUICursorLeftButtonUpMessage(::MessageRegistry *registry);   // 0x00512F40
    static void __fastcall RegisterHandler_GUICursorMiddleButtonDblClickMessage(
        ::MessageRegistry *registry);                                                                     // 0x00513210
    static void __fastcall RegisterHandler_GUICursorMiddleButtonDownMessage(::MessageRegistry *registry); // 0x00513180
    static void __fastcall RegisterHandler_GUICursorMiddleButtonUpMessage(::MessageRegistry *registry);   // 0x005132A0
    static void __fastcall RegisterHandler_GUICursorRightButtonDblClickMessage(
        ::MessageRegistry *registry);                                                                    // 0x00513060
    static void __fastcall RegisterHandler_GUICursorRightButtonDownMessage(::MessageRegistry *registry); // 0x00512FD0
    static void __fastcall RegisterHandler_GUICursorRightButtonUpMessage(::MessageRegistry *registry);   // 0x005130F0
    static void __fastcall RegisterHandler_GUICursorScrollDownMessage(::MessageRegistry *registry);      // 0x005128D0
    static void __fastcall RegisterHandler_GUICursorScrollUpMessage(::MessageRegistry *registry);        // 0x00512840
    static void __fastcall RegisterHandler_PlayMovieMessage(::MessageRegistry *registry);                // 0x00515150
    static void __fastcall RegisterHandler_StopMovieMessage(::MessageRegistry *registry);                // 0x005122A0

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::GUICursorLeftButtonDblClickMessage &message);
    bool HandleMessage(const ::GUICursorLeftButtonDownMessage &message);
    bool HandleMessage(const ::GUICursorLeftButtonUpMessage &message);
    bool HandleMessage(const ::GUICursorMiddleButtonDblClickMessage &message);
    bool HandleMessage(const ::GUICursorMiddleButtonDownMessage &message);
    bool HandleMessage(const ::GUICursorMiddleButtonUpMessage &message);
    bool HandleMessage(const ::GUICursorRightButtonDblClickMessage &message);
    bool HandleMessage(const ::GUICursorRightButtonDownMessage &message);
    bool HandleMessage(const ::GUICursorRightButtonUpMessage &message);
    bool HandleMessage(const ::GUICursorScrollDownMessage &message);
    bool HandleMessage(const ::GUICursorScrollUpMessage &message);
    bool HandleMessage(const ::PlayMovieMessage &message);
    bool HandleMessage(const ::StopMovieMessage &message);
    // +0x00 vptr, +0x04 MessageReceiver::unk4 (base, 8 bytes)
    GFxLoader loader;  // +0x08 GFxLoader (0x0090C7A0 at 0x005178BC)
    bool shuttingDown; // +0x14 (the library's name: 0 in the ctor 0x00517912 and
                       // Initialize 0x0051632A, 1 in the destructor 0x00517F09)
    bool running;      // +0x15 SetRunning 0x005118C0
    bool unk16;
    unsigned char pad17;                             // +0x16 unproven
    WStringMap<GPtr<GFxMovieDef> > movieDefs;        // +0x18 GuiMovieDefCache (0x00515CE0)
    WStringMap<GPtr<GFxMovieView> > movieViews;      // +0x44 GuiMovieViewCache (0x00515E40)
    DefaultSet<GuiMovie *> movies;                   // +0x70 set of GuiMovie* (0x00515030)
    ECBase::ECDynArray<GuiMovie *> hoveredMovies;    // +0x80 vector of GuiMovie* (0x0040D610)
    ECBase::ECDynArray<GuiMovie *> draggedMovies;    // +0x90 ECDynArray of GuiMovie* (0x0040D610)
    void *pressedMovie;                              // +0xA0 DispatchMouseDown 0x00512469
    unsigned char pad_00A4[4];                       // +0xA4 unproven
    GuiCommands commands;                            // +0xA8 GuiCommands (0x00521AF0)
    ScaleformAtlas atlas;                            // +0xD0 GUI::ScaleformAtlas (0x005237A0)
    SmartData::SmartObject smartObject;              // +0x138 SmartData::SmartObject (0x005C5CA0
                                                     // at 0x005179B8)
    SmartData::Attribute<bool> enableDebugMovie;     // +0x190 SmartData::Attribute<bool> (0x00478190)
    SmartData::Attribute<ECBase::ECString> platform; // +0x1A0 SmartData::Attribute<ECString> (0x00403280)
    ECBase::ECString keyboardFilter;                 // +0x1C8 std::wstring (0x004C0D90)
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> >
        sharedAtlasTextures; // +0x1E4 ECDynArray of
                             // SynchSafePointer (0x004FC640)
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> >
        iconAtlasTextures; // +0x1F4 same (0x00517A30); ends at 0x204, the
                           // allocation GUISystem::Initialize pushes
                           // (0x00523E04)
};
} // namespace GUI
typedef char ScaleformManager_size[sizeof(GUI::ScaleformManager) == 0x204 ? 1 : -1];
