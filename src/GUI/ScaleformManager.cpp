#include "PCH/GUIPCH.h"
#include "GUI/ScaleformManager.h"
#include "GUI/ScaleformMemoryAllocator.h"
#include "GUI/ScaleformDebugMemoryAllocator.h"
#include "GUI/MovieViewEquals.h"
#include "MapWithDescriptor.h"
#include "GuiMovie.h"
#include "GuiMovieSet.h"
#include "TexManager/TextureManager.h"
#include "TexManager/TexturePool.h"
#include "EclipseGFxImageInitializationVisitor.h"
#include "ECResMan/NameList.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "GUI/GUIManager.h"
#include "InputModes.h"
#include "gfx/GFxMovieDef.h"
#include "MessageRegistry.h"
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
#include "EclipseGFxLog.h"
#include "EclipseGFxFileOpener.h"
#include "EclipseGFxFSCommandHandler.h"
#include "EclipseGFxExternalInterface.h"
#include "EclipseGFxUserEventHandler.h"
#include "EclipseGFxImageCreator.h"
#include "EclipseGFxImageLoader.h"
#include "SmartData/TokenManager.h"
#include "Input/DeviceStates.h"
#include "ECInput/RawInputWin32.h"

unsigned int GUICursorLeftButtonDblClickMessage::GetType::s_guard;
unsigned int GUICursorLeftButtonDownMessage::GetType::s_guard;
unsigned int GUICursorLeftButtonUpMessage::GetType::s_guard;
unsigned int GUICursorMiddleButtonDblClickMessage::GetType::s_guard;
unsigned int GUICursorMiddleButtonDownMessage::GetType::s_guard;
unsigned int GUICursorMiddleButtonUpMessage::GetType::s_guard;
unsigned int GUICursorRightButtonDblClickMessage::GetType::s_guard;
unsigned int GUICursorRightButtonDownMessage::GetType::s_guard;
unsigned int GUICursorRightButtonUpMessage::GetType::s_guard;
unsigned int GUICursorScrollDownMessage::GetType::s_guard;
unsigned int GUICursorScrollUpMessage::GetType::s_guard;

namespace GUI
{
class __single_inheritance ScaleformManager;

extern ScaleformMemoryAllocator g_scaleformAllocator;

extern ScaleformDebugMemoryAllocator g_scaleformDebugAllocator;

} // namespace GUI

namespace ECMemory
{
void *__cdecl AllocateSwapped(int poolId, unsigned int size);

void *__cdecl ReallocateOrAllocate(void *ptr, unsigned int size);

} // namespace ECMemory
extern GUI::ScaleformManager *g_scaleformManager;

void __cdecl ProfileLoadTag(int) throw();

#pragma intrinsic(_ReadWriteBarrier)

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

// Out of line in the exe: the result pairs' constructor (0x005389F0).
template __declspec(noinline) std::pair<GuiMovieSet::iterator, bool>::pair();

struct GuiMovieTreeAccess : GuiMovieSet::Set::_Mybase
{
    typedef _Nodeptr NodePointer;
};

template __declspec(noinline) void GuiMovieSet::Set::_Mybase::_Erase(GuiMovieTreeAccess::NodePointer);

// out of line in the exe (0x004C3F90)
template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type);

template <class T> DefaultSet<T>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

template <>
inline __declspec(noinline) std::pair<std::multiset<GuiMovie *>::const_iterator, bool>::pair() : first(), second()
{
}

template <> __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair() : first(), second()
{
}

__forceinline void ListXmlNames(ECResMan::NameList &names, const ECBase::ECString &ext)
{
    ECResMan::Manager()->ListNames(&names, &g_emptyString, const_cast<ECBase::ECString *>(&ext), 0, &g_emptyString);
}

static __forceinline bool IsKeyDown(int key)
{
    return Input::Get()->IsDown(&key);
}

static __forceinline void InsertMovie(DefaultSet<GuiMovie *> &movies, GuiMovie *movie)
{
    movies.Insert(&movie);
}

