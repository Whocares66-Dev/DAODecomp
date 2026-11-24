#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
// Isolate the standalone art header's duplicate footprint interface.
#include "Graphics/MaterialArtParameter.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {



class MaterialPass : public IMemoryFootprint {
public:
    virtual void GetMemoryFootprint(int* size, int* shared);
    int pad4[0x64/4];
    ECBase::ECDynArray<MaterialArtParameter*> field68;
    ECBase::ECDynArray<MaterialParam*> field78;
    ECBase::ECDynArray<MaterialParam*> field88;
};
}
// FUNCTION: 0x00504230
void Graphics::MaterialPass::GetMemoryFootprint(int* size, int* shared)
{
    int* total = size;
    int* common = shared;
    *total = 0;
    *common = 0;
    *total += 0x114;
    {
        int count = field68.size();
        int i = 0;
        if (count > 0) {
            do {
                (*field68.GetOrDefault(i))->GetMemoryFootprint(reinterpret_cast<int*>(&size), reinterpret_cast<int*>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
    {
        int count = field78.size();
        int i = 0;
        if (count > 0) {
            do {
                (*field78.GetOrDefault(i))->GetMemoryFootprint(reinterpret_cast<int*>(&size), reinterpret_cast<int*>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
    {
        int count = field88.size();
        int i = 0;
        if (count > 0) {
            do {
                (*field88.GetOrDefault(i))->GetMemoryFootprint(reinterpret_cast<int*>(&size), reinterpret_cast<int*>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
}

