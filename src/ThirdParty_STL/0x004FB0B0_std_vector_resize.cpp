#include <vector>
namespace Graphics {
class MaterialStateEntry {
public:
    int data[17];
    ~MaterialStateEntry();
    bool operator==(const MaterialStateEntry&) const;
    bool operator<(const MaterialStateEntry&) const;
};
}
// FUNCTION: 0x004FB0B0 std::vector<Graphics::MaterialStateEntry>::resize
template class std::vector<Graphics::MaterialStateEntry>;
