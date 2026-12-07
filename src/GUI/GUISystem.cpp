#include "PCH/GUIPCH.h"
#include "GUI/GUISystem.h"
#include "EclipseGame.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"
#include "GUI/SetCursorMessage.h"
#include "FloatyLayer.h"
#include "SmartData/TokenManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "MessageRegistry.h"
#include "GUI/ScaleformTokenObserver.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GraphicsStructures/SelectionBox.h"

unsigned int GUI::SetCursorMessage::GetType::s_guard;

Messages::ClassInfo GUI::GUISystem::s_classInfo = {-1, 0};
// FUNCTION: 0x00ACF520 `dynamic initializer for 'GUI::GUISystem::s_name''
// FUNCTION: 0x00AD5CD0 `dynamic atexit destructor for 'GUI::GUISystem::s_name''
ECBase::ECString GUI::GUISystem::s_name(L"GUI");

extern Eclipse::IGraphicsInternal *g_graphics;

typedef DeletingMap<int, GUI::GUIScene *> SceneMap;
typedef SceneMap::Tree::_Mybase SceneTree;
template __declspec(noinline) void SceneTree::_Erase(_Nodeptr);

template <>
ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                       SmartData::ObserverNotification>::GetValueAddress();

inline Messages::Private::MessageHandler::MessageHandler()
{
}

namespace Messages
{
namespace Private
{
template <>
inline MemberFunctionMessageHandler<GUI::GUISystem, Messages::Message,
                                    &GUI::GUISystem::HandleMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUISystem::*HandlerFn)(const Messages::Message &);
    *reinterpret_cast<HandlerFn *>(&handlerFn) = &GUI::GUISystem::HandleMessage_Message;
}
} // namespace Private
} // namespace Messages

__forceinline Messages::ClassInfo *SetCursorType()
{
    if ((GUI::SetCursorMessage::GetType::s_guard & 1) == 0)
    {
        GUI::SetCursorMessage::GetType::s_guard |= 1;
        GUI::SetCursorMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::SetCursorMessage::s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUISystem, GUI::SetCursorMessage,
                                                        &GUI::GUISystem::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUISystem::*Fn)(const GUI::SetCursorMessage &);
    Fn fn = &GUI::GUISystem::HandleMessage_SetCursorMessage;
    *(Fn *)&handlerFn = fn;
}

// From src/GUI/0x00523880_FloatyLayer_Get.cpp
// FUNCTION: 0x00523880
FloatyLayer *FloatyLayer::Get()
{
    static FloatyLayer *s_instance;
    if (s_instance == 0)
    {
        FloatyLayer *p = new FloatyLayer();
        s_instance = p;
    }
    return s_instance;
}

// From src/GUI/0x00523900_GUI_GUISystem_SetGuiVisible.cpp
// FUNCTION: 0x00523900
void GUI::GUISystem::SetGuiVisible(bool visible)
{
    guiVisible = visible;
    ScaleformManager *m = scaleformManager;
    if (m != 0)
    {
        m->SetRunning(visible);
        return;
    }
}

// From src/GUI/0x00523920_GUI_GUISystem_HandleMessage_Message.cpp
// FUNCTION: 0x00523920
bool GUI::GUISystem::HandleMessage_Message(const Messages::Message &message)
{
    bool result = false;
    ScaleformManager *m = scaleformManager;
    if (m != 0)
    {
        result = Messages::Send(const_cast<Messages::Message *>(&message), static_cast<Messages::MessageReceiver *>(m));
    }
    return result;
}

// From src/GUI/0x00523940_GUI_GUISystem_HandleMessage_SetCursorMessage.cpp
// FUNCTION: 0x00523940
bool GUI::GUISystem::HandleMessage_SetCursorMessage(const ::GUI::SetCursorMessage &message)
{
    SetCursor(const_cast<ECBase::ECString *>(&message.text));
    return true;
}

// FUNCTION: 0x00523960
void GUI::GUISystem::SetCursor(ECBase::ECString *name)
{
    if (*name == L"")
    {
        EclipseGame *game = EclipseGame::Get();
        game->platform->SetCursorByName(&defaultCursorName);
        return;
    }
    EclipseGame *game = EclipseGame::Get();
    game->platform->SetCursorByName(name);
}

// From src/GUI/0x005239B0_GUI_GUISystem_SetDefaultCursorName.cpp
// FUNCTION: 0x005239B0
void GUI::GUISystem::SetDefaultCursorName(const ECBase::ECString &name)
{
    defaultCursorName = name;
}

