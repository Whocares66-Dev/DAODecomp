#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class __declspec(novtable) IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
class InitializedObservable : public Messages::Observable { public: InitializedObservable() { observers = 0; } };
class ObserverNotification : public InitializedObservable { public: ObserverNotification(double v) : value(v) {} volatile float value; };
class Storage {
public:
    Storage(float* v) : value(*v) {}
    float value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(float* value);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x005DDB90
template<>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(float* value) : ObserverNotification(*value) {}

