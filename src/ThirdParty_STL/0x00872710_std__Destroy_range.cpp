#include <vector>
#include <string>
template<> void std::vector<void*>::_Tidy();
namespace D3DDriver {
struct ShaderParameter {
    std::string name;
    char pad[0x10];
    std::vector<void*> a;
    std::vector<void*> b;
    __forceinline ~ShaderParameter() throw() { }
};
}
// FUNCTION: 0x00872710 std::_Destroy_range<D3DDriver::ShaderParameter,std::allocator<D3DDriver::ShaderParameter>>
template void std::_Destroy_range(D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::allocator<D3DDriver::ShaderParameter>&, std::_Nonscalar_ptr_iterator_tag);




