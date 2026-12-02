// The original translation unit of the object 0x006209D0..0x00620F30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RetrieveAchievementListMessage.h"
#include "ECBase/ECString.h"

#include "RetrieveAchievementInfoMessage.h"

#include "ClearAchievementStatusMessage.h"

#include "RetrieveScreenshotListMessage.h"

#include "SelectScreenshotMessage.h"

class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9(void *p);
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void *p);
};

#include "UploadSelectedScreenshotsMessage.h"

#include "DeleteSelectedScreenshotsMessage.h"

#include "UnselectAllScreenshotsMessage.h"

#include "ScreenshotInfoChangedMessage.h"

#include "GUICanDeleteSSMessage.h"

#include "FilterScreenshotListMessage.h"

#include "LoadScreenshotInfoMessage.h"

// From src/Messaging/0x006209D0_RetrieveAchievementListMessage_Create.cpp
// FUNCTION: 0x006209D0
Messages::Message *RetrieveAchievementListMessage::Create()
{
    return new RetrieveAchievementListMessage();
}

// From src/Messaging/0x00620A30_RetrieveAchievementInfoMessage_Create.cpp
// FUNCTION: 0x00620A30
void *RetrieveAchievementInfoMessage::Create()
{
    return new RetrieveAchievementInfoMessage();
}

// From src/Messaging/0x00620AB0_ClearAchievementStatusMessage_Create.cpp
// FUNCTION: 0x00620AB0
void *ClearAchievementStatusMessage::Create()
{
    return new ClearAchievementStatusMessage();
}

// From src/Messaging/0x00620B30_RetrieveScreenshotListMessage_Create.cpp
// FUNCTION: 0x00620B30
void *RetrieveScreenshotListMessage::Create()
{
    return new RetrieveScreenshotListMessage();
}

// From src/Messaging/0x00620B90_SelectScreenshotMessage_Create.cpp
// FUNCTION: 0x00620B90
void *SelectScreenshotMessage::Create()
{
    return new SelectScreenshotMessage();
}

// From src/Messaging/0x00620C10_UploadSelectedScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620C10
Messages::Message *UploadSelectedScreenshotsMessage::Create()
{
    return new UploadSelectedScreenshotsMessage();
}

// From src/Messaging/0x00620C70_DeleteSelectedScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620C70
void *DeleteSelectedScreenshotsMessage::Create()
{
    return new DeleteSelectedScreenshotsMessage();
}

// From src/Messaging/0x00620CD0_UnselectAllScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620CD0
Messages::Message *UnselectAllScreenshotsMessage::Create()
{
    return new UnselectAllScreenshotsMessage();
}

// From src/Messaging/0x00620D30_ScreenshotInfoChangedMessage_Create.cpp
// FUNCTION: 0x00620D30
void *ScreenshotInfoChangedMessage::Create()
{
    return new ScreenshotInfoChangedMessage();
}

// From src/Messaging/0x00620DB0_GUICanDeleteSSMessage_Create.cpp
// FUNCTION: 0x00620DB0
void *GUICanDeleteSSMessage::Create()
{
    return new GUICanDeleteSSMessage();
}

// From src/Messaging/0x00620E30_FilterScreenshotListMessage_Create.cpp
// FUNCTION: 0x00620E30
void *FilterScreenshotListMessage::Create()
{
    return new FilterScreenshotListMessage();
}

// From src/Messaging/0x00620EB0_LoadScreenshotInfoMessage_Create.cpp
// FUNCTION: 0x00620EB0
void *LoadScreenshotInfoMessage::Create()
{
    return new LoadScreenshotInfoMessage();
}