// From src/GUI/0x005239C0_GUI_GUISystem_MouseOverInterface.cpp
// FUNCTION: 0x005239C0
bool GUI::GUISystem::MouseOverInterface()
{
    return scaleformManager->MouseOverInterface();
}

// From src/GUI/0x005239D0_GUI_GUISystem_DisplayStatusMessage.cpp
// FUNCTION: 0x005239D0
void GUI::GUISystem::DisplayStatusMessage(void *text, unsigned int colour)
{
    FloatyLayer::Get()->DisplayStatusMessage(text, colour);
}

// From src/GUI/0x005239F0_GUI_GUISystem_Shutdown.cpp
// FUNCTION: 0x005239F0
bool GUI::GUISystem::Shutdown()
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int hash = tm->tokens.GetMemberId(&s_name);
    tm->ClearObject(hash);
    ScaleformManager *m = scaleformManager;
    if (m != 0)
    {
        delete m;
    }
    scaleformManager = 0;
    return GUIManager::Get()->DestroyInstance();
}

// From src/GUI/0x00523A40_GUI_GUISystem_PlaySound.cpp
// FUNCTION: 0x00523A40
void GUI::GUISystem::PlaySound(void *eventName)
{
    GUIManager::Get()->PlaySound(eventName);
}

// From src/GUI/0x00523A60_GUI_GUISystem_PlayGUISound.cpp
// FUNCTION: 0x00523A60
void GUI::GUISystem::PlayGUISound(int row, const ECBase::ECString &column)
{
    GUI::GUIManager::Get()->PlayGUISound(row, column);
}

// From src/GUI/0x00523A80_GUI_GUISystem_HasViewportChanged.cpp
// FUNCTION: 0x00523A80
bool GUI::GUISystem::HasViewportChanged()
{
    GUI::ScreenRect current = GUIManager::Get()->GetScreenRect();
    bool fullScreen = g_graphics->IsFullScreen();
    bool changed;
    if (rect.left == current.left && rect.top == current.top && rect.right == current.right &&
        rect.bottom == current.bottom && viewportFlag == fullScreen)
    {
        changed = false;
    }
    else
    {
        changed = true;
    }
    viewportFlag = fullScreen;
    rect = GUIManager::Get()->GetScreenRect();
    return changed;
}

// From src/GUI/0x00523B80_GUI_GUISystem_Update.cpp
// FUNCTION: 0x00523B80
void GUI::GUISystem::Update(float a, float b, bool paused)
{
    if (guiVisible && scaleformManager != 0)
    {
        if (HasViewportChanged())
        {
            scaleformManager->UpdateAllLayouts();
        }
        scaleformManager->Update(a, b, paused);
    }
    MessageRegistry *reg = MessageRegistry::Get();
    reg->DeliverPosted();
    if (guiVisible && scaleformManager != 0)
    {
        scaleformManager->DeliverAllTokens(paused);
    }
}

// From src/GUI/0x00523BF0_GUI_GUISystem_OpenScreen.cpp
// FUNCTION: 0x00523BF0
void GUI::GUISystem::OpenScreen(const ECBase::ECString &name)
{
    int sceneId = SceneIdByName(name);
    GUIScene *scene = Scene(sceneId);
    if (scene != 0)
    {
        if (scaleformManager != 0)
        {
            const ECBase::ECString &movieName = *scene->filename.GetValueAddress();
            scaleformManager->OpenMovie(sceneId, movieName, scene->layer, scene->movieFlags);
            GuiMovie *movie = scaleformManager->FindMovie(movieName);
            if (movie != 0)
            {
                movie->sceneFlagBF = scene->field_0xBF;
            }
        }
    }
}

// From src/GUI/0x00523C70_GUI_GUISystem_PlayOutroByName.cpp
// FUNCTION: 0x00523C70
void GUI::GUISystem::PlayOutroByName(const ECBase::ECString &name)
{
    GUIScene *scene = Scene(SceneIdByName(name));
    if (scene != 0)
    {
        ScaleformManager *m = scaleformManager;
        if (m != 0)
        {
            m->PlayOutro(*scene->filename.GetValueAddress());
        }
    }
}

// From src/GUI/0x00523CB0_GUI_GUISystem_HideScreen.cpp
// FUNCTION: 0x00523CB0
void GUI::GUISystem::HideScreen(const ECBase::ECString &name)
{
    GUIScene *scene = Scene(SceneIdByName(name));
    if (scene != 0)
    {
        ScaleformManager *m = scaleformManager;
        if (m != 0)
        {
            m->HideMovie(*scene->filename.GetValueAddress());
        }
    }
}

