#pragma once
#include "ECBase/ECString.h"
struct ClassInfo { int id; ClassInfo* parent; };
namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
class StopMovieMessage : public Messages::Message {
public:
    StopMovieMessage(const ECBase::ECString& source);
    StopMovieMessage(const StopMovieMessage& source);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();

    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    ECBase::ECString text;
};
