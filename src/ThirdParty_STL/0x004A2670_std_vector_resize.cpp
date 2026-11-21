#include <vector>
struct AddInItem {
    char data[0x1d0];
    ~AddInItem();
};
// FUNCTION: 0x004A2670 std::vector<AddInItem>::resize
template class std::vector<AddInItem>;
