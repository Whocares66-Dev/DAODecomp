#include <string>
#include <memory>
namespace D3DDriver {
struct ShaderConstant {
    std::string name;
    int a, b, c;
    char d;
};
}

// FUNCTION: 0x00871C20 std::_Construct<D3DDriver::ShaderConstant,D3DDriver::ShaderConstant>
template void std::_Construct<D3DDriver::ShaderConstant, D3DDriver::ShaderConstant>(D3DDriver::ShaderConstant*, const D3DDriver::ShaderConstant&);
