#define _HASH_MAP_
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
namespace GUI { class TournamentScoreboardEntry; }
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class InitializedObservable : public Messages::Observable {
public:
    InitializedObservable() { observers = 0; }
};
class ObserverNotification : public InitializedObservable {};
template<class T> class IndexedPointerMemberLookup {};
class InternalStorage {};
class Storage {
public:
    Storage(const std::vector<unsigned int>& other) : vec(other) {}
    std::vector<unsigned int> vec;
};
template<class T, template<class> class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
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
// FUNCTION: 0x0072BFF0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : Storage(*(const std::vector<unsigned int>*)((const char*)&other + 12)), ObserverNotification() {}




