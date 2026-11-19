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
    virtual void AddObserver();
    int observers;
};
}
namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
};

class Storage {
public:
    Storage(void* v) : vec(v) {}
    std::ECDynArray<unsigned int> vec;
};

class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* value);
    virtual void FindMember();
    virtual ~Attribute();
};
}

// FUNCTION: 0x00635080
SmartData::Attribute::Attribute(void* value) : Storage(value)
{
}
