namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector() throw();
    int pad[3];
};
}
namespace ECBase { template<class T> class ECDynArray {}; }
class PRCDownloadingContent;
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
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<unsigned int>, public N {
public:
    Attribute(const Attribute& other);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x004AF620
template<>
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : std::vector<unsigned int>(*(const std::vector<unsigned int>*)((const char*)&other + 0xc)), ObserverNotification()
{}

