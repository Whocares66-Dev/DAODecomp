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

namespace Graphics { struct MaterialTextureDeclaration { int d[16];  MaterialTextureDeclaration& operator=(const MaterialTextureDeclaration& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9]; d[10] = o.d[10]; d[11] = o.d[11]; d[12] = o.d[12]; d[13] = o.d[13]; d[14] = o.d[14]; d[15] = o.d[15]; return *this; } bool operator==(const MaterialTextureDeclaration& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialTextureDeclaration& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004FEE70 std::copy_backward<Graphics::MaterialTextureDeclaration*>
void* g_0_0 = (void*)(Graphics::MaterialTextureDeclaration*(*)(Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*))&std::copy_backward<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration* >;
void* g_0_1 = (void*)(Graphics::MaterialTextureDeclaration*(*)(Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*))&stdext::unchecked_copy_backward<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration* >;
