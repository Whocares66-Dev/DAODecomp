#include "Graphics/MaterialPass.h"

void* Graphics::MaterialPass::s_parameterPoolBlock;
unsigned int Graphics::MaterialPass::s_parameterPoolUsed;
ECBase::ECDynArray<void*> Graphics::MaterialPass::s_parameterPoolFullBlocks;

template<> void std::vector<void*>::push_back(void* const& _Val);

// FUNCTION: 0x00505C10
unsigned int __cdecl Graphics::MaterialPass::AllocParameterBytes(unsigned int bytes)
{
    static unsigned int s_parameterPoolSize = 0x200000;
    if (s_parameterPoolBlock == 0) {
        s_parameterPoolBlock = ::operator new(s_parameterPoolSize);
        s_parameterPoolUsed = 0;
    }
    unsigned int total = s_parameterPoolUsed + bytes;
    if (total >= s_parameterPoolSize) {
        unsigned int newSize = s_parameterPoolSize + ((s_parameterPoolSize >> 1) > bytes ? (s_parameterPoolSize >> 1) : bytes);
        s_parameterPoolFullBlocks.push_back(s_parameterPoolBlock);
        s_parameterPoolBlock = ::operator new(newSize);
        s_parameterPoolSize = newSize;
    }
    unsigned int old = s_parameterPoolUsed;
    s_parameterPoolUsed = total;
    return old;
}
