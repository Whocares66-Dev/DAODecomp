#include <memory>
#include <string>
namespace GraphicsStructures { struct ModelExport { int data[10]; ModelExport(const ModelExport&); ~ModelExport(); }; }
namespace std { template<> void _Construct<GraphicsStructures::ModelExport, GraphicsStructures::ModelExport>(GraphicsStructures::ModelExport*, const GraphicsStructures::ModelExport&);  }
// FUNCTION: 0x00566810 std::_Uninit_fill_n
template void stdext::unchecked_uninitialized_fill_n(GraphicsStructures::ModelExport*, unsigned int, const GraphicsStructures::ModelExport&, std::allocator<GraphicsStructures::ModelExport>&);