template <class Method>
static __forceinline void SetScaleformHandler(Messages::Private::MessageHandler *h, Method method)
{
    union {
        Method fn;
        bool(__thiscall *address)(void *, void *);
    } u;
    u.fn = method;
    h->scaleformHandlerFn = u.address;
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

namespace GUI
{
// FUNCTION: 0x005108E0
void __cdecl InstallScaleformAllocators()
{
    GMemory::SetAllocator(&g_scaleformAllocator);
    GMemory::SetSystemAllocator(&g_scaleformAllocator);
    GMemory::SetDebugAllocator(&g_scaleformDebugAllocator);
}

} // namespace GUI
// From src/GUI/0x00510900_GuiMovieSet_LayerLess.cpp
// FUNCTION: 0x00510900
bool LayerLess::operator()(GuiMovie *a, GuiMovie *b) const
{
    return a->layer < b->layer;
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

// FUNCTION: 0x005109E0 GPtr<GFxMovieView>::~GPtr

// FUNCTION: 0x00510A00 GPtr<GFxMovieDef>::~GPtr

// FUNCTION: 0x00510CA0
GUI::GUIManager *GUI::GUIManager::Get()
{
    if (s_instance == 0)
    {
        ProfileLoadTag(2);
        GUIManager *p = new GUIManager();
        s_instance = p;
        ProfileLoadTag(2);
    }
    return s_instance;
}

// FUNCTION: 0x00510EE0 GFxSharedState::GetRenderConfig

// From src/GUI/0x00510F00_GUI_ScaleformMemoryAllocator_Free.cpp
// FUNCTION: 0x00510F00
void GUI::ScaleformMemoryAllocator::Free(void *block)
{
    ::operator delete(block);
}

// From src/GUI/0x00510F10_GUI_ScaleformMemoryAllocator_Alloc.cpp
// FUNCTION: 0x00510F10
void *GUI::ScaleformMemoryAllocator::Alloc(unsigned int size)
{
    return ::operator new(size);
}

// From src/GUI/0x00510F20_GUI_ScaleformMemoryAllocator_AllocAligned.cpp
// FUNCTION: 0x00510F20
void *GUI::ScaleformMemoryAllocator::AllocAligned(unsigned int size, unsigned int align, unsigned int extra)
{
    return ECMemory::AllocateSwapped(align, size + extra);
}

void GUI::ScaleformMemoryAllocator::FreeAligned(void *block)
{
    ::operator delete(block);
}

// Realloc is the exe's 0x008192C0, the body Physics::PhysicsAllocator::realloc also has (the linker folds the two).
void *GUI::ScaleformMemoryAllocator::Realloc(void *memory, unsigned int size)
{
    return ECMemory::ReallocateOrAllocate(memory, size);
}

// From src/GUI/0x00510F40_GUI_ScaleformDebugMemoryAllocator_Free.cpp
// FUNCTION: 0x00510F40
void GUI::ScaleformDebugMemoryAllocator::Free(void *p, int blocktype, const char *pfilename, int line,
                                              const char *pclassname)
{
    ::operator delete(p);
}

// From src/GUI/0x00510F50_GUI_ScaleformDebugMemoryAllocator_Alloc.cpp
// FUNCTION: 0x00510F50
void *GUI::ScaleformDebugMemoryAllocator::Alloc(unsigned int size, int blocktype, const char *pfilename, int line,
                                                const char *pclassname)
{
    return ::operator new(size);
}

// From src/GUI/0x00510F60_GUI_ScaleformDebugMemoryAllocator_Realloc.cpp
// FUNCTION: 0x00510F60
void *GUI::ScaleformDebugMemoryAllocator::Realloc(void *p, unsigned int size, int blocktype, const char *pfilename,
                                                  int line, const char *pclassname)
{
    return ECMemory::ReallocateOrAllocate(p, size);
}

void GUI::ScaleformDebugMemoryAllocator::FreeAligned(void *p, int blocktype, const char *pfilename, int line,
                                                     const char *pclassname)
{
    ::operator delete(p);
}

// From src/GUI/0x00510F80_GUI_ScaleformDebugMemoryAllocator_AllocAligned.cpp
// FUNCTION: 0x00510F80
void *GUI::ScaleformDebugMemoryAllocator::AllocAligned(unsigned int size, unsigned int align, unsigned int extra,
                                                       int blocktype, const char *pfilename, int line,
                                                       const char *pclassname)
{
    return ECMemory::AllocateSwapped(align, size);
}

// FUNCTION: 0x00511010 GFxLogBase<GFxLog>::`scalar deleting destructor'

// FUNCTION: 0x00511030
void EclipseGFxFSCommandHandler::Callback(GFxMovieView *pmovie, const char *pcommand, const char *parg)
{
    if (pmovie != 0 && g_scaleformManager != 0)
    {
        g_scaleformManager->DispatchFSCommand(pmovie, (char *)pcommand, (int)parg);
    }
}

// FUNCTION: 0x00511050
void EclipseGFxExternalInterface::Callback(GFxMovieView *movieView, const char *methodName, const GFxValue *args,
                                           UInt argCount)
{
    if (movieView != 0 && g_scaleformManager != 0)
    {
        g_scaleformManager->DispatchExternalInterface(movieView, (char *)methodName, (int)args, (int)argCount);
    }
}

// FUNCTION: 0x00511070
bool GUI::MovieViewEquals::operator()(GuiMovie *movie)
{
    return movie->GetMovieView() == view;
}

// FUNCTION: 0x005110B0
void EclipseGFxImageInitializationVisitor::Visit(GFxMovieDef *, GFxResource *resource, GFxResourceId, const char *)
{
    const unsigned int type = resource->GetResourceTypeCode();
    if ((type & GFxResource::RT_TypeCode_Mask) == GFxResource::MakeTypeCode(GFxResource::RT_Image))
    {
        GImageInfoBase *image = static_cast<GFxImageResource *>(resource)->GetImageInfo();
        image->GetTexture(g_graphics->GetScaleformRenderer());
    }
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

namespace Messages
{
namespace Private
{
// FUNCTION: 0x00511350
bool MessageHandler::Handle_ScaleformManagerReceiver(void *receiver, void *message)
{
    return scaleformHandlerFn(receiver, message);
}
} // namespace Private
} // namespace Messages

// From src/GUI/0x005113A0_EclipseGFxFileOpener_OpenFile.cpp
// FUNCTION: 0x005113A0
GFile *EclipseGFxFileOpener::OpenFile(const char *file)
{
    return (GFile *)new GUI::ScaleformResourceFile(file);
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

// FUNCTION: 0x00511640 std::_Find_if<std::_Tree::iterator,GUI::MovieViewEquals>

// From src/GUI/0x00511730_GUI_ScaleformManager_FindMovie.cpp
// FUNCTION: 0x00511730
GuiMovie *GUI::ScaleformManager::FindMovie(const ECBase::ECString &name)
{
    std::pair<std::set<GuiMovie *>::const_iterator, bool> it;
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

// FUNCTION: 0x005117E0 GPtr<GTexture>::~GPtr

// FUNCTION: 0x00511810 std::find_if<std::_Tree::iterator,GUI::MovieViewEquals>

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
    {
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
    }
    // Release builds strip the non-atlas fallback branch, leaving three dead
    // unwind states (5: prev=0, 6: prev=5, 7: prev=5, action=0) in 0x00BA398C.
    if (0)
    {
        GPtr<GTexture> texture = *info.render->renderer->CreateTexture();
        if (!(texture && texture->InitTextureFromFile(name.ToNarrow().c_str(), 0, 0)))
        {
            return 0;
        }
        return new GImageInfo(texture, 0, 0);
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

// From src/GUI/0x00512000_GuiMovieSet_DeleteAll.cpp
// FUNCTION: 0x00512000
void GuiMovieSet::DeleteAll()
{
    for (iterator it = movies.begin(); it != movies.end(); ++it)
    {
        GuiMovie *m = *it;
        delete m;
    }
    movies.clear();
}

// From src/GUI/0x00512100_GuiMovieSet_Find.cpp
// FUNCTION: 0x00512100
std::pair<GuiMovieSet::iterator, bool> GuiMovieSet::Find(GPtr<GFxMovieView> view)
{
    std::pair<iterator, bool> found;
    found.first = std::find_if(movies.begin(), movies.end(), GUI::MovieViewEquals(view));
    if (found.first != movies.end())
        found.second = true;
    return found;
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
        SetScaleformHandler(h, &ScaleformManager::HandleMessage_StopMovieMessage);
    }
    else
    {
        h = 0;
    }
    if ((StopMovieMessage::GetType::s_guard & 1) == 0)
    {
        StopMovieMessage::GetType::s_guard |= 1;
        StopMovieMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    registry->Register(StaticClassInfo(), &StopMovieMessage::s_classInfo, h);
}

// From src/GUI/0x00512310_EclipseGFxImageCreator_CreateImage.cpp
// FUNCTION: 0x00512310
void *EclipseGFxImageCreator::CreateImage(GUI::ImageCreateInfo &createInfo)
{
    switch (createInfo.type)
    {
    case 2:
        return g_scaleformManager->CreateAtlasImage(createInfo);
    default:
        return GFxImageCreator::CreateImage(createInfo);
    }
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
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorScrollUpMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorScrollUpMessage::s_classInfo, h);
}

// From
// src/GUI/0x005128D0_GUI_ScaleformManager_RegisterHandler_GUICursorScrollDownMessage.cpp
// FUNCTION: 0x005128D0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorScrollDownMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorScrollDownMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorScrollDownMessage::s_classInfo, h);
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
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonDownMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorLeftButtonDownMessage::s_classInfo, h);
}

// From
// src/GUI/0x00512EB0_GUI_ScaleformManager_RegisterHandler_GUICursorLeftButtonDblClickMessage.cpp
// FUNCTION: 0x00512EB0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDblClickMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonDblClickMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorLeftButtonDblClickMessage::s_classInfo, h);
}

// From
// src/GUI/0x00512F40_GUI_ScaleformManager_RegisterHandler_GUICursorLeftButtonUpMessage.cpp
// FUNCTION: 0x00512F40
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonUpMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonUpMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorLeftButtonUpMessage::s_classInfo, h);
}

