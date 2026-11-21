#include <vector>
#include <string>
namespace D3DDriver { struct ShaderConstant { std::string name; int a, b, c; char d; }; }
// FUNCTION: 0x008728F0 std::vector<D3DDriver::ShaderConstant>::_Insert_n
template class std::vector<D3DDriver::ShaderConstant>;
