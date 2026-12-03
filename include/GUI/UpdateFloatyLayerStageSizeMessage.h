#pragma once
#include "Messages/Message.h"
namespace GUI
{
class UpdateFloatyLayerStageSizeMessage : public Messages::Message
{
  public:
    UpdateFloatyLayerStageSizeMessage() : width(0), height(0)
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
    int width;
    int height;
};
} // namespace GUI
