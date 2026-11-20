#include <algorithm>
namespace GraphicsStructures {
struct ExportValue {
    int data[12];
    bool operator<(const ExportValue& other);
};
}
// FUNCTION: 0x005661A0 std::_Med3<GraphicsStructures::ExportValue*>
template void std::_Med3(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*);
