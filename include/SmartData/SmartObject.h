#pragma once
#include "NoWinClassMacros.h"
#include "Messages/MessageObserver.h"
#include "SmartData/Attribute.h"
namespace SmartData {
// The observer's link to the receiver: the root of every StaticClassInfo()
// chain (guard at 0x00C1D1B4). The two roots declare no StaticClassInfo
// themselves: sources test for its absence in them.
inline Messages::ClassInfo *MessageObserverClassInfo() {
  static Messages::ClassInfoLink link(&Messages::MessageObserver::s_classInfo,
                                      &Messages::MessageReceiver::s_classInfo);
  return &Messages::MessageObserver::s_classInfo;
}
class SmartObject
    : public Messages::MessageObserver,
      public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                         ECBase::ECHashParams<unsigned int> >,
                       NamedMemberLookup, InternalStorage,
                       ObserverNotification> {
public:
  DAO_DECLARE_CLASS_INFO(MessageObserverClassInfo())
  SmartObject();
  SmartObject(const SmartObject &other); // 0x005C5D60, out of line: Clone
                                         // 0x004A9C80 calls it with *this
  virtual Messages::ClassInfo *GetClassInfo();
  virtual SmartObject *Clone();
  virtual int RegisterClass();
  virtual ~SmartObject();
  virtual void *GetOwner();
};
} // namespace SmartData
