#include <vector>
#include <map>
#include <string>
struct Nested {
    std::map<int, int> values;
    int unk0C;
    int unk10;
    Nested() : unk10(0) {}
};
namespace Graphics { struct MaterialStateEntry {
    int unk[5];
    Nested nested;

    std::string text;
};
}
// Constructs a default element and resizes the vector.
// FUNCTION: 0x004FB420 std::vector<Graphics::MaterialStateEntry>::resize
template class std::vector<Graphics::MaterialStateEntry>;


