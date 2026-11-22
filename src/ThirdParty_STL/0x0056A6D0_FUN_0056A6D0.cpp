#include <string>
#include <hash_map>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
unsigned int Crc32Wide(void*, int);
namespace Graphics {  }
namespace GraphicsStructures { namespace Morph { class NodeInfo : public Graphics::IMemoryFootprint { public: float unk4, unk8, unkC; int unk10, unk14, unk18; bool unk1C; int unk20; NodeInfo(); virtual ~NodeInfo(); virtual void GetMemoryFootprint(int*,int*); }; } }
struct Compare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& x) const { return Crc32Wide((void*)x.c_str(), x.size()); }
 bool operator()(const std::wstring& x, const std::wstring& y) const { return x < y; }
};
typedef std::pair<const std::wstring, GraphicsStructures::Morph::NodeInfo> Element;
typedef stdext::_Hmap_traits<std::wstring, GraphicsStructures::Morph::NodeInfo, Compare, std::allocator<Element>, false> Traits;
// Inserts a named entry into the hash table.
// FUNCTION: 0x0056A6D0 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
