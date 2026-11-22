#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
// Isolate the standalone art header's duplicate footprint interface.
#define IMemoryFootprint MaterialArtHeaderMemoryFootprint
#include "Graphics/MaterialArtParameter.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int count() const { return first == 0 ? 0 : last - first; }
    __forceinline T* At(unsigned i) {
        if (first != 0) {
            if (i < (unsigned)count()) return &(*this)[i];
        }
        return &s_default;
    }
    __forceinline T& operator[](unsigned i) { if (!(i < (unsigned)count())) _invalid_parameter_noinfo(); return *(first+i); }
    int unk0; T* first; T* last; T* end;
    static T s_default;
};
}
namespace Graphics {



class MaterialPass : public IMemoryFootprint {
public:
    virtual void GetMemoryFootprint(unsigned* size, unsigned* shared);
    int pad4[0x64/4];
    std::vector<MaterialArtParameter*> field68;
    std::vector<MaterialParam*> field78;
    std::vector<MaterialParam*> field88;
};
}
// FUNCTION: 0x00504230
void Graphics::MaterialPass::GetMemoryFootprint(unsigned* size, unsigned* shared)
{
    unsigned* total = size;
    unsigned* common = shared;
    *total = 0;
    *common = 0;
    *total += 0x114;
    {
        int count = field68.count();
        int i = 0;
        if (count > 0) {
            do {
                (*field68.At(i))->GetMemoryFootprint(reinterpret_cast<int*>(&size), reinterpret_cast<int*>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
    {
        int count = field78.count();
        int i = 0;
        if (count > 0) {
            do {
                (*field78.At(i))->GetMemoryFootprint(reinterpret_cast<unsigned*>(&size), reinterpret_cast<unsigned*>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
    {
        int count = field88.count();
        int i = 0;
        if (count > 0) {
            do {
                (*field88.At(i))->GetMemoryFootprint(reinterpret_cast<unsigned*>(&size), reinterpret_cast<unsigned*>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
}

