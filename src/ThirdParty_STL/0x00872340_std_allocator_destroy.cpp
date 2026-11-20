#include <string>
#include <memory>
namespace std { template<class T> struct vector { int _0, _4, _8; void _Tidy(); }; }
namespace D3DDriver { struct ShaderParameter { std::string name; int pad20[4]; std::vector<void*> first; int gap; std::vector<void*> second; }; }
namespace std { template<> class allocator<D3DDriver::ShaderParameter> { public: void destroy(D3DDriver::ShaderParameter*); }; }
void std::allocator<D3DDriver::ShaderParameter>::destroy(D3DDriver::ShaderParameter* element) { element->second._Tidy(); element->first._Tidy(); element->name.~basic_string<char>(); }
// FUNCTION: 0x00872340 std::allocator<D3DDriver::ShaderParameter>::destroy


