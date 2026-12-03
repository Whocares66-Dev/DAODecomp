#pragma once
#include "NoWinClassMacros.h"
// GUI::GUISystem (sizeof 0x134 (Clone 0x005249F0 allocates 0x134)): the GUI
// system's implementation of IGUISystem. Constructor 0x00524240, vftable
// 0x00AF6744. Members are the real types the constructor builds: the scene map
// (the engine's Map, 0x14), the cached scene ids (ECDynArray), the
// TestString/TestInt/TestBool/Debug* attributes registered in the +0x1C member
// table, the viewport rectangle.
#include "IGUISystem.h"
#include "Map.h"
#include "DeletingMap.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUIManager.h"
#include "Messages/ClassInfo.h"
#include "SmartData/Attribute.h"
namespace GraphicsStructures
{
class SelectionBox;
}
namespace GUI
{
class SetCursorMessage;
}
namespace Messages
{
class Message;
}
namespace GUI
{
class GUIScene;
class ScaleformManager;
class GUISystem : public IGUISystem
{
  public:
    DAO_DECLARE_CLASS_INFO(IGUISystem::StaticClassIdPtr())
    virtual Messages::ClassInfo *GetClassInfo();                        // slot 0
    virtual SmartData::SmartObject *Clone();                            // slot 1
    virtual int RegisterClass();                                        // slot 2
    virtual void RegisterMessageHandlers();                             // slot 3
    virtual bool Initialize(void *arg);                                 // slot 5
    virtual bool vf18();                                                // slot 6
    virtual bool Shutdown();                                            // slot 7
    virtual void Update(float a, float b, bool paused);                 // slot 8
    virtual void SetGuiVisible(bool visible);                           // slot 11
    virtual int SceneIdByName(const ECBase::ECString &name);            // slot 12
    virtual void OpenScreen(const ECBase::ECString &name);              // slot 17
    virtual void CloseScreen(const ECBase::ECString &name);             // slot 18
    virtual void HideScreen(const ECBase::ECString &name);              // slot 19
    virtual void CacheScene(unsigned int id);                           // slot 20
    virtual void UncacheScene(unsigned int id);                         // slot 21
    virtual void DisplayStatusMessage(void *text, unsigned int colour); // slot 23
    virtual GUI::GUIScene *Scene(int key);                              // slot 24
    virtual void SetCursor(ECBase::ECString *name);                     // slot 68
    virtual void SetDefaultCursorName(const ECBase::ECString &name);    // slot 69
    virtual bool MouseOverInterface();                                  // slot 71
    virtual int GetSelectionBox();                                      // slot 72
    virtual void PlayGUISound(int row, const ECBase::ECString &column); // slot 73
    virtual void PlaySound(void *eventName);                            // slot 74
    virtual void PlayOutroByName(const ECBase::ECString &name);     // slot 81 (0x00523C70: the argument goes unchanged
                                                                    // to SceneIdByName (slot 12, const ECString&))
    virtual void vf148();                                           // slot 82
    virtual void vf14C();                                           // slot 83
    virtual void vf150(int, int);                                           // slot 84
    void AddScene(int id, GUIScene *scene);                         // 0x005240D0
    GUISystem();                                                    // 0x00524240
    GUISystem(const GUISystem &other);                              // 0x00524710
    bool HandleMessage_Message(const ::Messages::Message &message); // 0x00523920
    bool HandleMessage_SetCursorMessage(const ::GUI::SetCursorMessage &message); // 0x00523940
    bool HasViewportChanged();                                                   // 0x00523A80
    void RegisterHandler_Message();                                              // 0x00523CF0
    void RegisterHandler_SetCursorMessage();                                     // 0x00523D50
    void UncacheAllScenes();                                                     // 0x005241A0
    ~GUISystem();                                                                // 0x00524880
    static ECBase::ECString s_name;                  // 0x00C31608: the name the TokenManager knows the system by
    DeletingMap<int, GUIScene *> scenes;             // +0x58
    ECBase::ECDynArray<unsigned int> cachedSceneIds; // +0x6C (unsigned: UncacheScene 0x00524085 and CacheScene
                                                     // 0x00524158 pass the unsigned id's own address to
                                                     // RemoveValue / ECDynArray<unsigned int>::IndexOf
                                                     // 0x0063C4B0)
    bool guiVisible;                                 // +0x7C
    Messages::MessageReceiver *field80;              // +0x80: deleted through slot 4 by the destructor, zeroed
                                                     // after; the constructor stores 0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        testString; // +0x84 ("TestString")
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        testInt; // +0xAC ("TestInt")
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        testInt2; // +0xBC ("TestInt2")
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        testBool;                                   // +0xCC ("TestBool")
    GraphicsStructures::SelectionBox *selectionBox; // +0xDC
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        debugMoviesUnderMouse;          // +0xE0
    ScreenRect rect;                    // +0xF0
    bool viewportFlag;                  // +0x100
    ECBase::ECString defaultCursorName; // +0x104
    ScaleformManager *scaleformManager; // +0x120
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        debugDirtyTokenObservers; // +0x124

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::GUI::SetCursorMessage &message);
    bool HandleMessage(const ::Messages::Message &message);
};
} // namespace GUI
extern GUI::GUISystem *g_GUISystem; // 0x00C31604, set by the constructor
