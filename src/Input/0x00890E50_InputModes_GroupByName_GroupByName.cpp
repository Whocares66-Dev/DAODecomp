#include <windows.h>
#include "InputModeGroup.h"  // verified class header (tools/adopt.py)

namespace std {
// This map's node stores the full key and group before its sentinel flags.
template<> class map<wstring, InputModeGroup> {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        wstring key;
        InputModeGroup value;
        unsigned char color;
        unsigned char isNil;
    };
    int allocator;
    Node* head;
    unsigned size;
    map() {
        head = _Buyheadnode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~map();
    static Node* _Buyheadnode();
};
}
namespace InputModes {
class GroupByName {
public:
    GroupByName(InputModeGroup g);
    ~GroupByName();
    std::map<std::wstring, InputModeGroup> tree;
    std::wstring name;
    InputModeGroup group;
};
}

// FUNCTION: 0x00890E50
InputModes::GroupByName::GroupByName(InputModeGroup g)
{
    group = g;
}
