#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "GUI/GUIScene.h"
#include "Game/ScriptConstants.h"
#include "IGUISystem.h"
#include "TlkString.h"
class LocString;

namespace GUI
{
// DragonAgeGUISystem allocates 0xF4 bytes at 0x0061513B.
class GUILoading : public GUIScene
{
  public:
    static GUILoading *FromSystem(IGUISystem &gui)
    {
        return static_cast<GUILoading *>(gui.Scene(ScriptConst::GUI_LOADING));
    }

    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x00728620
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x00728850
    virtual void RegisterClass()             // override slot 2, 0x00728650
    {
        if (StaticClassInfo()->id == -1)
        {
            if (GUIScene::StaticClassInfo()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUILoading();                       // override slot 4, 0x007288C0
    virtual void OnShow();                       // override slot 5, 0x0072B2A0
    virtual void Close();                        // override slot 6, 0x0072E250
    void ForScript_SetLoadHint(LocString *hint); // 0x00652730: SETLOADHINT 0x00660EE0 passes a LocString
                                                 // (LocString::LocString(unsigned) 0x004D1C70) on scene
                                                 // 0xE (ShowLoading 0x00610840)
    GUILoading(const GUILoading &other);         // 0x00728690
    GUILoading();                                // 0x007289F0

    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        loadingText; // +0xC0
};
} // namespace GUI
