#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECDynArray.h"

namespace Graphics {
class MaterialPass : public IMemoryFootprint {
public:
    static unsigned int __cdecl AllocParameterBytes(unsigned int bytes);  // 0x00505C10
    static void __cdecl ResetParameterPool();                             // 0x00505C90

    static void* s_parameterPoolBlock;
    static unsigned int s_parameterPoolUsed;
    static ECBase::ECDynArray<void*> s_parameterPoolFullBlocks;
};
}
