// Candidate for 0x00510090 Graphics::MaterialParamVector4ArrayRef::SetValue. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialParameterBlock {
public:
    void WriteParameter(void* param, void* src, unsigned int bytes);
};

class MaterialParamVector4ArrayRef {
public:
    void SetValue(const void* data, unsigned int size, void* block);
};
}

// FUNCTION: 0x00510090
void Graphics::MaterialParamVector4ArrayRef::SetValue(const void* data, unsigned int size, void* block)
{
    ((Graphics::MaterialParameterBlock*)block)->WriteParameter(this, (void*)data, size);
}