// From
// src/GUI/0x00512FD0_GUI_ScaleformManager_RegisterHandler_GUICursorRightButtonDownMessage.cpp
// FUNCTION: 0x00512FD0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonDownMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorRightButtonDownMessage::s_classInfo, h);
}

// From
// src/GUI/0x00513060_GUI_ScaleformManager_RegisterHandler_GUICursorRightButtonDblClickMessage.cpp
// FUNCTION: 0x00513060
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDblClickMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonDblClickMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorRightButtonDblClickMessage::s_classInfo, h);
}

// From
// src/GUI/0x005130F0_GUI_ScaleformManager_RegisterHandler_GUICursorRightButtonUpMessage.cpp
// FUNCTION: 0x005130F0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonUpMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonUpMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorRightButtonUpMessage::s_classInfo, h);
}

// From
// src/GUI/0x00513180_GUI_ScaleformManager_RegisterHandler_GUICursorMiddleButtonDownMessage.cpp
// FUNCTION: 0x00513180
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDownMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonDownMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorMiddleButtonDownMessage::s_classInfo, h);
}

// From
// src/GUI/0x00513210_GUI_ScaleformManager_RegisterHandler_GUICursorMiddleButtonDblClickMessage.cpp
// FUNCTION: 0x00513210
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDblClickMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonDblClickMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorMiddleButtonDblClickMessage::s_classInfo, h);
}

