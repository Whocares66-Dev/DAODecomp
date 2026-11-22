// Observable supplies the vector declaration used by these verified headers.
#define _VECTOR_
#define _HASH_MAP_
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class InitializedObservable : public Messages::Observable { public: InitializedObservable() { observers = 0; } };
class ObserverNotification : public InitializedObservable { public: virtual ~ObserverNotification(); };
template<class T> class Storage { public: Storage(const T& v) : value(v) {} T value; };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage<T>, public ObserverNotification {
public:
    Attribute(const T& value);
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
    virtual void vf48();
};
}
// FUNCTION: 0x00478190
template<>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const bool& value) : Storage<bool>(value) {}
