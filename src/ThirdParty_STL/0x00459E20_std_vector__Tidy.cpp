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

namespace Renderer {
struct ShaderParameter {
    std::wstring name;
    int d[9];
    ~ShaderParameter();
};
ShaderParameter::~ShaderParameter() {}
}
// FUNCTION: 0x00459E20 std::vector<Renderer::ShaderParameter>::_Tidy
template class std::vector<Renderer::ShaderParameter>;
