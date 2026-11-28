#pragma once
#include "Messages/Message.h"
namespace GUI
{
class UpdateFloatyLayerStageSizeMessage : public Messages::Message
{
  public:
    UpdateFloatyLayerStageSizeMessage() : unk4(0), unk8(0)
    {
    }
    static UpdateFloatyLayerStageSizeMessage *Create();
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *ar);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
    int unk8;
};
} // namespace GUI
