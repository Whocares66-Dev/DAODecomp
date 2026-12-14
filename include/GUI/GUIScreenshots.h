#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <stddef.h>

class DeleteScreenshotsMessage;
class SelectNoneAllScreenshotsMessage;
class UploadScreenshotsMessage;
namespace GUI
{
class GUIScreenshots : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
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

    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> >,
                         SmartData::IndexedMemberLookup>
        screenshots; // +0xC0
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> >,
                         SmartData::IndexedMemberLookup>
        descriptions; // +0xDC
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >,
                         SmartData::IndexedMemberLookup>
        selected; // +0xF8
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >,
                         SmartData::IndexedMemberLookup>
        online; // +0x114
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >,
                         SmartData::IndexedMemberLookup>
        descriptionChanged; // +0x130
    bool selectAllNext;     // +0x14C

    bool HandleMessage(const ::DeleteScreenshotsMessage &message);
    bool HandleMessage(const ::SelectNoneAllScreenshotsMessage &message);
    bool HandleMessage(const ::UploadScreenshotsMessage &message);
};
} // namespace GUI
