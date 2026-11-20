#include <vector>
#include <string>
namespace GraphicsStructures {
struct ModelExport { std::wstring w; int d[3]; ~ModelExport(); bool operator==(const ModelExport& o) const { return d[0] == o.d[0]; } bool operator<(const ModelExport& o) const { return d[0] < o.d[0]; } };
ModelExport::~ModelExport() {}
}
// FUNCTION: 0x00567390 std::vector<GraphicsStructures::ModelExport>::erase
template class std::vector<GraphicsStructures::ModelExport>;
