#include "SmartData/IAttribute.h"
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    ObserverNotification(int) {}
    virtual ~ObserverNotification();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const T& value);
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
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
    int unk08;
    T value;
private:
    __forceinline int Initialize(const T& initialValue) {
        value = initialValue;
        unk08 = 0;
        return 0;
    }
};
}

// FUNCTION: 0x006EAFE0
template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const unsigned short& initialValue)
    : ObserverNotification(Initialize(initialValue))
{
}

