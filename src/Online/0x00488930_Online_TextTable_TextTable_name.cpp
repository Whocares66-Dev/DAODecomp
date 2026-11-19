namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};

struct Node {
    Node* left;
    Node* parent;
    Node* right;
    char pad[0x21];
    char isnil;
};

template <class K, class V>
struct _Tree {
    static Node* __cdecl _Buyheadnode();
};

template <class K, class V>
struct map {
    int unk0;
    Node* head;
    unsigned int size;
    map() {
        head = _Tree<K, V>::_Buyheadnode();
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
    std::map<unsigned int, std::wstring> entries;
    unsigned int unk0C;
    std::wstring text;
    TextTable(std::wstring s);
};
}

// FUNCTION: 0x00488930
Online::TextTable::TextTable(std::wstring s)
{
    text = s;
}