// From
// src/GUI/0x005132A0_GUI_ScaleformManager_RegisterHandler_GUICursorMiddleButtonUpMessage.cpp
// FUNCTION: 0x005132A0
void __fastcall GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonUpMessage(MessageRegistry *registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonUpMessage,
                                                            &GUI::ScaleformManager::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(8);
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        SetScaleformHandler(h, &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage);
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
    registry->Register(StaticClassInfo(), &GUICursorMiddleButtonUpMessage::s_classInfo, h);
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

// From src/GUI/0x005145C0_GuiMovieSet_Insert.cpp
// FUNCTION: 0x005145C0
template <> void DefaultSet<GuiMovie *>::Insert(GuiMovie *const *record)
{
    reinterpret_cast<GuiMovieSet::Set *>(&set)->insert(*record);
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
            InsertMovie(movies, movie);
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

static __forceinline ECInput::RawInputWin32 *GetKeyboard()
{
    Input::DeviceStates *devices = static_cast<Input::DeviceStates *>(Input::DeviceStates::Get());
    return static_cast<ECInput::RawInputWin32 *>(devices->GetRawInputDevice());
}

static __forceinline ECInput::TypedCharacter &CharacterAt(ECBase::ECDynArray<ECInput::TypedCharacter> &characters,
                                                          unsigned index, ECInput::TypedCharacter &fallback)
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

    static ECInput::TypedCharacter s_defaultChar = {0};
    ECBase::ECDynArray<ECInput::TypedCharacter> characters(GetKeyboard()->GetTypedCharacters());
    for (unsigned i = 0; i < characters.size(); ++i)
    {
        if (!CharacterAt(characters, i, s_defaultChar).value)
            continue;
        if (!keyboardFilter.empty() &&
            keyboardFilter.find(CharacterAt(characters, i, s_defaultChar).value, 0) != ECBase::ECString::npos)
            continue;
        GFxCharEvent event(CharacterAt(characters, i, s_defaultChar).value);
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

// From src/GUI/0x00515560_GUI_ScaleformManager_MoviesUnderPoint.cpp
static __forceinline int ReadPointX(const int *p)
{
    return p[0];
}

static __forceinline int ReadPointY(const int *p)
{
    return p[1];
}

// Implicitly instantiated by ScaleformManager's constructors and LoadAtlasDescriptors.
// FUNCTION: 0x00515030 DefaultSet<GuiMovie *>::DefaultSet

// FUNCTION: 0x005150C0 ECBase::ECDynArray<ECString >::InsertAt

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
        SetScaleformHandler(h, &ScaleformManager::HandleMessage_PlayMovieMessage);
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
    registry->Register(StaticClassInfo(), &PlayMovieMessage::s_classInfo, h);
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

// FUNCTION: 0x00515560
void GUI::ScaleformManager::MoviesUnderPoint(const int *point, std::vector<GuiMovie *> &outVector)
{
    struct State
    {
        GuiMovie *movie;
        std::pair<std::set<GuiMovie *>::const_iterator, bool> it;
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
        GuiMovie *const &m = reinterpret_cast<GuiMovie *const &>(movie);
        if (draggedMovies.IndexOf(m) == -1)
        {
            draggedMovies.push_back(m);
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
    atlas.Clear();

    for (unsigned i = 0; i < ats.InlineSize(); ++i)
    {
        atlas.LoadAtlasFile(ats[i]);
    }
    for (unsigned i = 0; i < atl.InlineSize(); ++i)
    {
        atlas.LoadAtlasFile(atl[i]);
    }
}

// The movie def and view caches' constructors and destructors, emitted for ScaleformManager's constructors and
// destructor.
// FUNCTION: 0x00515CE0 WStringMap<GPtr<GFxMovieDef> >::WStringMap

// FUNCTION: 0x00515DA0 WStringMap<GPtr<GFxMovieDef> >::~WStringMap

// FUNCTION: 0x00515E40 WStringMap<GPtr<GFxMovieView> >::WStringMap

// FUNCTION: 0x00515F10 WStringMap<GPtr<GFxMovieView> >::~WStringMap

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
    DefaultSet<GuiMovie *> *set = &self->movies;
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

// FUNCTION: 0x00516A20
GImageInfoBase *GUI::ScaleformManager::LoadImage(const char *purl)
{
    ECBase::ECString path;
    if (!strncmp(purl, "img://", 6))
        path = purl + 6;
    else if (!strncmp(purl, "imgps://", 8))
        path = purl + 8;

    int query = path.Find(L"?", 0);
    int width = 0;
    int height = 0;
    bool allowAsync = false;
    if (query > 0)
    {
        unsigned size = path.size();
        int at = path.Find(L"?Width=", query);
        if (at > 0)
            width = path.Right(size - at - 7).WideToLongSigned();
        at = path.Find(L"&Height=", query);
        if (at > 0)
            height = path.Right(size - at - 8).WideToLongSigned();
        at = path.Find(L"?Async=", query);
        allowAsync = path.Right(size - at - 7).WideToLongSigned() == 1;
        path.resize(query);
    }

    {
        AtlasInfo found = atlas.Find(path);
        if (!found.texture.empty())
        {
            Multithreading::SynchSafePointer<Graphics::Texture> sheet =
                TexManager::TextureManager::Get()->Load(found.texture, 1, 0);
            Graphics::TextureInternal *native = sheet.Get()->GetNativeTexture();
            int imageWidth = native->GetWidth();
            int imageHeight = native->GetHeight();
            imageWidth = (int)(imageWidth * found.u1 + 0.5);
            imageHeight = (int)(imageHeight * found.v1 + 0.5);
            if (width > 0)
                imageWidth = width;
            if (height > 0)
                imageHeight = height;
            GPtr<GFxRenderConfig> config = g_scaleformManager->loader.GetRenderConfig();
            GPtr<GTexture> texture = *config->GetRenderer()->CreateTexture();
            texture->SetUserData(&found);
            if (!(texture && texture->InitTextureFromFile(found.texture.ToNarrow().c_str(), imageWidth, imageHeight)))
            {
                return 0;
            }
            return new GImageInfo(texture, imageWidth, imageHeight);
        }
    }

    ECBase::ECString filePrefix(L"FILE:");
    Multithreading::SynchSafePointer<Graphics::Texture> image(0);
    if (width > 0 && height > 0 && (path.Right(3).ToLowerAscii() == L"png" || path.Right(3).ToLowerAscii() == L"jpg"))
    {
        TexManager::TextureManager::Get()->SetNextTextureSize(width, height);
    }
    if (path.find(filePrefix, 0) == 0)
    {
        path = path.CheckedSubstring(filePrefix.size(), (unsigned)-1);
        image = TexManager::TextureManager::Get()->LoadTextureFile(&path, 1);
    }
    else
    {
        ECBase::ECString name = path.Left(path.size() - 4);
        image = TexManager::TextureManager::Get()->Load(name, 1, allowAsync);
    }
    Graphics::TextureInternal *native = image.Get()->GetNativeTexture();
    int imageWidth = width > 0 ? width : native->GetWidth();
    int imageHeight = height > 0 ? height : native->GetHeight();
    GPtr<GFxRenderConfig> config = g_scaleformManager->loader.GetRenderConfig();
    GPtr<GTexture> texture = *config->GetRenderer()->CreateTexture();
    if (texture && static_cast<Renderer::GTextureD3D9Impl *>(texture.GetPtr())
                       ->InitTextureFromResource(&image, imageWidth, imageHeight))
    {
        return new GImageInfo(texture, imageWidth, imageHeight);
    }
    return 0;
}

// From src/GUI/0x00517390_EclipseGFxImageLoader_LoadImage.cpp
// FUNCTION: 0x00517390
GImageInfoBase *EclipseGFxImageLoader::LoadImage(const char *purl)
{
    return g_scaleformManager->LoadImage(purl);
}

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

// From src/GUI/0x00517BF0_GUI_ScaleformManager_GetClassInfo.cpp
// FUNCTION: 0x00517BF0 GUI::ScaleformManager::GetClassInfo

// From src/GUI/0x00517C20_GUI_ScaleformManager_RegisterClass.cpp
// FUNCTION: 0x00517C20 GUI::ScaleformManager::RegisterClass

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

// From src/GUI/0x00518060_GUI_ScaleformManager_PreloadSharedAtlases.cpp
// FUNCTION: 0x00518060
void GUI::ScaleformManager::PreloadSharedAtlases()
{
    ECBase::ECDynArray<ECBase::ECString> *names = atlas.GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i)
    {
        if ((*names)[i].Find(L"_shared_", 0) != -1)
        {
            sharedAtlasTextures.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}

// From src/GUI/0x00518190_GUI_ScaleformManager_LoadIconAtlases.cpp
// FUNCTION: 0x00518190
void GUI::ScaleformManager::LoadIconAtlases()
{
    iconAtlasTextures.Clear(false);
    ECBase::ECDynArray<ECBase::ECString> *names = atlas.GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i)
    {
        if ((*names)[i].Find(L"atl_ico_", 0) == 0)
        {
            iconAtlasTextures.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}

// From src/GUI/0x005182C0_GUI_ScaleformManager_ClearTextureList1F4.cpp
// FUNCTION: 0x005182C0
void GUI::ScaleformManager::ClearTextureList1F4()
{
    iconAtlasTextures.Clear(false);
}

Messages::ClassInfo GUI::ScaleformManager::s_classInfo = {-1, 0};

// From src/GUI/0x005182D0_GUI_ScaleformManager_Clone.cpp
// FUNCTION: 0x005182D0
Messages::MessageReceiver *GUI::ScaleformManager::Clone()
{
    return new ScaleformManager(*this);
}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void EclipseGFxLog::LogMessageVarg(LogMessageType, const char *, va_list)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EclipseGFxUserEventHandler::HandleEvent(GFxMovieView *, const GFxEvent &)
{
}

MapWithDescriptor DAT_00c3126c((LocString()));

MapWithDescriptor DAT_00c312a4((LocString()));

MapWithDescriptor DAT_00c312dc((LocString()));

MapWithDescriptor DAT_00c31314((LocString()));

ECBase::ECString DAT_00c3134c(L"Debug");

namespace GUI
{
ScaleformMemoryAllocator g_scaleformAllocator;

ScaleformDebugMemoryAllocator g_scaleformDebugAllocator;

} // namespace GUI
// FUNCTION: 0x00ACF2B0 `dynamic initializer for 'DAT_00c3126c''

// FUNCTION: 0x00ACF2E0 `dynamic initializer for 'DAT_00c312a4''

// FUNCTION: 0x00ACF310 `dynamic initializer for 'DAT_00c312dc''

// FUNCTION: 0x00ACF340 `dynamic initializer for 'DAT_00c31314''

// FUNCTION: 0x00ACF370 `dynamic initializer for 'DAT_00c3134c''

// FUNCTION: 0x00ACF390 GUI::`dynamic initializer for 'g_scaleformAllocator''

// FUNCTION: 0x00ACF3A0 GUI::`dynamic initializer for 'g_scaleformDebugAllocator''

// FUNCTION: 0x00AD5B70 `dynamic atexit destructor for 'DAT_00c3134c''

// FUNCTION: 0x00AD5B80 GUI::`dynamic atexit destructor for 'g_scaleformAllocator''

// FUNCTION: 0x00AD5BA0 `dynamic atexit destructor for 'DAT_00c3126c''

// FUNCTION: 0x00AD5BB0 `dynamic atexit destructor for 'DAT_00c312a4''

// FUNCTION: 0x00AD5BC0 `dynamic atexit destructor for 'DAT_00c312dc''

// FUNCTION: 0x00AD5BD0 `dynamic atexit destructor for 'DAT_00c31314''

template <class T> DefaultSet<T>::~DefaultSet()
{
    delete defaultValue;
}

template <class T> void DefaultSet<T>::Insert(const T *value)
{
    set.insert(*value);
}

template <class T> typename DefaultSet<T>::Iterator DefaultSet<T>::Erase(Iterator &it)
{
    Iterator next;
    if (it.second)
    {
        it.second = false;
        next.first = set.erase(reinterpret_cast<typename Set::iterator &>(it.first));
        if (next.first != set.end())
            next.second = true;
    }
    return next;
}

namespace Physics
{
class PhysicsActor;
} // namespace Physics

template DefaultSet<Physics::PhysicsActor *>::DefaultSet(Physics::PhysicsActor *);
template DefaultSet<Physics::PhysicsActor *>::~DefaultSet();
template void DefaultSet<Physics::PhysicsActor *>::Insert(Physics::PhysicsActor *const *);

// FUNCTION: 0x00827A30 DefaultSet<GuiMovie *>::~DefaultSet
