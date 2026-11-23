#include <vector>
#include <string>
namespace D3DDriver {
class ShaderMember { int x; };
}
// These trivial-element vector cleanups share the game's out-of-line _Tidy.
template<> void std::vector<unsigned char>::_Tidy() throw();
template<> void std::vector<D3DDriver::ShaderMember>::_Tidy() throw();
namespace D3DDriver {
class ShaderParameter {
public:
 ShaderParameter();
 ShaderParameter(const ShaderParameter&);
 ShaderParameter& operator=(const ShaderParameter&);
 __forceinline ~ShaderParameter() {}

 std::string str;
 int kind, registerIndex, registerCount, unk28;
 std::vector<unsigned char> v2c;
 std::vector<ShaderMember> v3c;
};
}
// Inserts copies of a shader parameter, growing the vector when necessary.
// FUNCTION: 0x00873500 std::vector<D3DDriver::ShaderParameter>::_Insert_n
template class std::vector<D3DDriver::ShaderParameter>;

