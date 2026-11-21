#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute { int data[4]; };
}
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: void RemoveAt(unsigned int index); }; }
// FUNCTION: 0x00755EB0
template<> void ECBase::ECDynArray<Attr>::RemoveAt(unsigned int index) {
 if (index < size()) erase(begin()+index, begin()+index+1);
}
