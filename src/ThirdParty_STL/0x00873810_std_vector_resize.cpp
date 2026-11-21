#include <vector>
#include <string>
template<> void std::vector<void*>::_Tidy() throw();
namespace D3DDriver {
struct ShaderParameter {
    std::string name;
    int data[4];
    std::vector<void*> a;
    std::vector<void*> b;
    __forceinline ~ShaderParameter() {}
    bool operator==(const ShaderParameter& o) const { return data[0] == o.data[0]; }
    bool operator<(const ShaderParameter& o) const { return data[0] < o.data[0]; }
};
}
// FUNCTION: 0x00873810 std::vector<D3DDriver::ShaderParameter>::resize
template class std::vector<D3DDriver::ShaderParameter>;


