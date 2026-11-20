#include <vector>
namespace GraphicsStructures { struct ModelExport { int d[8]; bool operator==(const ModelExport& o) const { return d[0]==o.d[0]; } bool operator<(const ModelExport& o) const { return d[0]<o.d[0]; } }; }
// FUNCTION: 0x00567400 std::vector<GraphicsStructures::ModelExport>::_Ucopy
template class std::vector<GraphicsStructures::ModelExport>;
