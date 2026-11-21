#include <vector>
#include <map>
#include <string>
namespace Graphics {
struct MaterialStateEntry {
    char pad[0x14];
    std::map<int, int> values;
    char pad24[8];
    std::string name;
};
}
// FUNCTION: 0x004FB280 std::vector<Graphics::MaterialStateEntry>::operator=
template class std::vector<Graphics::MaterialStateEntry>;
