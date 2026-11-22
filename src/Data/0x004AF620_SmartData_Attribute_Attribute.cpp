#include "Messages/Observable.h"
// IAttribute does not use hash_map; keep its unused STL include from conflicting
// with Observable's vector declaration.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
namespace ECBase { template<class T> class ECDynArray {}; }
class PRCDownloadingContent;
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() : Messages::Observable(InitializeObservers(this)) {}
private:
    static __forceinline const Messages::Observable& InitializeObservers(Messages::Observable* observable) {
        observable->observers = 0;
        return *observable;
    }
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<unsigned int>, public N {
public:
    Attribute(const Attribute& other);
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
// FUNCTION: 0x004AF620
template<>
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : std::vector<unsigned int>(*(const std::vector<unsigned int>*)((const char*)&other + 0xc)), ObserverNotification()
{}



