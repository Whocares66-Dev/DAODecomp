// Candidate for 0x005063B0 Graphics::MaterialPass::InitParameterBlock.
#include "Graphics/IMemoryFootprint.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
// The 16-byte ranges consumed by MaterialParameterBlock::AddRange.
struct ParamRange {
    unsigned slotOffset;
    unsigned startRegister;
    unsigned count;
    unsigned char floatFlag;
    char padD[3];
};
extern ParamRange DAT_00C31150;
class MaterialPass;
}

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;

    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& checked_at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    static __forceinline T* Default();
    __forceinline T* At(unsigned i) {
        if (first != 0) {
            if (i < size()) return &checked_at(i);
        }
        return Default();
    }
};
template<> __forceinline Graphics::ParamRange* ECDynArray<Graphics::ParamRange>::Default() {
    return &Graphics::DAT_00C31150;
}
}

namespace Graphics {
class MaterialParameterBlock {
public:
    void Reset();
    void Allocate(unsigned registers);
    void AddRange(unsigned slotOffset, unsigned startRegister, unsigned count, unsigned char floatFlag, unsigned char vertexStage);
    int pad0[5];
    MaterialPass* owner;
};

class MaterialPass : public IMemoryFootprint {
public:
    int pad4[0xec / 4];
    unsigned unkF0;
    ECBase::ECDynArray<ParamRange> fieldF4;
    ECBase::ECDynArray<ParamRange> field104;

    void InitParameterBlock(MaterialParameterBlock* block);
};
}

// FUNCTION: 0x005063B0
void Graphics::MaterialPass::InitParameterBlock(MaterialParameterBlock* block)
{
    block->Reset();
    block->Allocate(unkF0);
    block->owner = this;

    unsigned n = fieldF4.size();
    for (unsigned i = 0; i < n; ++i) {
        ParamRange* r = fieldF4.At(i);
        block->AddRange(r->slotOffset, r->startRegister, r->count, r->floatFlag, 1);
    }
    n = field104.size();
    for (unsigned i = 0; i < n; ++i) {
        ParamRange* r = field104.At(i);
        block->AddRange(r->slotOffset, r->startRegister, r->count, r->floatFlag, 0);
    }
}
