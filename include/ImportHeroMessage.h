#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class ImportHeroMessage : public Messages::GameMessage
{
  public:
    ImportHeroMessage() : heroIndex(0), saveIndex(0)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::Message *Create();
    int heroIndex;
    unsigned int saveIndex;
};
