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
namespace D3DDriver { struct ShaderConstant { std::string name; int a, b, c; char d; }; }
// FUNCTION: 0x00871D80 std::_Uninit_copy<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::allocator<D3DDriver::ShaderConstant>>
void* force_it = (void*)(D3DDriver::ShaderConstant*(*)(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::allocator<D3DDriver::ShaderConstant>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::allocator<D3DDriver::ShaderConstant>>;
