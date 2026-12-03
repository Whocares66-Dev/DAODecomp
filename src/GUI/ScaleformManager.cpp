namespace GUI
{
class __single_inheritance ScaleformManager;
}
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "GuiMovieSet.h"
#include "GuiCommands.h"
#include "GUI/ScaleformAtlas.h"
#include "TexManager/TextureManager.h"
#include "TexManager/TexturePool.h"
#include "EclipseGFxImageInitializationVisitor.h"
#include <limits.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "gfx/GFxImageResource.h"
#include "DefaultSet.h"
#include "WStringMap.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/NameList.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/ScaleformRenderer.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "Graphics.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Texture.h"
#include "TexManager/TextureManager.h"
#include "Multithreading/SynchSafePointer.h"
#include "GUI/GUIManager.h"
#include "Input.h"
#include "InputModes.h"
#include "gfx/GFxPlayer.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxEvent.h"
#include "gfx/GRenderer.h"
#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PlayMovieMessage.h"
#include "StopMovieMessage.h"
#include "GUICursorScrollUpMessage.h"
#include "GUICursorScrollDownMessage.h"
#include "GUICursorLeftButtonDownMessage.h"
#include "GUICursorLeftButtonDblClickMessage.h"
#include "GUICursorLeftButtonUpMessage.h"
#include "GUICursorRightButtonDblClickMessage.h"
#include "GUICursorRightButtonUpMessage.h"
#include "GUICursorRightButtonDownMessage.h"
#include "GUICursorMiddleButtonDownMessage.h"
#include "GUICursorMiddleButtonDblClickMessage.h"
#include "GUICursorMiddleButtonUpMessage.h"
#include "GFxLoader.h"
#include "EclipseGFxLog.h"
#include "EclipseGFxFileOpener.h"
#include "EclipseGFxFSCommandHandler.h"
#include "EclipseGFxExternalInterface.h"
#include "EclipseGFxUserEventHandler.h"
#include "EclipseGFxImageCreator.h"
#include "EclipseGFxImageLoader.h"
#include "GFxRenderConfig.h"
#include "GFxFontMap.h"
#include "gfx/GFxFontLib.h"
#include "NoWinClassMacros.h"

extern Eclipse::IGraphicsInternal *g_graphics;
extern CClientExoApp *g_clientExoApp;
extern ECBase::ECString g_emptyString;

using Messages::ClassInfo;

ClassInfo StopMovieMessage::s_classInfo = {-1, 0};
unsigned int StopMovieMessage::GetType::s_guard;
Messages::ClassInfo PlayMovieMessage::s_classInfo = {-1, 0};
unsigned int PlayMovieMessage::GetType::s_guard;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

template __declspec(noinline) bool std::vector<GuiMovie *>::empty() const;
// FUNCTION: 0x004F7F00 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> >::Clear
template void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> >::Clear(bool release);

template <>
inline __declspec(noinline) std::pair<std::set<GuiMovie *>::const_iterator, bool>::pair() : first(), second()
{
}
template <> __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair() : first(), second()
{
}

template <class T> T *ECBase::ECList<T>::GetFirst(Cursor *cursor)
{
    if (!this->empty())
    {
        cursor->first = this->begin();
        cursor->second = true;
        return &*cursor->first;
    }
    cursor->second = false;
    return &defaultValue;
}

template <class T> T *ECBase::ECList<T>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == this->end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

__forceinline void ListXmlNames(ECResMan::NameList &names, const ECBase::ECString &ext)
{
    ECResMan::Manager()->ListNames(&names, &g_emptyString, const_cast<ECBase::ECString *>(&ext), 0, &g_emptyString);
}

static __forceinline bool IsKeyDown(int key)
{
    return Input::Get()->IsDown(&key);
}

static __forceinline void InsertMovie(GuiMovieSet &movies, GuiMovie *movie)
{
    reinterpret_cast<DefaultSet<GuiMovie *> &>(movies).Insert(&movie);
}

static __forceinline GuiMovie *const &CurrentMovie(const DefaultSet<GuiMovie *> &s,
                                                   const DefaultSet<GuiMovie *>::Iterator &it)
{
    if (it.second)
    {
        return *it.first;
    }
    return *s.defaultValue;
}

__forceinline void PushInputMode(const ECBase::ECString &name)
{
    static_cast<InputModes *>(InputModes::Get())->Push(&name);
}

__forceinline void PopInputMode(const ECBase::ECString &name)
{
    static_cast<InputModes *>(InputModes::Get())->Pop(name);
}

// This entry point supplements the minimal receiver declaration in the shared
// header.
typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonUpMessage,
                                                        &GUI::ScaleformManager::HandleMessage>
    LeftButtonUpHandler;

template <> inline LeftButtonUpHandler::MemberFunctionMessageHandler()
{
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorLeftButtonUpMessage &);
        bool(__thiscall *address)(void *, void *);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage;
    scaleformHandlerFn = fn.address;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonUpMessage,
                                                        &GUI::ScaleformManager::HandleMessage>
    RightButtonUpHandler;

template <> inline RightButtonUpHandler::MemberFunctionMessageHandler()
{
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorRightButtonUpMessage &);
        bool(__thiscall *address)(void *, void *);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage;
    scaleformHandlerFn = fn.address;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonDblClickMessage,
                                                        &GUI::ScaleformManager::HandleMessage>
    MiddleButtonDblClickHandler;

template <> inline MiddleButtonDblClickHandler::MemberFunctionMessageHandler()
{
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorMiddleButtonDblClickMessage &);
        bool(__thiscall *address)(void *, void *);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage;
    scaleformHandlerFn = fn.address;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonDownMessage,
                                                        &GUI::ScaleformManager::HandleMessage>
    RightButtonDownHandler;

template <> inline RightButtonDownHandler::MemberFunctionMessageHandler()
{
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorRightButtonDownMessage &);
        bool(__thiscall *address)(void *, void *);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage;
    scaleformHandlerFn = fn.address;
}

// From src/GUI/0x00510850_GUI_ScaleformManager_MouseToViewport.cpp
// FUNCTION: 0x00510850
int *GUI::ScaleformManager::MouseToViewport(int *p)
{
    int local = 0x2b;
    Input::Get()->AxisPair(p, &local);
    Renderer::ScaleformRenderer *r = g_graphics->GetScaleformRenderer();
    if (r == 0 || !r->useFixedViewport)
    {
        return p;
    }
    if (p[0] >= r->fixedViewportLeft && p[1] <= r->width + r->fixedViewportLeft && p[1] >= r->fixedViewportTop &&
        p[1] <= r->height + r->fixedViewportTop)
    {
        p[0] = p[0] - r->fixedViewportLeft;
        p[1] = p[1] - r->fixedViewportTop;
        return p;
    }
    p[1] = -1;
    p[0] = -1;
    return p;
}

// From src/GUI/0x00510930_GUI_ScaleformManager_MapKeyCode.cpp
// FUNCTION: 0x00510930
int GUI::ScaleformManager::MapKeyCode(int key)
{
    static int s_keyMap[30] = {13, 13, 27, 27, 37, 37, 38, 38, 39, 39, 40, 40, 9,  9, 8,
                               8,  34, 33, 33, 34, 35, 35, 36, 36, 45, 45, 46, 46, 0, 0};
    if (key - 0x41U > 0x19U && key - 0x70U > 0xeU && key - 0x60U > 9U)
    {
        int i = 0;
        int k = s_keyMap[0];
        while (k != 0)
        {
            if (key == k)
            {
                return s_keyMap[2 * i + 1];
            }
            i++;
            k = s_keyMap[2 * i];
        }
    }
    return key;
}

