// This is the game's Map wrapper, not the standard map constructor:
// it constructs the tree, default key and value, then assigns a by-value default.
namespace std {
struct wstring {
    int data[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring&);
};
template<class K,class V> struct _Tmap_traits { typedef K key_type; typedef V mapped_type; };
template<class Traits> struct _Tree {
    struct _Node {
        _Node *left, *parent, *right;
        typename Traits::key_type key;
        typename Traits::mapped_type value;
        char color, isNil;
    };
    static _Node* _Buynode();
    int unk0;
    _Node* head;
    unsigned size;
    _Tree() {
        head = _Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~_Tree();
};
template<class K,class V> struct map : _Tree<_Tmap_traits<K,V> > {};
}
namespace ECBase {
class ECString;
template<class T> struct ECDynArray {
    int data[4];
    ECDynArray& operator=(const ECDynArray&);
    ~ECDynArray();
};
}
namespace EC { namespace Cutscene { namespace Actor {
struct FollowerAniHackEntry {
    std::wstring name;
    ECBase::ECDynArray<ECBase::ECString> list0, list1;
    FollowerAniHackEntry();
    ~FollowerAniHackEntry();
};
} } }
template<class K, class V> struct Map {
    std::map<K,V> tree;
    K defaultKey;
    V defaultValue;
    Map(V value);
};
// FUNCTION: 0x007E0DD0 Map::Map
template<class K, class V> Map<K,V>::Map(V value) {
    defaultValue = value;
}
template struct Map<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry>;

