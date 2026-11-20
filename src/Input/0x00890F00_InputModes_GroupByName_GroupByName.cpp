#include <windows.h>
class InputModeGroup { public: ~InputModeGroup(); int pad0[0x22]; };
namespace std {
struct wstring { int pad[7]; ~wstring(); };
struct TreeNode { TreeNode* left; TreeNode* parent; TreeNode* right; };
template<class K, class V> struct map {
    int pad0;
    TreeNode* head;
    int size;
    struct iterator { map* tree; TreeNode* node; };
    iterator erase(iterator first, iterator last);
    ~map() {
        iterator first = { this, head->left };
        iterator last = { this, head };
        erase(first, last);
        ::operator delete(head);
        head = 0;
        size = 0;
    }
};
}
namespace InputModes {
class GroupByName {
public:
    std::map<std::wstring, InputModeGroup> tree;
    std::wstring name;
    InputModeGroup group;
    ~GroupByName();
};
}
// FUNCTION: 0x00890F00
InputModes::GroupByName::~GroupByName() {}