// From src/GUI/0x00510980_GUI_ScaleformManager_DispatchFSCommand.cpp
// FUNCTION: 0x00510980
void GUI::ScaleformManager::DispatchFSCommand(void *source, char *name, int arg)
{
    void *id = static_cast<GFxMovieView *>(source)->GetUserData();
    commands.DispatchFSCommand(id, name, arg);
}

// From src/GUI/0x005109B0_GUI_ScaleformManager_DispatchExternalInterface.cpp
// FUNCTION: 0x005109B0
void GUI::ScaleformManager::DispatchExternalInterface(void *obj, char *name, int a3, int a4)
{
    int v = reinterpret_cast<int>(static_cast<GFxMovieView *>(obj)->GetUserData());
    commands.DispatchExternalInterface(v, name, a3, a4);
}

// From src/GUI/0x005110F0_GUI_ScaleformManager_SetKeyboardFilter.cpp
// FUNCTION: 0x005110F0
void GUI::ScaleformManager::SetKeyboardFilter(const ECBase::ECString &filter)
{
    if (filter.empty())
    {
        PopInputMode(L"GUITextInput");
    }
    else
    {
        PushInputMode(L"GUITextInput");
    }
    keyboardFilter = filter;
}

// From src/GUI/0x005111B0_GUI_ScaleformManager_ResizeView.cpp
// FUNCTION: 0x005111B0
void GUI::ScaleformManager::ResizeView(GFxMovieView *view)
{
    static float s_aspect4x3 = 4.0f / 3.0f;
    static const double s_stageHeight = 768.0;
    if (view == 0)
    {
        return;
    }
    Renderer::ScaleformRenderer *vp = g_graphics->GetScaleformRenderer();
    GUI::ScreenRect rect = GUI::GUIManager::Get()->GetScreenRect();
    if (vp->useFixedViewport)
    {
        rect.left = vp->fixedViewportLeft;
        rect.top = vp->fixedViewportTop;
        rect.right = vp->width;
        rect.bottom = vp->height;
    }
    int w = rect.right;
    int h = rect.bottom;
    float drv;
    float s = 1.0f;
    if (EclipseGame::Get() == 0 || EclipseGame::Get()->f259)
    {
        drv = 1.0f;
    }
    else
    {
        Graphics::GraphicsDriver *d = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv = d->GetAspectCorrection();
    }
    if (w < 0x400 || h < 0x300)
    {
        float fw = (float)w;
        float fh = (float)h;
        float r = fw / fh;
        if (r > s_aspect4x3)
        {
            s = (float)(s_stageHeight / fh);
        }
        else
        {
            s = (float)(1024.0 / fw);
        }
    }
    GViewport p;
    p.AspectRatio = 1.0f;
    p.Scale = 1.0f;
    p.BufferWidth = w;
    p.BufferHeight = h;
    p.Left = 0;
    p.Top = 0;
    p.Width = w;
    p.Height = h;
    p.Flags = 0;
    p.ScissorHeight = 0;
    p.ScissorWidth = 0;
    p.ScissorTop = 0;
    p.ScissorLeft = 0;
    if (vp->useFixedViewport)
    {
        p.BufferWidth = vp->width;
        p.BufferHeight = vp->height;
        p.Width = vp->width;
        p.Height = vp->height;
        p.Top = vp->fixedViewportTop;
        p.Left = vp->fixedViewportLeft;
    }
    p.Scale = s;
    p.AspectRatio = drv;
    view->SetViewScaleMode(GFxMovieView::SM_NoScale);
    view->SetViewport(p);
}

// From src/GUI/0x00511420_GUI_ScaleformManager_MouseOverInterface.cpp
// FUNCTION: 0x00511420
bool GUI::ScaleformManager::MouseOverInterface()
{
    if (running)
    {
        return !hoveredMovies.empty() || pressedMovie != 0;
    }
    return false;
}

// From src/GUI/0x00511730_GUI_ScaleformManager_FindMovie.cpp
// FUNCTION: 0x00511730
GuiMovie *GUI::ScaleformManager::FindMovie(const ECBase::ECString &name)
{
    std::pair<GuiMovieSet::Set::const_iterator, bool> it;
    DefaultSet<GuiMovie *>::Iterator &dit = *reinterpret_cast<DefaultSet<GuiMovie *>::Iterator *>(&it);
    movies.Begin(dit);
    while (it.second)
    {
        GuiMovie *movie = CurrentMovie(movies, dit);
        if (movie->name == name)
        {
            return movie;
        }
        movies.Next(dit);
    }
    return 0;
}

// From src/GUI/0x005117C0_GUI_ScaleformManager_HasMovie.cpp
// FUNCTION: 0x005117C0
bool GUI::ScaleformManager::HasMovie(const ECBase::ECString &name)
{
    return FindMovie(name) != 0;
}

// From src/GUI/0x005118C0_GUI_ScaleformManager_SetRunning.cpp
// FUNCTION: 0x005118C0
void GUI::ScaleformManager::SetRunning(bool on)
{
    running = on;
    DefaultSet<GuiMovie *>::Iterator it;
    DefaultSet<GuiMovie *> *set = &movies;
    set->Begin(it);
    if (it.second)
    {
        do
        {
            GuiMovie *movie = CurrentMovie(movies, it);
            movie->SetActive(on);
            set->Next(it);
        } while (it.second);
    }
}

// From src/GUI/0x00511940_GUI_ScaleformManager_StopMovie.cpp
// FUNCTION: 0x00511940
void GUI::ScaleformManager::StopMovie(const ECBase::ECString &name)
{
    GuiMovie *movie = FindMovie(name);
    if (movie != 0)
    {
        int pos[2];
        MouseToViewport(pos);
        movie->SyncButtons(false, false, false, pos);
        movie->FinishSceneFromGame();
    }
}

// From src/GUI/0x00511990_GUI_ScaleformManager_HideMovie.cpp
// FUNCTION: 0x00511990
void GUI::ScaleformManager::HideMovie(const ECBase::ECString &name)
{
    GuiMovie *movie = FindMovie(name);
    if (movie != 0)
    {
        int pos[2];
        pos[0] = 0;
        pos[1] = 0;
        movie->SendMouseMove(pos, 0);
        movie->Step(0.0f, 0.0f, false);
        movie->SetActive(false);
    }
}

// From src/GUI/0x005119F0_GUI_ScaleformManager_PlayOutro.cpp
// FUNCTION: 0x005119F0
void GUI::ScaleformManager::PlayOutro(const ECBase::ECString &name)
{
    GuiMovie *movie = FindMovie(name);
    if (movie != 0)
    {
        GFxValue result;
        GFxValue arg(L"Outro");
        movie->Invoke("_root.PlayScene", &result, &arg, 1);
        movie->outroStarted = true;
    }
}

