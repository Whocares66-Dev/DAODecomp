// Candidate for 0x007F85C0 FilteredGroupedItemView::GetEntry.

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase {
template <class K> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual ~Attribute();
    int pad[14];
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification> SmartObjectAttribute;

class SmartObject : public Messages::MessageObserver, public SmartObjectAttribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    void* _Myproxy;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    static T s_default;
    __forceinline unsigned size() const {
        return _Myfirst == 0 ? 0 : _Mylast - _Myfirst;
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return _Myfirst[i];
    }
    __forceinline T& At(unsigned i) {
        if (i < size()) {
            return (*this)[i];
        }
        return s_default;
    }
};
}

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    class Entry : public SmartData::SmartObject {
    public:
        int pad[(0x88 - 0x58) / 4];
    };

    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~FilteredGroupedItemView();

    SmartData::SmartObjectAttribute* GetEntry(unsigned int index);

    unsigned int unk58;
    unsigned int unk5C;
    std::vector<Entry> entries;
    unsigned int unk70;
};

// FUNCTION: 0x007F85C0
SmartData::SmartObjectAttribute* FilteredGroupedItemView::GetEntry(unsigned int index)
{
    return &entries.At(index);
}
