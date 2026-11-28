#pragma once
#include "Messages/Message.h"

namespace GUI
{
class HideCharGenGUIMessage : public Messages::Message
{
  public:
    HideCharGenGUIMessage() : Messages::Message()
    {
    }
    HideCharGenGUIMessage(const HideCharGenGUIMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static HideCharGenGUIMessage *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
