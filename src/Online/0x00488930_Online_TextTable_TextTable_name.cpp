#include "ECBase/ECString.h"
namespace std {


struct Node {
    Node* left;
    Node* parent;
    Node* right;
    char pad[0x21];
    char isnil;
};

template <class K, class V>
struct _Tree {
    static Node* __cdecl _Buynode();
};

template <class K, class V>
struct map {
    int unk0;
    Node* head;
    unsigned int size;
    map() {
        head = _Tree<K, V>::_Buynode();
        head->isnil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~map();
};
}

namespace Online {
class TextTable {
public:
    std::map<unsigned int, ECBase::ECString> entries;
    unsigned int unk0C;
    ECBase::ECString text;
    TextTable(ECBase::ECString s);
};
}

// FUNCTION: 0x00488930
Online::TextTable::TextTable(ECBase::ECString s)
{
    text = s;
}

