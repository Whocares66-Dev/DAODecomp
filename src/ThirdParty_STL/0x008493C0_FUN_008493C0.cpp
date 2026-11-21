#include <map>
#include <vector>
namespace TexManager { struct TextureShape { int a,b,c,d,e; bool operator<(const TextureShape&) const; }; struct PoolEntry { int unk0; }; }
bool TexManager::TextureShape::operator<(const TextureShape& o) const { return a<o.a || (a==o.a && b<o.b) || (a==o.a && b==o.b && c<o.c) || (a==o.a && b==o.b && c==o.c && d<o.d) || (a==o.a && b==o.b && c==o.c && d==o.d && e<o.e); }
// Inserts a texture shape using a position hint.
// FUNCTION: 0x008493C0 std::_Tree::insert
template class std::map<TexManager::TextureShape, std::vector<TexManager::PoolEntry> >;
