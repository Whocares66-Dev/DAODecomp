#include "Renderer/ShadowMaps/Partition.h"

namespace Renderer {
namespace ShadowMaps {

extern Partition* s_partitions;

// FUNCTION: 0x00453E50
void __cdecl CollectCasters(ECBase::ECDynArray<unsigned int>* out)
{
    for (unsigned int i = 0; i < 2; ++i) {
        unsigned int* begin;
        unsigned int* end;
        ECBase::ECDynArray<unsigned int>* casters = &s_partitions[i].invisibleCasters;
        casters->GetRange(&begin, &end);
        for (; begin < end; ++begin) {
            out->push_back(*begin);
        }
        casters->Clear(false);
    }
}

}
}
