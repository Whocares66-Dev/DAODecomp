#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace GraphicsStructures {
struct ModelExport {
    std::wstring name;
    int pad[3];
    ~ModelExport();
    bool operator==(const ModelExport& other) const { return pad[0] == other.pad[0]; }
    bool operator<(const ModelExport& other) const { return pad[0] < other.pad[0]; }
};
}
// FUNCTION: 0x00567340 std::vector<GraphicsStructures::ModelExport>::_Tidy
template class std::vector<GraphicsStructures::ModelExport>;

