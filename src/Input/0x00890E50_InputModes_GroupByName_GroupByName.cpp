#include <windows.h>

class InputModeGroup {
public:
    InputModeGroup();
    InputModeGroup(const InputModeGroup& o);
    InputModeGroup& operator=(const InputModeGroup& o);
    ~InputModeGroup();
    int pad0[0x22];
};

namespace std {
    class wstring {
    public:
        wstring();
        ~wstring();
        int pad[7];
    };
    struct TreeNode {
        TreeNode* left;
        TreeNode* parent;
        TreeNode* right;
        int pad[0x2c - 3];
        char pad1;
        char isNil;
    };
    template<class K, class V> struct map {
        TreeNode* head;
        int size;
        map() {
            head = _Buyheadnode();
            head->isNil = 1;
            head->parent = head;
            head->left = head;
            head->right = head;
            size = 0;
        }
        ~map();
        static TreeNode* _Buyheadnode();
    };
}

namespace InputModes {
class GroupByName {
public:
    GroupByName(InputModeGroup g);
    ~GroupByName();
    int pad0;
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
