#pragma once
#include "Messages/Message.h"

namespace GUI
{
class ShowCharGenGUIMessage : public Messages::Message
{
  public:
    virtual void *GetType(); // override slot 0, matched, 0x00608A90
    virtual void *Clone();   // override slot 1, matched, 0x00608AC0
    virtual void InitType(); // override slot 2, matched, 0x00608B30
    virtual void *GetName(); // new slot 6, matched, 0x00608B50
    ShowCharGenGUIMessage() : mode(0)
    {
    }
    virtual void Read(void *stream);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    int mode; // +0x4 own, 2 files
};
} // namespace GUI
