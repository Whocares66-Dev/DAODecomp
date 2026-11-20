namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector();
    int pad[4];
};
}
namespace GUI { class TournamentScoreboardEntry; }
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
    Observable() : unk04(0) {}
    virtual ~Observable();
    int unk04;
};
}
namespace SmartData {
class ObserverNotification : public Messages::Observable {};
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
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x0072BFF0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : Storage(*(const std::vector<unsigned int>*)((const char*)&other + 12)), ObserverNotification() {}


