#pragma once
#include "Messages/Message.h"
using Messages::ClassInfo;

namespace GUI
{
class ShowInventoryGUIMessage : public Messages::Message
{
  public:
    ShowInventoryGUIMessage()
    {
        unk4 = false;
        unk8 = 0;
        unkC = false;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *ar);
    virtual void *GetName();
    bool unk4;
    int unk8;
    bool unkC;
    static ClassInfo s_classInfo;
};
} // namespace GUI