// From src/GUI/0x00523CF0_GUI_GUISystem_RegisterHandler_Message.cpp
// FUNCTION: 0x00523CF0
void GUI::GUISystem::RegisterHandler_Message()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUISystem, Messages::Message, &GUISystem::HandleMessage>
        Handler;
    Handler *h = new Handler;
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &Messages::Message::s_classInfo, h);
}

// From src/GUI/0x00523D50_GUI_GUISystem_RegisterHandler_SetCursorMessage.cpp
// FUNCTION: 0x00523D50
void GUI::GUISystem::RegisterHandler_SetCursorMessage()
{
    Handler *h = new Handler;
    SetCursorType();
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::SetCursorMessage::s_classInfo, h);
}

// FUNCTION: 0x00523DD0
bool GUI::GUISystem::Initialize(void *arg)
{
    Messages::MessageReceiver::RegisterMessageHandlers();
    RegisterClass();
    scaleformManager = new ScaleformManager();
    scaleformManager->Initialize(*static_cast<const ECBase::ECString *>(arg));
    SmartData::TokenManager::Get()->RegisterToken(s_name, this);
    return GUIManager::Get()->Initialize();
}

// From src/GUI/0x00523EB0_GUI_GUISystem_RegisterMessageHandlers.cpp
// FUNCTION: 0x00523EB0
void GUI::GUISystem::RegisterMessageHandlers()
{
    GUISystem *self = (GUISystem *)MessageRegistry::Get();
    self->RegisterHandler_Message();
    self = (GUISystem *)MessageRegistry::Get();
    self->RegisterHandler_SetCursorMessage();
}

// From src/GUI/0x00523ED0_GUI_GUISystem_SceneIdByName.cpp
// FUNCTION: 0x00523ED0
int GUI::GUISystem::SceneIdByName(const ECBase::ECString &name)
{
    Map<int, GUIScene *>::Iterator i;
    for (scenes.Begin(i); i.valid; scenes.Next(i))
    {
        GUIScene *scene = scenes.Value(i);
        if (scene && scene->name == name)
            return scenes.Key(i);
    }
    return -1;
}

// From src/GUI/0x00523FD0_GUI_GUISystem_Scene.cpp
// FUNCTION: 0x00523FD0
GUI::GUIScene *GUI::GUISystem::Scene(int key)
{
    return scenes.FindValue(key);
}

// From src/GUI/0x00523FF0_GUI_GUISystem_CloseScreen.cpp
// FUNCTION: 0x00523FF0
void GUI::GUISystem::CloseScreen(const ECBase::ECString &name)
{
    unsigned int sceneId = SceneIdByName(name);
    GUIScene *scene = Scene(sceneId);
    if (scene != 0)
    {
        ScaleformManager *m = scaleformManager;
        if (m == 0)
            return;
        const ECBase::ECString &movie = *scene->filename.GetValueAddress();
        m->StopMovie(movie);
        bool alsoUnload = true;
        if (cachedSceneIds.VectorContains(reinterpret_cast<const int &>(sceneId)))
        {
            alsoUnload = false;
        }
        scaleformManager->RemoveMovie(movie, alsoUnload);
    }
}

// From src/GUI/0x00524070_GUI_GUISystem_UncacheScene.cpp
// FUNCTION: 0x00524070
void GUI::GUISystem::UncacheScene(unsigned int id)
{
    unsigned int key = id;
    if (key != 0xffffffff)
    {
        cachedSceneIds.RemoveValue(reinterpret_cast<const int &>(id));
        GUIScene *scene = Scene(key);
        if (scene != 0)
        {
            ScaleformManager *m = scaleformManager;
            if (m != 0)
            {
                const ECBase::ECString &name = *scene->filename.GetValueAddress();
                if (!m->HasMovie(name))
                {
                    scaleformManager->RemoveMovie(name, true);
                }
            }
        }
    }
}

// From src/GUI/0x005240D0_GUI_GUISystem_AddScene.cpp
// FUNCTION: 0x005240D0
void GUI::GUISystem::AddScene(int id, GUIScene *scene)
{
    if (scenes.entries.find(id) == scenes.entries.end())
    {
        scenes.entries.insert(std::pair<const int, GUIScene *>(id, scene));
        scene->system = this;
        scene->RegisterClass();
    }
}

