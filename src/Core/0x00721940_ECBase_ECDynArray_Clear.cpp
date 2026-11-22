#include <vector>
// Isolate the legacy container declarations supplied by Observable.
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#include "SmartData/IAttribute.h"

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};

class ObserverNotification : public Messages::Observable {
public:
    virtual ~ObserverNotification();
};

template<class T> class Storage {
public:
    Storage(const T& initial) : value(initial) {}
    T value;
};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage<T>, public ObserverNotification {
public:
    Attribute(const T& value = T());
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
    virtual ~Attribute();
};
}

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;

namespace std {
template<> void vector<AttrBool>::resize(size_type count, AttrBool value);
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    typedef typename std::vector<T>::iterator iterator;
    iterator erase(iterator first, iterator last);
    void Clear(bool freeStorage);
};
}

// FUNCTION: 0x00721940
template<> void ECBase::ECDynArray<AttrBool>::Clear(bool freeStorage)
{
    if (freeStorage) {
        erase(begin(), end());
        std::vector<AttrBool>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}

