#pragma once
// GUI::ScaleformManager (allocated 0x204 bytes: GUISystem::Initialize 0x00523DD0 pushes 0x204 before the constructor
// 0x00517790): the Scaleform movie host, owned by the GUISystem. Base Messages::MessageReceiver (its StaticClassInfo links
// straight to MessageReceiver's, GetClassInfo 0x00517BF0).
// INTERFACE ONLY: the data members (loader, movie def/view caches, movie set, hovered/dragged vectors, commands, atlas, the
// SmartObject at +0x138 and attributes after it) are not declared yet: they need GFx loader and cache types, so the class
// must not be instantiated or sized from this header (the constructor, copy constructor, Clone and destructor stay in
// their private-view files until the layout is real).
#include "Messages/MessageReceiver.h"
#include "Messages/ClassInfo.h"
#include "ECBase/ECString.h"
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
template<class C> class GPtr;
namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    DAO_DECLARE_CLASS_INFO(&Messages::MessageReceiver::s_classInfo)
    virtual Messages::ClassInfo* GetClassInfo();  // slot 0, 0x00517BF0
    virtual void* Clone();  // slot 1, 0x005182D0
    virtual int RegisterClass();  // slot 2, 0x00517C20
    virtual void RegisterMessageHandlers();  // slot 3, 0x005166C0
    virtual ~ScaleformManager();  // slot 4, 0x00518340 (deleting)
    void DeliverAllTokens(bool paused);  // 0x00511CA0
    // No this: StopMovie's call at 0x00511959 sets no ecx and pops its one argument (add esp,4 at 0x0051195E).
    static int* MouseToViewport(int* pos);  // 0x00510850
    // Members called with this in ecx: MapKeyCode at 0x00514E33 (mov ecx,edi), SetKeyboardFilter at 0x0051C7B0
    // (g_scaleformManager), ResizeView at 0x00514AB1 (OpenMovie's this), OpenMovie at 0x00514C7E (ecx kept) and
    // 0x00523C3F, the movie-name ones at 0x0052402B, 0x00523CDF, 0x00523C9F, 0x005240AE (GUISystem's manager);
    // FindMovie keeps ecx (mov ebx,ecx at 0x00511738).
    int MapKeyCode(int key);  // 0x00510930
    void SetKeyboardFilter(const ECBase::ECString& filter);  // 0x005110F0
    void ResizeView(GFxMovieView* view);  // 0x005111B0
    ::GuiMovie* FindMovie(const ECBase::ECString& name);  // 0x00511730
    void StopMovie(const ECBase::ECString& name);  // 0x00511940
    void PlayOutro(const ECBase::ECString& name);  // 0x005119F0
    void OpenMovie(int sceneId, const ECBase::ECString& name, int layer, unsigned int flags);  // 0x00514B10
    void DispatchMouseDown(int button, bool doubleClick);  // 0x00512340
    void DispatchMouseUp(int button);  // 0x00512480
    // The movie definition by hidden return pointer (PreloadMovieDef passes it at 0x00514AF5 and releases it with
    // GFxResource::Release 0x0090BB60).
    GPtr<GFxMovieDef> GetMovieDef(const ECBase::ECString& name);  // 0x005146E0
    void PreloadMovieDef(const ECBase::ECString& name);  // 0x00514AF0
    bool HasMovie(const ECBase::ECString& name);  // 0x005117C0
    void HideMovie(const ECBase::ECString& name);  // 0x00511990
    void RemoveMovie(const ECBase::ECString& name, bool alsoUnload);  // 0x005151C0
    void Update(float a, float b, bool paused);  // 0x00516760
    void UpdateAllLayouts();  // 0x00511D20
    bool HandleMessage_GUICursorLeftButtonDblClickMessage(const ::GUICursorLeftButtonDblClickMessage& message);  // 0x00512980
    bool HandleMessage_GUICursorLeftButtonDownMessage(const ::GUICursorLeftButtonDownMessage& message);  // 0x00512960
    bool HandleMessage_GUICursorLeftButtonUpMessage(const ::GUICursorLeftButtonUpMessage& message);  // 0x00512970
    bool HandleMessage_GUICursorMiddleButtonDblClickMessage(const ::GUICursorMiddleButtonDblClickMessage& message);  // 0x005129E0
    bool HandleMessage_GUICursorMiddleButtonDownMessage(const ::GUICursorMiddleButtonDownMessage& message);  // 0x005129C0
    bool HandleMessage_GUICursorMiddleButtonUpMessage(const ::GUICursorMiddleButtonUpMessage& message);  // 0x005129D0
    bool HandleMessage_GUICursorRightButtonDblClickMessage(const ::GUICursorRightButtonDblClickMessage& message);  // 0x005129B0
    bool HandleMessage_GUICursorRightButtonDownMessage(const ::GUICursorRightButtonDownMessage& message);  // 0x00512990
    bool HandleMessage_GUICursorRightButtonUpMessage(const ::GUICursorRightButtonUpMessage& message);  // 0x005129A0
    bool HandleMessage_GUICursorScrollDownMessage(const ::GUICursorScrollDownMessage& message);  // 0x005126F0
    bool HandleMessage_GUICursorScrollUpMessage(const ::GUICursorScrollUpMessage& message);  // 0x005125E0
    bool HandleMessage_PlayMovieMessage(const ::PlayMovieMessage& message);  // 0x00514C70
    bool HandleMessage_StopMovieMessage(const ::StopMovieMessage& message);  // 0x00511A50
    void RegisterHandler_GUICursorLeftButtonDblClickMessage();  // 0x00512EB0
    void RegisterHandler_GUICursorLeftButtonDownMessage();  // 0x00512E20
    void RegisterHandler_GUICursorLeftButtonUpMessage();  // 0x00512F40
    void RegisterHandler_GUICursorMiddleButtonDblClickMessage();  // 0x00513210
    void RegisterHandler_GUICursorMiddleButtonDownMessage();  // 0x00513180
    void RegisterHandler_GUICursorMiddleButtonUpMessage();  // 0x005132A0
    void RegisterHandler_GUICursorRightButtonDblClickMessage();  // 0x00513060
    void RegisterHandler_GUICursorRightButtonDownMessage();  // 0x00512FD0
    void RegisterHandler_GUICursorRightButtonUpMessage();  // 0x005130F0
    void RegisterHandler_GUICursorScrollDownMessage();  // 0x005128D0
    void RegisterHandler_GUICursorScrollUpMessage();  // 0x00512840
    void RegisterHandler_PlayMovieMessage();  // 0x00515150
    void RegisterHandler_StopMovieMessage();  // 0x005122A0

    // Overloads the handler templates are named by (Messages/Private/MemberFunctionMessageHandler.h); the
    // registrations in the sources use the library-named HandleMessage_<Message> members.
public:
    bool HandleMessage(const ::GUICursorLeftButtonDblClickMessage& message);
    bool HandleMessage(const ::GUICursorLeftButtonDownMessage& message);
    bool HandleMessage(const ::GUICursorLeftButtonUpMessage& message);
    bool HandleMessage(const ::GUICursorMiddleButtonDblClickMessage& message);
    bool HandleMessage(const ::GUICursorMiddleButtonDownMessage& message);
    bool HandleMessage(const ::GUICursorMiddleButtonUpMessage& message);
    bool HandleMessage(const ::GUICursorRightButtonDblClickMessage& message);
    bool HandleMessage(const ::GUICursorRightButtonDownMessage& message);
    bool HandleMessage(const ::GUICursorRightButtonUpMessage& message);
    bool HandleMessage(const ::GUICursorScrollDownMessage& message);
    bool HandleMessage(const ::GUICursorScrollUpMessage& message);
    bool HandleMessage(const ::PlayMovieMessage& message);
    bool HandleMessage(const ::StopMovieMessage& message);
};
}
