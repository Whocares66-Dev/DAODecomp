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
struct WString { int pad[7]; WString(const WString&); ~WString(); };
namespace Graphics {
struct MaterialTextureDeclaration {
    unsigned int parameterNameId;
    WString prefix;
    WString suffix;
    unsigned int defaultNameId;
    MaterialTextureDeclaration();
    MaterialTextureDeclaration(const MaterialTextureDeclaration&);
    ~MaterialTextureDeclaration();
    bool operator==(const MaterialTextureDeclaration& o) const { return parameterNameId == o.parameterNameId; }
    bool operator<(const MaterialTextureDeclaration& o) const { return parameterNameId < o.parameterNameId; }
};
}
// FUNCTION: 0x004FF700 std::vector<Graphics::MaterialTextureDeclaration>::_Ucopy
template class std::vector<Graphics::MaterialTextureDeclaration>;


