#include "ECBase/ECDynArray.h"
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class MaterialParameterBlock;
class ParameterRequest;
class MaterialObject {
public:
    void ProvideParameter(ParameterRequest*, MaterialParameterBlock*);
};
}
// Keep the out-of-line accessor call while using the verified handle layout.
__declspec(noinline) void* __fastcall GetResourceTarget(const ResourceHandle* handle)
{
    return handle->target;
}
class Core {
public:
    template<class T> __declspec(noalias) void GetVectorRange(T* begin, T* end);
};
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class MaterialPass {
public:
    int pad0[0x98/4];
    Core requests;
};
class MaterialObjectInstance {
public:
    int unk0;
    ResourceHandle res;
    int unkC;
    bool flag10;
    char pad11[0x1b];
    ECBase::ECDynArray<MaterialParameterBlock*> passBlocks;
    bool ProvideParameter(ParameterRequest*, void*);
    void ApplyPassParameters(MaterialPass* pass, unsigned index);
};
}
// FUNCTION: 0x004F3340
void Graphics::MaterialObjectInstance::ApplyPassParameters(MaterialPass* pass, unsigned index)
{
    if (flag10) {
        MaterialParameterBlock* block = (*passBlocks.GetOrDefault(index));
        pass->requests.GetVectorRange<void*>((void**)&pass, (void**)&index);
        ParameterRequest**& cur = (ParameterRequest**&)pass;
        while (cur < (ParameterRequest**)index) {
            ParameterRequest* request = *cur;
            if (!ProvideParameter(request, block))
                static_cast<MaterialObject*>(GetResourceTarget(&res))->ProvideParameter(request, block);
            ++cur;
        }
    }
}


