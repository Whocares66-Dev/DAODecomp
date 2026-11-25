#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterBlock.h"

template<> __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock*>::_Tidy();  // 0x0046C760 (folded with vector<void*>), out of line in the exe
template<> inline ECBase::ECDynArray<Graphics::MaterialParameterBlock*>::~ECDynArray() {}  // the exe calls vector::_Tidy itself
template<> __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock::Range>::_Tidy();  // out of line in the exe

// FUNCTION: 0x004F5220
Graphics::MaterialObjectInstance::~MaterialObjectInstance()
{
    ECBase::ECDynArray<MaterialParameterBlock*>* blocks = &passBlocks;
    int count;
    if (blocks->RawFirst() == 0)
        count = 0;
    else
        count = blocks->RawLast() - blocks->RawFirst();
    for (unsigned i = 0; i < static_cast<unsigned>(count); ++i) {
        unsigned bound = passBlocks.InlineSize();
        MaterialParameterBlock** slot = blocks->RawFirst();
        if (i < bound)
            slot += i;
        else
            slot = &ECBase::ECDynArray<MaterialParameterBlock*>::s_default;
        delete *slot;
    }
    ++s_constructDestructCount;
    ClearParameters();
}
