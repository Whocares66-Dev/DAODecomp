#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIScreenshots. Drafted by tools/gen_headers.py from the matched files;
// offsets checked below.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
class BoolListAttr;
class SelectNoneAllScreenshotsMessage;
class StrList;
class UploadScreenshotsMessage;
namespace Messages
{
class ClassInfo;
}
class DeleteScreenshotsMessage;
class SelectNoneAllScreenshotsMessage;
class UploadScreenshotsMessage;
namespace SmartData
{
class RefreshHolder;
}

namespace GUI
{
class GUIScreenshots : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00721700
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00721BC0
    virtual void RegisterClass();                // override slot 2, 0x00721730
    virtual void RegisterMessageHandlers();      // override slot 3, 0x007215E0
    virtual ~GUIScreenshots();                   // override slot 4, 0x00721810
    virtual void OnShow();                       // override slot 5, 0x00720790
    virtual void Close();                        // override slot 6, 0x007220F0
    virtual void RefreshData();                  // override slot 20 of the table at +28, 0x00721C30
    void ClearLists();                           // 0x00721B10
    void SaveChangedDescriptions();              // 0x00720CD0
    GUIScreenshots();                            // 0x007223C0
    GUIScreenshots(const GUIScreenshots &other); // 0x00721A20
    bool HandleMessage_SelectNoneAllScreenshotsMessage(const ::SelectNoneAllScreenshotsMessage &message); // 0x007213B0
    bool HandleMessage_UploadScreenshotsMessage(const ::UploadScreenshotsMessage &message);               // 0x007210E0
    void RegisterHandler_DeleteScreenshotsMessage();                                                      // 0x007214E0
    void RegisterHandler_SelectNoneAllScreenshotsMessage();                                               // 0x00721460
    void RegisterHandler_UploadScreenshotsMessage();                                                      // 0x00721560

    SmartData::Attribute<
        ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                SmartData::ObserverNotification> >,
        SmartData::IndexedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        listA; // +0xC0
    SmartData::Attribute<
        ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                SmartData::ObserverNotification> >,
        SmartData::IndexedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        listB; // +0xDC
    SmartData::Attribute<
        ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                SmartData::ObserverNotification> >,
        SmartData::IndexedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        listC; // +0xF8
    SmartData::Attribute<
        ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                SmartData::ObserverNotification> >,
        SmartData::IndexedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        listD; // +0x114
    SmartData::Attribute<
        ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                SmartData::ObserverNotification> >,
        SmartData::IndexedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        listE;    // +0x130
    bool flag14C; // +0x14C

    bool HandleMessage_DeleteScreenshotsMessage(const ::DeleteScreenshotsMessage &message); // 0x00720F50

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::DeleteScreenshotsMessage &message);
    bool HandleMessage(const ::SelectNoneAllScreenshotsMessage &message);
    bool HandleMessage(const ::UploadScreenshotsMessage &message);
};
} // namespace GUI
typedef char GUI__GUIScreenshots_off_listA[offsetof(GUI::GUIScreenshots, listA) == 0xC0 ? 1 : -1];
typedef char GUI__GUIScreenshots_off_listB[offsetof(GUI::GUIScreenshots, listB) == 0xDC ? 1 : -1];
typedef char GUI__GUIScreenshots_off_listC[offsetof(GUI::GUIScreenshots, listC) == 0xF8 ? 1 : -1];
typedef char GUI__GUIScreenshots_off_listD[offsetof(GUI::GUIScreenshots, listD) == 0x114 ? 1 : -1];
typedef char GUI__GUIScreenshots_off_listE[offsetof(GUI::GUIScreenshots, listE) == 0x130 ? 1 : -1];
typedef char GUI__GUIScreenshots_off_flag14C[offsetof(GUI::GUIScreenshots, flag14C) == 0x14C ? 1 : -1];
typedef char GUIScreenshots_size_check[sizeof(GUI::GUIScreenshots) == 0x150 ? 1 : -1];
