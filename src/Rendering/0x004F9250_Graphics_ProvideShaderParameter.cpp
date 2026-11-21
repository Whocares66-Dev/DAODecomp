#include "Renderer/RenderContext.h"
#include "Graphics/IMemoryFootprint.h"

namespace Graphics {
class MaterialParameterBlock;
// The consolidated MaterialParam header gives vf18/vf1C void returns.
// This caller consumes both return values, so retain the observed types here.
class MaterialParam : public IMemoryFootprint {
public:
    virtual ~MaterialParam();
    virtual void GetMemoryFootprint(int* own, int* children);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual void vf10(); // Unused GetSamplerName slot.
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual int vf18(); // Parameter kind; MaterialParamRef returns 7.
    virtual void* vf1C(); // Source data for the render context.
    virtual void SetValue(const void* data, unsigned int size, MaterialParameterBlock* block);
    int pad4[6];
    unsigned char flag1C;
    unsigned char flag;
    unsigned short unk1E;
    int usage;
};
}

namespace Graphics {
    bool __cdecl ProvideShaderParameter(Graphics::MaterialParam* param, Renderer::RenderContext* renderContext, Graphics::MaterialParameterBlock* passBlock);
    bool __cdecl ProvideMatrixParameter(int usageId, Renderer::RenderContext* renderContext, MaterialParam* parameter, MaterialParameterBlock* block);
    bool __cdecl ProvideFloatParameter(int usageId, Renderer::RenderContext* renderContext, MaterialParam* parameter, MaterialParameterBlock* block);
    bool __cdecl ProvideColorParameter(int usageId, Renderer::RenderContext* renderContext, MaterialParam* parameter, MaterialParameterBlock* block);
    bool __cdecl ProvideVector4Parameter(int usageId, Renderer::RenderContext* renderContext, MaterialParam* parameter, MaterialParameterBlock* block);
    bool __cdecl ProvideRemoteMaterialParams(int usageId, Renderer::RenderContext* renderContext, MaterialParam* parameter, MaterialParameterBlock* block);
    bool __cdecl ProvideBufferParameter(int usage, unsigned char kind, Renderer::RenderContext* renderContext, void** outData, unsigned int* outSize);
    bool __cdecl ProvideTextureParameter(int usage, Renderer::RenderContext* renderContext, void** outData, unsigned int* outSize);
};

// FUNCTION: 0x004F9250
bool __cdecl Graphics::ProvideShaderParameter(Graphics::MaterialParam* param, Renderer::RenderContext* renderContext, Graphics::MaterialParameterBlock* passBlock)
{
    void* outData;
    // The byte flag dies before the callee writes the output size.
    union { unsigned int size; unsigned char flag; } resourceSize;
    Graphics::MaterialParam* parameter = param;
    int usage = parameter->usage;
    if (usage != 0) {
        int type = parameter->vf18();
        void* data = parameter->vf1C();
        renderContext->SetCurrentShaderParam(data);
        switch (type) {
        case 5:
            return Graphics::ProvideMatrixParameter(usage, renderContext, parameter, passBlock);
        case 1:
            return Graphics::ProvideFloatParameter(usage, renderContext, parameter, passBlock);
        case 4:
            return Graphics::ProvideColorParameter(usage, renderContext, parameter, passBlock);
        case 2:
            return Graphics::ProvideVector4Parameter(usage, renderContext, parameter, passBlock);
        case 7: {
            resourceSize.flag = parameter->flag;
            if (Graphics::ProvideBufferParameter(usage, resourceSize.flag, renderContext, &outData, &resourceSize.size)) {
                parameter->SetValue(outData, resourceSize.size, passBlock);
                return true;
            }
            return false;
        }
        case 0: {
            if (Graphics::ProvideTextureParameter(usage, renderContext, &outData, &resourceSize.size)) {
                parameter->SetValue(outData, resourceSize.size, passBlock);
                return true;
            }
            return false;
        }
        case 3:
            return Graphics::ProvideRemoteMaterialParams(usage, renderContext, parameter, passBlock);
        default:
            return false;
        }
    }
    return false;
}

