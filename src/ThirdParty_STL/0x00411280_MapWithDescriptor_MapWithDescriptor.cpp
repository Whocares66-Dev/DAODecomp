namespace ECBase { struct ECString {}; template<class T> struct ECDynArray {}; }
namespace std {
struct wstring { int pad[7]; ~wstring(); wstring& operator=(const wstring&); };
template<class K, class V> struct map {
    struct node { node* left; node* parent; node* right; char pad[0x2d]; char isnil; };
    int unk0; node* head; int size; int unkC;
    static node* _Buyheadnode();
    map() { head = _Buyheadnode(); head->isnil = 1; head->parent = head; head->left = head; head->right = head; size = 0; }
    ~map();
};
}
class LocString {
public:
    bool resolved; int unk4; std::wstring text; bool unk24, unk25, unk26;
    LocString(); ~LocString() {}
};
class MapWithDescriptor : public std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > {
public:
    LocString descriptor;
    MapWithDescriptor(LocString value);
};
// FUNCTION: 0x00411280
MapWithDescriptor::MapWithDescriptor(LocString value) { descriptor = value; }