// From src/GUI/0x00524140_GUI_GUISystem_CacheScene.cpp
// FUNCTION: 0x00524140
void GUI::GUISystem::CacheScene(unsigned int id)
{
    if (id != 0xffffffff)
    {
        unsigned int key = id;
        if (cachedSceneIds.IndexOf(reinterpret_cast<const int &>(id)) == -1)
        {
            cachedSceneIds.push_back(reinterpret_cast<const int &>(id));
        }
        GUIScene *scene = Scene(key);
        if (scene != 0)
        {
            ScaleformManager *m = scaleformManager;
            if (m != 0)
            {
                m->PreloadMovieDef(*scene->filename.GetValueAddress());
            }
        }
    }
}

// From src/GUI/0x005241A0_GUI_GUISystem_UncacheAllScenes.cpp
// FUNCTION: 0x005241A0
void GUI::GUISystem::UncacheAllScenes()
{
    for (unsigned i = 0; i < cachedSceneIds.size(); ++i)
    {
        GUIScene *scene = Scene(cachedSceneIds[i]);
        if (scene != 0)
        {
            ScaleformManager *sm = scaleformManager;
            if (sm != 0)
            {
                const ECBase::ECString &name = *scene->filename.GetValueAddress();
                if (!sm->HasMovie(name))
                    scaleformManager->RemoveMovie(name, true);
            }
        }
    }
    cachedSceneIds.Clear(false);
}

// From src/GUI/0x00524880_GUI_GUISystem_GUISystem.cpp
// FUNCTION: 0x00524880
GUI::GUISystem::~GUISystem()
{
    scenes.DeleteAll();
    delete field80;
    field80 = 0;
    delete selectionBox;
    selectionBox = 0;
}

// From src/GUI/0x005249F0_GUI_GUISystem_Clone.cpp
// FUNCTION: 0x005249F0
SmartData::SmartObject *GUI::GUISystem::Clone()
{
    return new GUISystem(*this);
}

// From src/GUI/0x00524240_GUI_GUISystem_GUISystem.cpp
// FUNCTION: 0x00524240
GUI::GUISystem::GUISystem()
    : cachedSceneIds(0), guiVisible(true), field80(0), testString(L"Default"), testInt(0), testInt2(0), testBool(false),
      selectionBox(0), debugMoviesUnderMouse(false), rect(GUIManager::Get()->GetScreenRect()), viewportFlag(false),
      defaultCursorName(L"standard"), scaleformManager(0), debugDirtyTokenObservers(false)
{
    g_GUISystem = this;
    selectionBox = new GraphicsStructures::SelectionBox(0xff, 0xcc, 0, 0xff);
    AddNamedMember(L"DebugDirtyTokenObservers", &debugDirtyTokenObservers);
    AddNamedMember(L"DebugMoviesUnderMouse", &debugMoviesUnderMouse);
    AddNamedMember(L"TestString", &testString);
    AddNamedMember(L"TestInt", &testInt);
    AddNamedMember(L"TestInt2", &testInt2);
    AddNamedMember(L"TestBool", &testBool);
}

// From src/GUI/0x00524650_GUI_GUISystem_GetSelectionBox.cpp
// FUNCTION: 0x00524650
inline int GUI::GUISystem::GetSelectionBox()
{
    return (int)selectionBox;
}

// From src/GUI/0x00524690_GUI_GUISystem_GetClassInfo.cpp
// FUNCTION: 0x00524690
inline Messages::ClassInfo *GUI::GUISystem::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x005246C0_GUI_GUISystem_RegisterClass.cpp
// FUNCTION: 0x005246C0
inline void GUI::GUISystem::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (IGUISystem::StaticClassIdPtr()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUISystem::RegisterMessageHandlers();
    }
}

// From src/GUI/0x00524710_GUI_GUISystem_GUISystem_constGUISystem.cpp
// FUNCTION: 0x00524710
GUI::GUISystem::GUISystem(const GUISystem &other)
    : IGUISystem(), scenes(), cachedSceneIds(0), guiVisible(true), field80(0), testString(ECBase::ECString()),
      testInt(0), testInt2(0), testBool(false), selectionBox(0), debugMoviesUnderMouse(false), rect(),
      defaultCursorName(), scaleformManager(0), debugDirtyTokenObservers(false)
{
}

GUI::GUISystem *g_GUISystem;

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GUI::GUISystem::vf18()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GUI::GUISystem::vf148()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GUI::GUISystem::vf14C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUI::GUISystem::vf150(int, int)
{
}

// FUNCTION: 0x0086B9A0 ECBase::ECDynArray<int>::Clear
