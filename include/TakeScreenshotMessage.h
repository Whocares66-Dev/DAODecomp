#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class TakeScreenshotMessage : public Messages::GameMessage
{
  public:
    TakeScreenshotMessage();                              // 0x00650CE0
    TakeScreenshotMessage(const TakeScreenshotMessage &); // 0x00650E50
    virtual Messages::ClassInfo *GetType() const;                              // 0x00650D60
    virtual Messages::Message *Clone();                                // 0x00658C50
    virtual void InitType();                              // 0x00650DA0
    virtual void vf0C();
    virtual ~TakeScreenshotMessage(); // 0x00650EF0
    virtual void Read(Messages::DataStream *);        // 0x00650E00
    virtual ECBase::ECString *GetName();          // 0x00658EB0
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::Message *Create(); // 0x00779470
    bool hideInterface;
    ECBase::ECString title, description, screenshotType, storyEventIdText;
};
