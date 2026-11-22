#include <vector>
#include <string>
struct MeshLightmapRecord { std::wstring unk0; int unk1C[4]; std::wstring unk2C; MeshLightmapRecord(); };
namespace std { template<> void _Destroy_range(MeshLightmapRecord*, MeshLightmapRecord*, allocator<MeshLightmapRecord>&, _Nonscalar_ptr_iterator_tag); }
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: void Clear(bool release); }; }
// FUNCTION: 0x00577310
void ECBase::ECDynArray<MeshLightmapRecord>::Clear(bool release) {
 if (release) { this->clear(); std::vector<MeshLightmapRecord>().swap(*this); }
 else if (!this->empty()) this->resize(0);
}
