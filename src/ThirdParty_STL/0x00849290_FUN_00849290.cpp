// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; NAME: 0x0080E1F0 std::_Tree<std::wstring,RefHandle>::const_iterator::operator-- cannot be right for this call because the unmodified VC8 map insertion instantiation calls its own const_iterator::_Dec, a folded implementation for a different tree specialization. The real VC8 headers reproduce all 235 bytes with bool comparator; the matched comparator source declares int, which adds five bytes when used here.
#include <map>
#include <vector>
namespace TexManager { struct TextureShape { int a,b,c,d,e; bool operator<(const TextureShape&) const; }; struct PoolEntry { int unk0; }; }
// Inserts a texture shape and its pool entries into the tree if absent.
// FUNCTION: 0x00849290 std::_Tree::insert
template class std::map<TexManager::TextureShape, std::vector<TexManager::PoolEntry> >;
