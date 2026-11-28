#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
class TakeScreenshotMessage : public Messages::GameMessage
{
  public:
    TakeScreenshotMessage();                              // 0x00650CE0
    TakeScreenshotMessage(const TakeScreenshotMessage &); // 0x00650E50
    virtual void *GetType();                              // 0x00650D60
    virtual void *Clone();                                // 0x00658C50
    virtual void InitType();                              // 0x00650DA0
    virtual void vf0C();
    virtual ~TakeScreenshotMessage(); // 0x00650EF0
    virtual void Read(void *);        // 0x00650E00
    virtual void *GetName();          // 0x00658EB0
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create(); // 0x00779470
    bool hideInterface;
    ECBase::ECString title, description, screenshotType, storyEventIdText;
};
