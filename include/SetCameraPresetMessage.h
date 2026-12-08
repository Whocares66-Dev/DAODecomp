#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class SetCameraPresetMessage : public Messages::Message
{
  public:
    SetCameraPresetMessage() : Messages::Message()
    {
        cameraPreset = 0;
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    int cameraPreset;
};