// From
// src/GUI/0x00511A50_GUI_ScaleformManager_HandleMessage_StopMovieMessage.cpp
// FUNCTION: 0x00511A50
bool GUI::ScaleformManager::HandleMessage_StopMovieMessage(const ::StopMovieMessage &message)
{
    StopMovie(message.text);
    return true;
}

// FUNCTION: 0x00511A70
void *GUI::ScaleformManager::CreateAtlasImage(ImageCreateInfo &info)
{
    ECBase::ECString name(reinterpret_cast<GFxImageFileInfo *>(info.data)->FileName);
    AtlasInfo found = atlas.Find(name);
    if (!found.texture.empty())
    {
        unsigned int width = info.data->width;
        unsigned int height = info.data->height;
        GPtr<GTexture> texture = *info.render->renderer->CreateTexture();
        texture->SetUserData(&found);
        if (!(texture && texture->InitTextureFromFile(found.texture.ToNarrow().c_str(), width, height)))
        {
            return 0;
        }
        return new GImageInfo(texture, width, height);
    }
    return 0;
}

// From src/GUI/0x00511CA0_GUI_ScaleformManager_DeliverAllTokens.cpp
// FUNCTION: 0x00511CA0
void GUI::ScaleformManager::DeliverAllTokens(bool paused)
{
    DefaultSet<GuiMovie *>::Iterator it;
    DefaultSet<GuiMovie *> *set = &movies;
    set->Begin(it);
    if (it.second)
    {
        do
        {
            GuiMovie *movie = CurrentMovie(movies, it);
            movie->DeliverTokens(paused);
            set->Next(it);
        } while (it.second);
    }
}

// From src/GUI/0x00511D20_GUI_ScaleformManager_UpdateAllLayouts.cpp
// FUNCTION: 0x00511D20
void GUI::ScaleformManager::UpdateAllLayouts()
{
    DefaultSet<GuiMovie *>::Iterator r;
    movies.Begin(r);
    if (r.second)
    {
        do
        {
            GuiMovie *m = CurrentMovie(movies, r);
            ResizeView(m->GetMovieView().GetPtr());
            m->Invoke("MovieUtils.UpdateAllLayouts", 0, 0, 0);
            movies.Next(r);
        } while (r.second);
    }
}

// From
// src/GUI/0x005122A0_GUI_ScaleformManager_RegisterHandler_StopMovieMessage.cpp
// FUNCTION: 0x005122A0
void __fastcall GUI::ScaleformManager::RegisterHandler_StopMovieMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<ScaleformManager, StopMovieMessage,
                                                            &ScaleformManager::HandleMessage>
        Handler;
    Handler *h = static_cast<Handler *>(::operator new(8));
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        bool (ScaleformManager::*callback)(const StopMovieMessage &) =
            &ScaleformManager::HandleMessage_StopMovieMessage;
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall **)(void *, void *)>(&callback);
    }
    else
    {
        h = 0;
    }
    if ((StopMovieMessage::GetType::s_guard & 1) == 0)
    {
        StopMovieMessage::GetType::s_guard |= 1;
        StopMovieMessage::s_classInfo.parent = reinterpret_cast< ::ClassInfo *>(&Messages::Message::s_classInfo);
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       reinterpret_cast<unsigned int *>(&StopMovieMessage::s_classInfo),
                       reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00512340_GUI_ScaleformManager_DispatchMouseDown.cpp
// FUNCTION: 0x00512340
void GUI::ScaleformManager::DispatchMouseDown(int button, bool dblclick)
{
    if (!running)
    {
        return;
    }
    GuiMovie *hovered;
    if (hoveredMovies.empty())
    {
        hovered = 0;
    }
    else
    {
        hovered = hoveredMovies.Back();
    }
    if (hovered == 0)
    {
        if (draggedMovies.empty() && pressedMovie == 0)
        {
            return;
        }
    }
    int pos[2];
    MouseToViewport(pos);
    if (pos[0] != -1 || pos[1] != -1)
    {
        if (hovered != 0)
        {
            hovered->MouseDown(button, pos, dblclick);
        }
        for (unsigned i = 0; i < draggedMovies.InlineSize(); ++i)
        {
            if ((*draggedMovies.GetOrDefault(i)) != hovered)
            {
                (*draggedMovies.GetOrDefault(i))->MouseDown(button, pos, dblclick);
            }
        }
        GuiMovie *pm = static_cast<GuiMovie *>(pressedMovie);
        if (pm != 0 && pm != hovered)
        {
            pm->MouseDown(button, pos, dblclick);
        }
        if (hovered != 0)
        {
            pressedMovie = hovered;
        }
    }
}

// From src/GUI/0x00512480_GUI_ScaleformManager_DispatchMouseUp.cpp
// FUNCTION: 0x00512480
void GUI::ScaleformManager::DispatchMouseUp(int button)
{
    if (!running)
    {
        return;
    }
    GuiMovie *hovered;
    if (hoveredMovies.empty())
    {
        hovered = 0;
    }
    else
    {
        hovered = hoveredMovies.Back();
    }
    if (hovered == 0)
    {
        if (draggedMovies.empty() && pressedMovie == 0)
        {
            return;
        }
    }
    int pos[2];
    MouseToViewport(pos);
    if (pos[0] == -1 && pos[1] == -1)
    {
        return;
    }
    if (hovered != 0)
    {
        hovered->MouseUp(button, pos);
    }
    unsigned i = 0;
    while (i < draggedMovies.InlineSize())
    {
        GuiMovie *m = (*draggedMovies.GetOrDefault(i));
        if (m != hovered)
        {
            (*draggedMovies.GetOrDefault(i))->MouseUp(button, pos);
        }
        i++;
    }
    GuiMovie *p = static_cast<GuiMovie *>(pressedMovie);
    if (p != 0)
    {
        if (p != hovered)
        {
            p->MouseUp(button, pos);
        }
        if (static_cast<GuiMovie *>(pressedMovie)->IsHoldingButton())
        {
            pressedMovie = 0;
        }
    }
}

// From
// src/GUI/0x005125E0_GUI_ScaleformManager_HandleMessage_GUICursorScrollUpMessage.cpp
// FUNCTION: 0x005125E0
bool GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage(const ::GUICursorScrollUpMessage &message)
{
    if (running)
    {
        ECBase::ECDynArray<GuiMovie *> &hoveredArr = hoveredMovies;
        if (!hoveredArr.empty())
        {
            GuiMovie *movie = hoveredArr.Back();
            if (movie != 0)
            {
                int p[2];
                MouseToViewport(p);
                if (p[0] != -1 || p[1] != -1)
                {
                    float fx = (float)p[0];
                    GFxMouseEvent ev;
                    ev.Type = GFxEvent::MouseWheel;
                    ev.x = fx;
                    ev.Button = 0;
                    ev.y = (float)p[1];
                    ev.MouseIndex = 0;
                    ev.ScrollDelta = 3.0f;
                    movie->GetMovieView()->HandleEvent(ev);
                }
                return true;
            }
        }
    }
    return false;
}

// From
// src/GUI/0x005126F0_GUI_ScaleformManager_HandleMessage_GUICursorScrollDownMessage.cpp
// FUNCTION: 0x005126F0
bool GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage(const ::GUICursorScrollDownMessage &message)
{
    if (running)
    {
        ECBase::ECDynArray<GuiMovie *> &hoveredArr = hoveredMovies;
        if (!hoveredArr.empty())
        {
            GuiMovie *movie = hoveredArr.Back();
            if (movie != 0)
            {
                int pt[2];
                MouseToViewport(pt);
                if (pt[0] != -1 || pt[1] != -1)
                {
                    float fx = (float)pt[0];
                    GFxMouseEvent ev;
                    ev.Type = GFxEvent::MouseWheel;
                    ev.x = fx;
                    ev.Button = 0;
                    ev.y = (float)pt[1];
                    ev.MouseIndex = 0;
                    ev.ScrollDelta = -3.0f;
                    movie->GetMovieView()->HandleEvent(ev);
                }
                return true;
            }
        }
    }
    return false;
}

// From
// src/GUI/0x00512840_GUI_ScaleformManager_RegisterHandler_GUICursorScrollUpMessage.cpp
// FUNCTION: 0x00512840
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorScrollUpMessage(MessageRegistry *registry)
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorScrollUpMessage &);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorScrollUpMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall **)(void *, void *)>(&fp);
    }
    else
    {
        h = 0;
    }
    if ((GUICursorScrollUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorScrollUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorScrollUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       reinterpret_cast<unsigned int *>(&GUICursorScrollUpMessage::s_classInfo),
                       reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x005128D0_GUI_ScaleformManager_RegisterHandler_GUICursorScrollDownMessage.cpp
// FUNCTION: 0x005128D0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorScrollDownMessage(MessageRegistry *registry)
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorScrollDownMessage &);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorScrollDownMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall **)(void *, void *)>(&fp);
    }
    else
    {
        h = 0;
    }
    if ((GUICursorScrollDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorScrollDownMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorScrollDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       reinterpret_cast<unsigned int *>(&GUICursorScrollDownMessage::s_classInfo),
                       reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00512960_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonDownMessage.cpp
// FUNCTION: 0x00512960
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage(
    const ::GUICursorLeftButtonDownMessage &message)
{
    DispatchMouseDown(0, false);
    return true;
}

// From
// src/GUI/0x00512970_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonUpMessage.cpp
// FUNCTION: 0x00512970
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage(const ::GUICursorLeftButtonUpMessage &message)
{
    DispatchMouseUp(0);
    return true;
}

// From
// src/GUI/0x00512980_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonDblClickMessage.cpp
// FUNCTION: 0x00512980
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage(
    const ::GUICursorLeftButtonDblClickMessage &message)
{
    DispatchMouseDown(0, true);
    return true;
}

// From
// src/GUI/0x00512990_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonDownMessage.cpp
// FUNCTION: 0x00512990
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage(
    const ::GUICursorRightButtonDownMessage &message)
{
    DispatchMouseDown(1, false);
    return true;
}

// From
// src/GUI/0x005129A0_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonUpMessage.cpp
// FUNCTION: 0x005129A0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage(const ::GUICursorRightButtonUpMessage &message)
{
    DispatchMouseUp(1);
    return true;
}

// From
// src/GUI/0x005129B0_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonDblClickMessage.cpp
// FUNCTION: 0x005129B0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage(
    const ::GUICursorRightButtonDblClickMessage &message)
{
    DispatchMouseDown(1, true);
    return true;
}

// From
// src/GUI/0x005129C0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonDownMessage.cpp
// FUNCTION: 0x005129C0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage(
    const ::GUICursorMiddleButtonDownMessage &message)
{
    DispatchMouseDown(2, false);
    return true;
}

