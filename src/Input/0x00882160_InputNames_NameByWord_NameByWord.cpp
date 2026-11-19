namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    void operator=(const wstring& s);
};
template<class K, class V> struct _Tree {
    static void* __cdecl _Buyheadnode();
};
}

struct TreeHeadNode {
    TreeHeadNode* f0;
    TreeHeadNode* f4;
    TreeHeadNode* f8;
    char pad[0x21];
    unsigned char isNil;
};

namespace InputNames {
class NameByWordTree {
public:
    NameByWordTree() {
        head = std::_Tree<int, int>::_Buyheadnode();
        ((TreeHeadNode*)head)->isNil = 1;
        ((TreeHeadNode*)head)->f4 = (TreeHeadNode*)head;
        ((TreeHeadNode*)head)->f0 = (TreeHeadNode*)head;
        ((TreeHeadNode*)head)->f8 = (TreeHeadNode*)head;
        unk8 = 0;
        unkC = 0;
    }
    ~NameByWordTree();
    int pad0;
    void* head;
    int unk8;
    int unkC;
};

class NameByWord {
public:
    NameByWord(std::wstring name);
    NameByWordTree tree;
    std::wstring text;
};
}

// FUNCTION: 0x00882160
InputNames::NameByWord::NameByWord(std::wstring name)
{
    text.operator=(name);
}
