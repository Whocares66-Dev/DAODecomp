#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase { template<class T> struct ECDynArray {}; }
namespace std {

template<class K, class V> struct map {
    struct node { node* left; node* parent; node* right; char pad[0x2d]; char isnil; };
    int unk0; node* head; int size; int unkC;
    static node* _Buynode();
    __forceinline map() { head = _Buynode(); head->isnil = 1; head->parent = head; head->left = head; head->right = head; size = 0; }
    ~map();
};
}
struct DescriptorText : ECBase::ECString {
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};
class LocString {
public:
    bool resolved; int unk4; DescriptorText text; bool unk24, unk25, unk26;
    LocString(); __forceinline ~LocString() {}
    LocString& operator=(const LocString& value) {
        resolved = value.resolved;
        unk4 = value.unk4;
        text.FUN_004C2AB0(value.text);
        unk24 = value.unk24;
        unk25 = value.unk25;
        unk26 = value.unk26;
        return *this;
    }
};
class MapWithDescriptor : public std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > {
public:
    LocString descriptor;
    MapWithDescriptor(LocString value);
};
// FUNCTION: 0x00411280
MapWithDescriptor::MapWithDescriptor(LocString value) { descriptor = value; }
