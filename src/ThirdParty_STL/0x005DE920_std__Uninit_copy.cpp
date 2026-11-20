#include <memory>
#include <new>
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public: int data[4]; Attribute(void* other) throw();
};
}
namespace std {
template<class T> T* _Uninit_copy(T* first, T* last, T* dest) {
    if (first != last) {
        do {
            if (dest != 0) new (dest) T(first);
            first = (T*)((char*)first + 0x10);
            dest = (T*)((char*)dest + 0x10);
        } while (first != last);
    }
    return dest;
}
}
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Elem;
// FUNCTION: 0x005DE920 std::_Uninit_copy<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template Elem* std::_Uninit_copy(Elem*, Elem*, Elem*);
