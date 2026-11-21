#include <vector>
#include <string>
namespace D3DDriver { struct ShaderConstant { std::string w; int d[4]; ~ShaderConstant() {} bool operator==(const ShaderConstant& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderConstant& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x00872E90 std::vector<D3DDriver::ShaderConstant>::resize
template class std::vector<D3DDriver::ShaderConstant>;

