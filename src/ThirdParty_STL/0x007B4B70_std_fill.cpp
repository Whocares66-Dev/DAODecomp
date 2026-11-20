#include <algorithm>
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void FindMember();
    int unk4, unk8, unkC;
    Attribute& operator=(const Attribute& other) {
        unkC = *(const int*)(&other ? (const char*)&other + 12 : 0);
        unk8 = *(const int*)((&other ? (const char*)&other + 4 : 0) + 4);
        return *this;
    }
};
}
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x007B4B70 std::_Fill
template void std::_Fill(Attr*, Attr*, const Attr&);
