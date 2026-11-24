#include "ECBase/ECDynArray.h"
// Candidate for 0x004F4250 Graphics::MaterialObjectInstance::PreparePassBlock

struct Math_Vector4f { float v[4]; };

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Graphics {
    class MaterialParameterBlock;
    class MaterialPass;
}


namespace Graphics {
    class MaterialParameterBlock {
    public:
        ECBase::ECDynArray<Math_Vector4f> vec;
        int unk10;
        void* pass14;
        MaterialParameterBlock() : vec(0) {
            unk10 = -1;
            pass14 = 0;
        }
        void Allocate(unsigned int registers);
    };

    class MaterialPass {
    public:
        char pad0[0xf0];
        unsigned int registers;
        void InitParameterBlock(MaterialParameterBlock* pb);
    };

    class MaterialObjectInstance {
    public:
        char pad0[0x2c];
        ECBase::ECDynArray<MaterialParameterBlock*> passBlocks;
        void PreparePassBlock(MaterialPass* pass, unsigned int index);
    };
}

// FUNCTION: 0x004F4250
void Graphics::MaterialObjectInstance::PreparePassBlock(MaterialPass* pass, unsigned int index)
{
    while (!(index < passBlocks.size())) {
        passBlocks.push_back(new MaterialParameterBlock());
    }
    MaterialParameterBlock* pb = passBlocks[index];
    if (pb->pass14 != pass)
        pass->InitParameterBlock(pb);
    else
        pb->Allocate(pass->registers);
}
