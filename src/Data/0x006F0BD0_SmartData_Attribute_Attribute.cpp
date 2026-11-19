namespace Messages {
class Observable {
public:
    virtual ~Observable();
    int pad[1];
};
}

namespace std {
template <class T>
class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace AbilityInstance_ns {}
class AbilityInstance;

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class PointerMemberLookup {};
class IndexedMemberLookup {};

class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute() {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification>>, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

// FUNCTION: 0x006F0BD0
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
