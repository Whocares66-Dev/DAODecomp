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

namespace Graphics { struct MaterialTextureDeclaration { std::vector<int> v; int d[13];  ~MaterialTextureDeclaration() {} bool operator==(const MaterialTextureDeclaration& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialTextureDeclaration& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004FFE60 std::vector<Graphics::MaterialTextureDeclaration>::_Tidy
template class std::vector<Graphics::MaterialTextureDeclaration >;
