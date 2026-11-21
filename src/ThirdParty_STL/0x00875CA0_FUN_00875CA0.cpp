// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; real VC8 std::map instantiation with ScratchTextureKey and IDirect3DTexture9* emits _Tree::const_iterator::_Dec at +0x89. NAME: 0x00875360 std::_Tree<?>::const_iterator::operator-- cannot be right because the actual VC8 header generates a call to const_iterator::_Dec for this byte-identical insert; the functions may be folded.
#include <map>
#include <d3d9.h>
namespace D3DDriver {
struct ScratchTextureKey { int width, height, format; bool operator<(const ScratchTextureKey&) const; };
}
// Inserts a scratch texture entry into the ordered tree.
// FUNCTION: 0x00875CA0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>>::insert
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
template class std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey, IDirect3DTexture9*, std::less<D3DDriver::ScratchTextureKey>, std::allocator<std::pair<const D3DDriver::ScratchTextureKey, IDirect3DTexture9*> >, false> >;


