#include <algorithm>

class AddInItem {
public:
    char pad[0x1d0];
    AddInItem(const AddInItem& other);
    AddInItem& operator=(const AddInItem& other);
    ~AddInItem();
};

// FUNCTION: 0x0049D630 std::iter_swap<AddInItem*,AddInItem*>
namespace std {
template<> void iter_swap<AddInItem*, AddInItem*>(AddInItem* a, AddInItem* b)
{
    AddInItem tmp(*a);
    *a = *b;
    *b = tmp;
}
}
