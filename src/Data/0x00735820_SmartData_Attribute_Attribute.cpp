namespace Messages { class Observable { public: Observable() : observers(0) {} virtual ~Observable(); int observers; }; }
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class ObserverNotification : public Messages::Observable { public: virtual ~ObserverNotification(); };
template<class T> class Storage { public: Storage(const T& v) : value(v) {} T value; };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage<T>, public ObserverNotification {
public:
    Attribute(const T& value);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x00735820
template<>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const unsigned char& value) : Storage<unsigned char>(value) {}

