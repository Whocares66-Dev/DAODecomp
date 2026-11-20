namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector();
    int pad[4];
};
}
namespace GUI { class AppearanceSliderGroup; }
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
} 
namespace Messages {
class Observable {
public:
    Observable() : observers(0) {}
    virtual ~Observable();
    int observers;
};
}
namespace SmartData {
class ObserverNotification : public Messages::Observable {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class Storage {
public:
    Storage(const std::vector<unsigned int>& other) : vec(other) {}
    std::vector<unsigned int> vec;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(const Attribute& other);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x007398D0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : Storage(other.vec) {}


