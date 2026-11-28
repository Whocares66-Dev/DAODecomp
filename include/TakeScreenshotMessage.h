#pragma once
#include "Messages/GameMessage.h"
#include <xstring>
#include "GUI/RunConsoleCommandMessage.h"
class TakeScreenshotMessage : public Messages::GameMessage
{
  public:
    TakeScreenshotMessage();
    TakeScreenshotMessage(const TakeScreenshotMessage &);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~TakeScreenshotMessage();
    virtual void Read(void *);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    bool hideInterface;
    std::wstring title, description, screenshotType, storyEventIdText;
};
