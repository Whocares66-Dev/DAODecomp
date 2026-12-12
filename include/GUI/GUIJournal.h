#pragma once
#include "NoWinClassMacros.h"
// GUIJournal occupies 0x280 bytes. The constructor registers its 13 attributes by name.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"

namespace GUI
{
class GUIJournal : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x00708080
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x00708360
    virtual void RegisterClass()             // override slot 2, 0x007080B0
    {
        if (StaticClassInfo()->id == -1)
        {
            if (GUIScene::StaticClassInfo()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUIJournal(); // override slot 4, 0x007083D0 (body 0x00707F10)
    virtual void OnShow(); // override slot 5, 0x00708280
    virtual void Close();  // override slot 6, 0x00707CB0
    // Secondary deleting destructor slots adjust this by 8, 28 and 32 bytes
    // at 0x00708050, 0x00708060 and 0x00708070 respectively.
    GUIJournal(const GUIJournal &other);                           // 0x007080F0
    GUIJournal();                                                  // 0x007083F0
    void GoToCodex(const ECBase::ECString &codex);                 // 0x00707E30
    void GoToJournalPRCTab(const ECBase::ECString &contentId);     // 0x00707EA0
    void GoToQuest(const ECBase::ECString &quest, bool completed); // 0x00707DB0

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        notificationQuest; // +0xC0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        notificationQuestGroup; // +0xE8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        notificationQuestIsCompleted; // +0x110
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        notificationCodex; // +0x120
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        notificationCodexGroup; // +0x148
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        lastSelectedQuest; // +0x170
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        lastSelectedQuestGroup; // +0x198
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        lastSelectedCompletedQuest; // +0x1C0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        lastSelectedCompletedQuestGroup; // +0x1E8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        lastSelectedCodex; // +0x210
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        lastSelectedCodexGroup; // +0x238
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        notificationOpenPRCTab; // +0x248
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        notificationContentID; // +0x258
};
} // namespace GUI
