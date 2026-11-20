namespace std { class wstring { public: wstring(const wstring&); ~wstring(); int pad[7]; }; }
namespace ECBase { class ECString {}; }
namespace SmartData {
class NoMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification(); };
template<class T, class L, class S, class N> class Attribute;
class InternalStorage { public: InternalStorage(const Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>&); };
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public InternalStorage, public ObserverNotification {
public:
    int unk08;
    int value[7];
    Attribute(const Attribute&);
    virtual void FindMember();
    virtual ~Attribute();
};
inline InternalStorage::InternalStorage(const Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>& src) {
    ((std::wstring*)((char*)this + 4))->std::wstring::wstring(*(const std::wstring*)src.value);
    *(int*)this = 0;
}
}
// FUNCTION: 0x0048D190
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& src) : InternalStorage(src) {}
