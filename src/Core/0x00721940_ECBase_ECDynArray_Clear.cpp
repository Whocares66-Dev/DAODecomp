#include <vector>

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    int observers;
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};

class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};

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
    virtual void FindMember();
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

