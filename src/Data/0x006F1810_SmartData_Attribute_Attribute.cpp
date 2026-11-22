// Keep the library vector used internally by hash_map distinct from the
// engine's verified vector declaration in Observable.h.
#define vector LibraryVector
#include "SmartData/IAttribute.h"
#undef vector
#include "Messages/Observable.h"

class ConversationLine;
namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(void* other);
    ~ECDynArray() throw();
    int pad[3];
};
}
namespace SmartData {
class NotificationObservable : public Messages::Observable {
public:
    NotificationObservable() { observers = 0; }
};
class ObserverNotification : public NotificationObservable {
public:
};

class Storage {
public:
    Storage(void* v) : vec(v) {}
    ECBase::ECDynArray<ConversationLine*> vec;
};

class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* value);
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
};
}

// FUNCTION: 0x006F1810
SmartData::Attribute::Attribute(void* value) : Storage(value)
{
}
