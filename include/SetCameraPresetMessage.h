#pragma once
#include "Messages/Message.h"
class SetCameraPresetMessage : public Messages::Message
{
  public:
    SetCameraPresetMessage() : Messages::Message()
    {
        cameraPreset = 0;
    }
    static void *Create();
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    int cameraPreset;
};
