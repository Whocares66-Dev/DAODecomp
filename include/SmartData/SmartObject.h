#pragma once
#include "NoWinClassMacros.h"
#include "Messages/MessageObserver.h"
#include "SmartData/Attribute.h"
namespace SmartData
{
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    static Messages::ClassInfo *StaticClassInfo()
    {
        static Messages::ClassInfo s_classInfo = {-1, 0};
        static Messages::ClassInfoLink link(&s_classInfo, Messages::MessageObserver::StaticClassInfo());
        return &s_classInfo;
    }
    SmartObject();
    SmartObject(const SmartObject &other); // 0x005C5D60, out of line: Clone
                                           // 0x004A9C80 calls it with *this
    void operator=(const SmartObject &other);
    virtual Messages::ClassInfo *GetClassInfo();
    virtual SmartObject *Clone();
    virtual void RegisterClass()
    {
        if (StaticClassInfo()->id == -1)
        {
            Messages::MessageObserver::RegisterClass();
        }
    }
    virtual ~SmartObject();
    virtual void *GetOwner();
};
} // namespace SmartData
