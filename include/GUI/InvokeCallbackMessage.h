#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class InvokeCallbackMessage : public Messages::GameMessage
{
  public:
    InvokeCallbackMessage();
    InvokeCallbackMessage(const InvokeCallbackMessage &other);
    InvokeCallbackMessage(const ECBase::ECString &movie, const ECBase::ECString &function,
                          const ECBase::ECString &argument);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~InvokeCallbackMessage();
    virtual void Read(Messages::DataStream *ar);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString movieName;
    ECBase::ECString functionName;
    ECBase::ECString argument;
};
} // namespace GUI
