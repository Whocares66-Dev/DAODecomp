#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Observable's legacy vector declaration is separate from VC8's hash-map vector.
#define vector ObserverVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector

namespace std {
template <class T>
class ECDynArray {
public:
    ECDynArray(void* other);
    ~ECDynArray() throw();
    int pad[3];
};
}

namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() : Messages::Observable(InitializeObservers(this)) {}
private:
    static __forceinline const Messages::Observable& InitializeObservers(Messages::Observable* value) {
        value->observers = 0;
        return *value;
    }
};

class Storage {
public:
    Storage(void* v) : vec(v) {}
    std::ECDynArray<unsigned int> vec;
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

// FUNCTION: 0x007C7230
SmartData::Attribute::Attribute(void* value) : Storage(value)
{
}