// From
// src/GUI/0x005129D0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonUpMessage.cpp
// FUNCTION: 0x005129D0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage(
    const ::GUICursorMiddleButtonUpMessage &message)
{
    DispatchMouseUp(2);
    return true;
}

// From
// src/GUI/0x005129E0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonDblClickMessage.cpp
// FUNCTION: 0x005129E0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage(
    const ::GUICursorMiddleButtonDblClickMessage &message)
{
    DispatchMouseDown(2, true);
    return true;
}

// From src/GUI/0x005129F0_GUI_ScaleformManager_StopDragging.cpp
// FUNCTION: 0x005129F0
void GUI::ScaleformManager::StopDragging(void *movie)
{
    if (movie != 0)
    {
        draggedMovies.RemoveValue(reinterpret_cast<GuiMovie *const &>(movie));
    }
}

// From
// src/GUI/0x00512E20_GUI_ScaleformManager_RegisterHandler_GUICursorLeftButtonDownMessage.cpp
// FUNCTION: 0x00512E20
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDownMessage(MessageRegistry *registry)
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorLeftButtonDownMessage &);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonDownMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall **)(void *, void *)>(&fp);
    }
    else
    {
        h = 0;
    }
    if ((GUICursorLeftButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonDownMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       reinterpret_cast<unsigned int *>(&GUICursorLeftButtonDownMessage::s_classInfo),
                       reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00512EB0_GUI_ScaleformManager_RegisterHandler_GUICursorLeftButtonDblClickMessage.cpp
// FUNCTION: 0x00512EB0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDblClickMessage(MessageRegistry *registry)
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorLeftButtonDblClickMessage &);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonDblClickMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall **)(void *, void *)>(&fp);
    }
    else
    {
        h = 0;
    }
    if ((GUICursorLeftButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonDblClickMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       reinterpret_cast<unsigned int *>(&GUICursorLeftButtonDblClickMessage::s_classInfo),
                       reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00512F40_GUI_ScaleformManager_RegisterHandler_GUICursorLeftButtonUpMessage.cpp
// FUNCTION: 0x00512F40
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonUpMessage(MessageRegistry *registry)
{
    LeftButtonUpHandler *h = (LeftButtonUpHandler *)::operator new(8);
    if (h)
    {
        h = new (h) LeftButtonUpHandler();
    }
    else
    {
        h = 0;
    }
    if ((GUICursorLeftButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry *reg = registry;
    reg->Register((unsigned int *)StaticClassInfo(),
                  reinterpret_cast<unsigned int *>(&GUICursorLeftButtonUpMessage::s_classInfo),
                  reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00512FD0_GUI_ScaleformManager_RegisterHandler_GUICursorRightButtonDownMessage.cpp
// FUNCTION: 0x00512FD0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage(MessageRegistry *registry)
{
    RightButtonDownHandler *h = (RightButtonDownHandler *)::operator new(8);
    if (h)
    {
        h = new (h) RightButtonDownHandler();
    }
    else
    {
        h = 0;
    }
    if ((GUICursorRightButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonDownMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUICursorRightButtonDownMessage::s_classInfo,
                       (unsigned int)h);
}

// From
// src/GUI/0x00513060_GUI_ScaleformManager_RegisterHandler_GUICursorRightButtonDblClickMessage.cpp
// FUNCTION: 0x00513060
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDblClickMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonDblClickMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorRightButtonDblClickMessage &);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *(bool(__thiscall **)(void *, void *)) & fp;
    }
    else
    {
        h = 0;
    }
    if ((GUICursorRightButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonDblClickMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       (unsigned int *)&GUICursorRightButtonDblClickMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GUI/0x005130F0_GUI_ScaleformManager_RegisterHandler_GUICursorRightButtonUpMessage.cpp
// FUNCTION: 0x005130F0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonUpMessage(MessageRegistry *registry)
{
    RightButtonUpHandler *h = (RightButtonUpHandler *)::operator new(8);
    if (h)
    {
        h = new (h) RightButtonUpHandler();
    }
    else
    {
        h = 0;
    }
    if ((GUICursorRightButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry *reg = registry;
    reg->Register((unsigned int *)StaticClassInfo(),
                  reinterpret_cast<unsigned int *>(&GUICursorRightButtonUpMessage::s_classInfo),
                  reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00513180_GUI_ScaleformManager_RegisterHandler_GUICursorMiddleButtonDownMessage.cpp
// FUNCTION: 0x00513180
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDownMessage(MessageRegistry *registry)
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorMiddleButtonDownMessage &);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonDownMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall **)(void *, void *)>(&fp);
    }
    else
    {
        h = 0;
    }
    if ((GUICursorMiddleButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonDownMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       reinterpret_cast<unsigned int *>(&GUICursorMiddleButtonDownMessage::s_classInfo),
                       reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00513210_GUI_ScaleformManager_RegisterHandler_GUICursorMiddleButtonDblClickMessage.cpp
// FUNCTION: 0x00513210
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDblClickMessage(MessageRegistry *registry)
{
    MiddleButtonDblClickHandler *h = (MiddleButtonDblClickHandler *)::operator new(8);
    if (h)
    {
        h = new (h) MiddleButtonDblClickHandler();
    }
    else
    {
        h = 0;
    }
    if ((GUICursorMiddleButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonDblClickMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       (unsigned int *)&GUICursorMiddleButtonDblClickMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GUI/0x005132A0_GUI_ScaleformManager_RegisterHandler_GUICursorMiddleButtonUpMessage.cpp
// FUNCTION: 0x005132A0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonUpMessage(MessageRegistry *registry)
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorMiddleButtonUpMessage &);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonUpMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall **)(void *, void *)>(&fp);
    }
    else
    {
        h = 0;
    }
    if ((GUICursorMiddleButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       reinterpret_cast<unsigned int *>(&GUICursorMiddleButtonUpMessage::s_classInfo),
                       reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00514AF0_GUI_ScaleformManager_PreloadMovieDef.cpp
// FUNCTION: 0x00514AF0
void GUI::ScaleformManager::PreloadMovieDef(const ECBase::ECString &name)
{
    GetMovieDef(name);
}

// From src/GUI/0x00514B10_GUI_ScaleformManager_OpenMovie.cpp
// FUNCTION: 0x00514B10
void GUI::ScaleformManager::OpenMovie(int sceneId, const ECBase::ECString &name, int layer, unsigned int flags)
{
    GuiMovie *movie = FindMovie(name);
    if (!movie)
    {
        GPtr<GFxMovieView> view = CreateMovieView(name);
        if (view.GetPtr())
        {
            GuiMovie *created = new GuiMovie(name, view, sceneId, static_cast<int>(view->GetMovieDef()->GetWidth()),
                                             static_cast<int>(view->GetMovieDef()->GetHeight()), flags);
            if (created)
                movie = created;
            else
                movie = 0;
            created->layer = layer;
            InsertMovie(*reinterpret_cast<GuiMovieSet *>(&movies), movie);
        }
    }
    if (movie)
    {
        movie->SetActive(true);
        movie->Rewind();
        int point[2];
        MouseToViewport(point);
        movie->SendMouseMove(point, true);
    }
}

// From
// src/GUI/0x00514C70_GUI_ScaleformManager_HandleMessage_PlayMovieMessage.cpp
// FUNCTION: 0x00514C70
bool GUI::ScaleformManager::HandleMessage_PlayMovieMessage(const ::PlayMovieMessage &message)
{
    OpenMovie(-1, message.movieName, -1, 0);
    return true;
}

// From
// src/GUI/0x00515150_GUI_ScaleformManager_RegisterHandler_PlayMovieMessage.cpp
// FUNCTION: 0x00515150
void __fastcall GUI::ScaleformManager::RegisterHandler_PlayMovieMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<ScaleformManager, PlayMovieMessage,
                                                            &ScaleformManager::HandleMessage>
        Handler;
    Handler *h = static_cast<Handler *>(::operator new(8));
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        bool (ScaleformManager::*callback)(const PlayMovieMessage &) =
            &ScaleformManager::HandleMessage_PlayMovieMessage;
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall **)(void *, void *)>(&callback);
    }
    else
    {
        h = 0;
    }
    if ((PlayMovieMessage::GetType::s_guard & 1) == 0)
    {
        PlayMovieMessage::GetType::s_guard |= 1;
        PlayMovieMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    registry->Register((unsigned int *)StaticClassInfo(),
                       reinterpret_cast<unsigned int *>(&PlayMovieMessage::s_classInfo),
                       reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x005151C0_GUI_ScaleformManager_RemoveMovie.cpp
// FUNCTION: 0x005151C0
void GUI::ScaleformManager::RemoveMovie(const ECBase::ECString &name, bool alsoUnload)
{
    movieViews.map.erase(name);
    if (alsoUnload)
    {
        movieDefs.map.erase(name);
    }
}

// From src/GUI/0x005151F0_GUI_ScaleformManager_StopAllMovies.cpp
// FUNCTION: 0x005151F0
void GUI::ScaleformManager::StopAllMovies()
{
    DefaultSet<GuiMovie *>::Iterator it;
    DefaultSet<GuiMovie *> &movieSet = movies;
    movieSet.Begin(it);
    while (it.second)
    {
        GuiMovie *movie = CurrentMovie(movieSet, it);
        movie->FinishSceneFromGame();
        movie->Reset();
        movieSet.Next(it);
    }
    reinterpret_cast<GuiMovieSet *>(&movies)->DeleteAll();
    hoveredMovies.Clear(false);
    draggedMovies.Clear(false);
    pressedMovie = 0;
}

// From src/GUI/0x00515290_GUI_ScaleformManager_CollectUnshownMovies.cpp
// FUNCTION: 0x00515290
void GUI::ScaleformManager::CollectUnshownMovies(void *outVector)
{
    GuiMovie *movie;
    DefaultSet<GuiMovie *>::Iterator it;
    DefaultSet<GuiMovie *> *set = &movies;
    set->Begin(it);
    if (it.second)
    {
        do
        {
            movie = CurrentMovie(movies, it);
            if (!movie->IsShown())
            {
                static_cast<std::vector<unsigned int> *>(outVector)->push_back((const unsigned int &)movie);
            }
            set->Next(it);
        } while (it.second);
    }
}

// From src/GUI/0x00515320_GUI_ScaleformManager_RemoveUnshownMovies.cpp
// FUNCTION: 0x00515320
void GUI::ScaleformManager::RemoveUnshownMovies()
{
    struct ViewGuard
    {
        GFxMovieView *p;
        __forceinline explicit ViewGuard(GuiMovie *const &movie)
        {
            GPtr<GFxMovieView> temp = movie->GetMovieView();
            if (temp.GetPtr())
            {
                temp->AddRef();
            }
            p = temp.GetPtr();
        }
        __forceinline ~ViewGuard()
        {
            if (p)
            {
                p->Release();
            }
        }
    };
    ECBase::ECDynArray<GuiMovie *> unshown(0);
    CollectUnshownMovies(&unshown);
    unsigned i = 0;
    while (i < unshown.InlineSize())
    {
        (*unshown.GetOrDefault(i))->Step(0.0f, 0.0f, false);
        ++i;
    }
    for (i = 0; i < unshown.InlineSize(); ++i)
    {
        (*unshown.GetOrDefault(i))->Reset();
        std::pair<GuiMovieSet::iterator, bool> found = reinterpret_cast<GuiMovieSet *>(&movies)->Find(
            reinterpret_cast<const GPtr<GFxMovieView> &>(ViewGuard(*unshown.GetOrDefault(i))));
        movies.Erase(*reinterpret_cast<DefaultSet<GuiMovie *>::Iterator *>(&found));
        hoveredMovies.RemoveValue(*unshown.GetOrDefault(i));
        draggedMovies.RemoveValue(*unshown.GetOrDefault(i));
        if (pressedMovie == *unshown.GetOrDefault(i))
        {
            pressedMovie = 0;
        }
        delete *unshown.GetOrDefault(i);
    }
}

// From src/GUI/0x00515560_GUI_ScaleformManager_MoviesUnderPoint.cpp
static __forceinline int ReadPointX(const int *p)
{
    return p[0];
}
static __forceinline int ReadPointY(const int *p)
{
    return p[1];
}

// FUNCTION: 0x00515560
void GUI::ScaleformManager::MoviesUnderPoint(const int *point, std::vector<GuiMovie *> &outVector)
{
    struct State
    {
        GuiMovie *movie;
        std::pair<GuiMovieSet::Set::const_iterator, bool> it;
    } state;
    DefaultSet<GuiMovie *>::Iterator &dit = *reinterpret_cast<DefaultSet<GuiMovie *>::Iterator *>(&state.it);
    movies.Begin(dit);
    while (state.it.second)
    {
        GuiMovie *const &current = CurrentMovie(movies, dit);
        if (current->active ? ((state.movie = current), true) : ((state.movie = current), false))
        {
            bool hit = state.movie->GetMovieView()->HitTest((float)ReadPointX(point), (float)ReadPointY(point),
                                                            GFxMovieView::HitTest_ShapesNoInvisible);
            if (hit)
            {
                outVector.push_back(state.movie);
            }
        }
        movies.Next(dit);
    }
}

// From src/GUI/0x00515680_GUI_ScaleformManager_SendMouseMoves.cpp
// FUNCTION: 0x00515680
void GUI::ScaleformManager::SendMouseMoves()
{
    int pt[2];
    MouseToViewport(pt);
    if (pt[0] == -1 && pt[1] == -1)
    {
        for (unsigned i = 0; i < hoveredMovies.InlineSize(); ++i)
        {
            (*hoveredMovies.GetOrDefault(i))->SendMouseMove(pt, false);
        }
        hoveredMovies.Clear(false);
        return;
    }
    ECBase::ECDynArray<GuiMovie *> under(0);
    MoviesUnderPoint(pt, under);
    for (unsigned i = 0; i < hoveredMovies.InlineSize(); i++)
    {
        if (!under.VectorContains(*hoveredMovies.GetOrDefault(i)))
        {
            (*hoveredMovies.GetOrDefault(i))->SendMouseMove(pt, false);
        }
    }
    hoveredMovies = under;
    bool seen = false;
    for (unsigned n = hoveredMovies.InlineSize(); n > 0; --n)
    {
        (*hoveredMovies.GetOrDefault(n - 1))->SendMouseMove(pt, !seen);
        if ((*hoveredMovies.GetOrDefault(n - 1))->flags & 0x20)
        {
            seen = true;
        }
    }
    for (unsigned i = 0; i < draggedMovies.InlineSize(); i++)
    {
        (*draggedMovies.GetOrDefault(i))->SendMouseMove(pt, true);
    }
    if (pressedMovie && static_cast<GuiMovie *>(pressedMovie)->IsShown())
    {
        static_cast<GuiMovie *>(pressedMovie)->SendMouseMove(pt, true);
        bool l = IsKeyDown(0x36);
        bool m = IsKeyDown(0x37);
        bool r = IsKeyDown(0x38);
        static_cast<GuiMovie *>(pressedMovie)->SyncButtons(l, m, r, pt);
        if (!l && !m && !r)
        {
            pressedMovie = 0;
        }
    }
}

// From src/GUI/0x005159A0_GUI_ScaleformManager_StartDragging.cpp
// FUNCTION: 0x005159A0
void GUI::ScaleformManager::StartDragging(void *movie)
{
    if (movie != 0)
    {
        int pos[2];
        MouseToViewport(pos);
        bool left = IsKeyDown(0x36);
        bool middle = IsKeyDown(0x37);
        bool right = IsKeyDown(0x38);
        if (pressedMovie != 0)
        {
            static_cast<GuiMovie *>(pressedMovie)->SyncButtons(left, middle, right, pos);
        }
        ECBase::ECDynArray<unsigned int> &draggedArr =
            *reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&draggedMovies);
        if (draggedArr.IndexOf((unsigned int &)movie) == -1)
        {
            draggedArr.push_back(*(unsigned int *)&movie);
        }
    }
}

// From src/GUI/0x00515A70_GUI_ScaleformManager_LoadAtlasDescriptors.cpp
// FUNCTION: 0x00515A70
void GUI::ScaleformManager::LoadAtlasDescriptors()
{
    ECBase::ECDynArray<ECBase::ECString> atl(0);
    ECBase::ECDynArray<ECBase::ECString> ats(0);
    ECResMan::NameList names((ECBase::ECString()));
    ListXmlNames(names, L"xml");

    ECBase::ECList<ECBase::ECString>::Cursor it;
    names.GetFirst(&it);
    while (it.second)
    {
        ECBase::ECString *value = it.second ? &*it.first : &names.defaultValue;
        if (value->Find(L"atl_shared_", 0) != -1)
        {
            atl.InsertAt(*value, 0);
        }
        else
        {
            std::vector<ECBase::ECString> *target;
            if (value->Find(L"atl_", 0) != -1)
            {
                target = &atl;
            }
            else if (value->Find(L"ats_", 0) != -1)
            {
                target = &ats;
            }
            else
            {
                goto next;
            }
            target->push_back(*value);
        }
    next:
        names.GetNext_0xC(&it);
    }
    GUI::ScaleformAtlas *atlasPtr = reinterpret_cast<GUI::ScaleformAtlas *>(&atlas);
    atlasPtr->Clear();

    for (unsigned i = 0; i < ats.InlineSize(); ++i)
    {
        atlasPtr->LoadAtlasFile(ats[i]);
    }
    for (unsigned i = 0; i < atl.InlineSize(); ++i)
    {
        atlasPtr->LoadAtlasFile(atl[i]);
    }
}

// FUNCTION: 0x00515FE0
void GUI::ScaleformManager::Initialize(const ECBase::ECString &language)
{
    RegisterClass();
    EclipseGFxLog *log = new EclipseGFxLog;
    GFxLoader &gfx = loader;
    gfx.SetLog(log);
    GPtr<EclipseGFxFileOpener> file = *new EclipseGFxFileOpener;
    gfx.SetFileOpener(file);
    GPtr<EclipseGFxFSCommandHandler> command = *new EclipseGFxFSCommandHandler;
    gfx.SetFSCommandHandler(command);
    GPtr<EclipseGFxExternalInterface> external = *new EclipseGFxExternalInterface;
    gfx.SetExternalInterface(external);
    GPtr<EclipseGFxUserEventHandler> event = *new EclipseGFxUserEventHandler;
    gfx.SetUserEventHandler(event);
    GPtr<GFxRenderConfig> config = *new GFxRenderConfig;
    GRenderer *renderer = g_graphics->GetScaleformRenderer();
    if (renderer)
        config->SetRenderer(renderer);
    config->SetRenderFlags(GFxRenderConfig::RF_StrokeCorrect);
    gfx.SetRenderConfig(config);
    GPtr<GFxRenderStats> stats = *new GFxRenderStats;
    gfx.SetRenderStats(stats);
    GPtr<EclipseGFxImageCreator> creator = *new EclipseGFxImageCreator;
    gfx.SetImageCreator(creator);
    GPtr<EclipseGFxImageLoader> image = *new EclipseGFxImageLoader;
    gfx.SetImageLoader(image);
    GPtr<GFxFontMap> map = *new GFxFontMap;
    gfx.SetFontMap(map);
    map->MapFont("$TitleFont", "Nogard", GFxFontMap::MFF_Normal, 1.0f);
    map->MapFont("$BodyFont", "Dragon Text", GFxFontMap::MFF_Normal, 1.0f);
    GPtr<GFxFontLib> fonts = *new GFxFontLib;
    gfx.SetFontLib(fonts);
    ECBase::ECString fontPath = L"fonts_" + language + L".gfx";
    GPtr<GFxMovieDef> movie = *gfx.CreateMovie(fontPath.ToNarrow().c_str(), 0);
    if (!movie)
        movie = *gfx.CreateMovie("fonts_en-us.gfx", 0);
    fonts->AddFontsFrom(movie, true);
    LoadAtlasDescriptors();
}

// From src/GUI/0x005166C0_GUI_ScaleformManager_RegisterMessageHandlers.cpp
// FUNCTION: 0x005166C0
void GUI::ScaleformManager::RegisterMessageHandlers()
{
    RegisterHandler_PlayMovieMessage(MessageRegistry::Get());
    RegisterHandler_StopMovieMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorScrollUpMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorScrollDownMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorLeftButtonDownMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorLeftButtonDblClickMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorLeftButtonUpMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorRightButtonDownMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorRightButtonDblClickMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorRightButtonUpMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorMiddleButtonDownMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorMiddleButtonDblClickMessage(MessageRegistry::Get());
    RegisterHandler_GUICursorMiddleButtonUpMessage(MessageRegistry::Get());
}

// From src/GUI/0x00516760_GUI_ScaleformManager_Update.cpp
// FUNCTION: 0x00516760
void GUI::ScaleformManager::Update(float param_1, float param_2, bool param_3)
{
    static bool s_updateAlways = true;
    static bool s_updatePending;
    GUI::ScaleformManager *self = this;
    self->SendKeysAndText();
    if (!self->running)
    {
        return;
    }
    self->SendMouseMoves();
    if (!self->running)
    {
        return;
    }
    if (!s_updateAlways && !s_updatePending)
    {
        return;
    }
    DefaultSet<GuiMovie *>::Iterator it;
    DefaultSet<GuiMovie *> *set = reinterpret_cast<DefaultSet<GuiMovie *> *>(&self->movies);
    set->Begin(it);
    if (it.second)
    {
        do
        {
            GuiMovie *m = CurrentMovie(*set, it);
            if (m->IsShown())
            {
                m->Step(param_1, param_2, param_3);
            }
            set->Next(it);
        } while (it.second);
    }
    bool over = MouseOverInterface();
    CClientExoApp *app = g_clientExoApp;
    if (over && app->guiSystem != 0)
    {
        GuiMovie *cursor;
        ECBase::ECDynArray<GuiMovie *> &hoveredArr = hoveredMovies;
        if (hoveredArr.empty())
        {
            cursor = 0;
        }
        else
        {
            cursor = hoveredArr.Back();
            app = g_clientExoApp;
        }
        GuiMovie *pressed = static_cast<GuiMovie *>(pressedMovie);
        IGUISystem *gs = app->guiSystem;
        if (pressed != 0)
        {
            gs->SetDefaultCursorName(pressed->cursorName);
        }
        else if (cursor != 0)
        {
            gs->SetDefaultCursorName(cursor->cursorName);
        }
    }
    else
    {
        IGUISystem *gs = app->guiSystem;
        if (gs != 0)
        {
            gs->SetDefaultCursorName("standard");
        }
    }
    if (!param_3)
    {
        RemoveUnshownMovies();
    }
    s_updatePending = 0;
}

// From src/GUI/0x00517BF0_GUI_ScaleformManager_GetClassInfo.cpp
// FUNCTION: 0x00517BF0
Messages::ClassInfo *GUI::ScaleformManager::GetClassInfo()
{
    return StaticClassInfo();
}

#pragma warning(push)
#pragma warning(disable : 4716)
// From src/GUI/0x00517C20_GUI_ScaleformManager_RegisterClass.cpp
// FUNCTION: 0x00517C20
int GUI::ScaleformManager::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        GUI::ScaleformManager::RegisterMessageHandlers();
    }
    else
    {
        return 1;
    }
} // HACK(0x00517C20): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

#pragma warning(pop)

// From src/GUI/0x00518060_GUI_ScaleformManager_PreloadSharedAtlases.cpp
// FUNCTION: 0x00518060
void GUI::ScaleformManager::PreloadSharedAtlases()
{
    ECBase::ECDynArray<ECBase::ECString> *names = reinterpret_cast<GUI::ScaleformAtlas *>(&atlas)->GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i)
    {
        if ((*names)[i].Find(L"_shared_", 0) != -1)
        {
            reinterpret_cast<ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> > *>(
                &sharedAtlasTextures)
                ->push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}

// From src/GUI/0x00518190_GUI_ScaleformManager_LoadIconAtlases.cpp
// FUNCTION: 0x00518190
void GUI::ScaleformManager::LoadIconAtlases()
{
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> > &icons =
        *reinterpret_cast<ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> > *>(
            &iconAtlasTextures);
    icons.Clear(false);
    ECBase::ECDynArray<ECBase::ECString> *names = reinterpret_cast<GUI::ScaleformAtlas *>(&atlas)->GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i)
    {
        if ((*names)[i].Find(L"atl_ico_", 0) == 0)
        {
            icons.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}

// From src/GUI/0x005182C0_GUI_ScaleformManager_ClearTextureList1F4.cpp
// FUNCTION: 0x005182C0
void GUI::ScaleformManager::ClearTextureList1F4()
{
    reinterpret_cast<ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> > *>(&iconAtlasTextures)
        ->Clear(false);
}

// From src/GUI/0x005182D0_GUI_ScaleformManager_Clone.cpp
// FUNCTION: 0x005182D0
Messages::MessageReceiver *GUI::ScaleformManager::Clone()
{
    return new ScaleformManager(*this);
}

#include "SmartData/TokenManager.h"
extern GUI::ScaleformManager *g_scaleformManager;

// FUNCTION: 0x00517790
GUI::ScaleformManager::ScaleformManager()
    : loader(*new GFxFileOpener, *new GFxZlibSupport, *new GFxJpegSupport), shuttingDown(false), running(true),
      unk16(false), movieDefs(GPtr<GFxMovieDef>()), movieViews(GPtr<GFxMovieView>()), movies(0), hoveredMovies(0),
      draggedMovies(0), pressedMovie(0), enableDebugMovie(true), platform(ECBase::ECString()), sharedAtlasTextures(0),
      iconAtlasTextures(0)
{
    g_scaleformManager = this;
    SmartData::TokenManager::Get()->RegisterToken(L"Scaleform", &smartObject);
    smartObject.AddNamedMember(L"EnableDebugMovie", &enableDebugMovie);
    smartObject.AddNamedMember(L"Platform", &platform);
    platform.Set(L"PC");
}

// FUNCTION: 0x00517C50
GUI::ScaleformManager::ScaleformManager(const ScaleformManager &other)
    : loader(*new GFxFileOpener, *new GFxZlibSupport, *new GFxJpegSupport), movieDefs(GPtr<GFxMovieDef>()),
      movieViews(GPtr<GFxMovieView>()), movies(0), hoveredMovies(0), draggedMovies(0), enableDebugMovie(false),
      platform(ECBase::ECString()), sharedAtlasTextures(0), iconAtlasTextures(0)
{
}

// FUNCTION: 0x00517ED0
GUI::ScaleformManager::~ScaleformManager()
{
    shuttingDown = true;
    StopAllMovies();
    movieViews.map.clear();
    movieDefs.map.clear();
    sharedAtlasTextures.Clear(false);
}

// FUNCTION: 0x005143E0
template <> bool WStringMap<GPtr<GFxMovieDef> >::Insert(const ECBase::ECString &key, const GPtr<GFxMovieDef> &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x00514460
template <> bool WStringMap<GPtr<GFxMovieView> >::Insert(const ECBase::ECString &key, const GPtr<GFxMovieView> &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x005146E0
GPtr<GFxMovieDef> GUI::ScaleformManager::GetMovieDef(const ECBase::ECString &name)
{
    ECBase::ECString path(name);
    if (path.Right(4) != L".swf" && path.Right(4) != L".gfx")
        path.append(L".swf");
    if (movieDefs.map.find(name) != movieDefs.map.end())
        return movieDefs.GetOrDefault(name);
    GPtr<GFxMovieDef> created(*loader.CreateMovie(path.ToNarrow().c_str(), 0));
    movieDefs.Insert(name, created);
    return created;
}

static __forceinline GFxMovieView &DisableInvisibleAdvance(const GPtr<GFxMovieView> &view)
{
    if (view->IsNoInvisibleAdvanceFlagSet())
        return *view;
    _ReadWriteBarrier();
    view->SetNoInvisibleAdvanceFlag(true);
    return *view;
}

// FUNCTION: 0x00514940
GPtr<GFxMovieView> GUI::ScaleformManager::CreateMovieView(const ECBase::ECString &name)
{
    GPtr<GFxMovieView> result;
    if (running)
    {
        TexManager::TextureManager *textures = TexManager::TextureManager::Get();
        textures->GetTexturePool()->DestroyFreeTextures(INT_MAX);
        if (movieViews.map.find(name) != movieViews.map.end())
        {
            result = movieViews.GetOrDefault(name);
        }
        else
        {
            GPtr<GFxMovieDef> definition = GetMovieDef(name);
            if (definition.GetPtr() != 0)
            {
                EclipseGFxImageInitializationVisitor visitor;
                definition->VisitResources(&visitor);
                GFxMovieView *view = definition->CreateInstance(false);
                result.Clear();
                result.GetRawRef() = view;
                if (view != 0)
                {
                    DisableInvisibleAdvance(result).SetBackgroundAlpha(0.0f);
                    result->SetViewAlignment(GFxMovieView::Align_Center);
                    ResizeView(result.GetPtr());
                    movieViews.Insert(name, result);
                }
            }
        }
    }
    return result;
}

#include "Input/DeviceStates.h"
#include "ECInput/RawInputWin32.h"

Messages::ClassInfo GUI::ScaleformManager::s_classInfo = {-1, 0};

static __forceinline ECInput::RawInputWin32 *GetKeyboard()
{
    Input::DeviceStates *devices = static_cast<Input::DeviceStates *>(Input::DeviceStates::Get());
    return static_cast<ECInput::RawInputWin32 *>(devices->GetRawInputDevice());
}

static __forceinline unsigned short &CharacterAt(ECBase::ECDynArray<unsigned short> &characters, unsigned index,
                                                 unsigned short &fallback)
{
    if (index < characters.InlineSize())
        return characters.ElementAt(index);
    return fallback;
}

// FUNCTION: 0x00514C90
void GUI::ScaleformManager::SendKeysAndText()
{
    if (hoveredMovies.empty())
        return;
    GuiMovie *movie = hoveredMovies.Back();
    if (!movie)
        return;

    static unsigned short s_defaultChar = 0;
    ECBase::ECDynArray<unsigned short> characters(GetKeyboard()->GetTypedCharacters());
    for (unsigned i = 0; i < characters.size(); ++i)
    {
        if (!CharacterAt(characters, i, s_defaultChar))
            continue;
        if (!keyboardFilter.empty() &&
            keyboardFilter.find(CharacterAt(characters, i, s_defaultChar), 0) != ECBase::ECString::npos)
            continue;
        GFxCharEvent event(CharacterAt(characters, i, s_defaultChar));
        movie->GetMovieView()->HandleEvent(event);
    }

    ECBase::ECDynArray<ECInput::WindowKeyEvent> keys(GetKeyboard()->GetWindowKeyEvents());
    for (unsigned i = 0; i < keys.size(); ++i)
    {
        GFxKey::Code code = static_cast<GFxKey::Code>(MapKeyCode(keys[i].keyCode));
        if (code != GFxKey::VoidSymbol)
        {
            GFxKeyEvent event(keys[i].state == 0x20000 ? GFxEvent::KeyDown : GFxEvent::KeyUp, code);
            event.SpecialKeysState.SetShiftPressed((keys[i].modifiers >> 20) & 1);
            event.SpecialKeysState.SetCtrlPressed((keys[i].modifiers >> 21) & 1);
            event.SpecialKeysState.SetAltPressed((keys[i].modifiers >> 22) & 1);
            event.SpecialKeysState.SetCapsToggled(false);
            event.SpecialKeysState.SetNumToggled(false);
            event.SpecialKeysState.SetScrollToggled(false);
            movie->GetMovieView()->HandleEvent(event);
        }
    }
}

// Startup-constructed debug movie name (0x00C3134C; init 0x00ACF370, atexit 0x00AD5B70).
#pragma bss_seg(push, ".bss$dbg")
static ECBase::ECString s_debugMovieName(L"Debug");
#pragma bss_seg(pop)

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void EclipseGFxLog::LogMessageVarg(LogMessageType, const char *, va_list)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EclipseGFxUserEventHandler::HandleEvent(GFxMovieView *, const GFxEvent &)
{
}
