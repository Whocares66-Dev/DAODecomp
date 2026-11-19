// Candidate for 0x00510000 Graphics::MaterialParamRef::SetValue. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialParamRef {
public:
    void SetValue(const void* data, unsigned size, void* block);
    int pad0[9];          // +0x00 .. +0x23
    unsigned size;        // +0x24
    const void* data;     // +0x28
};
}

// FUNCTION: 0x00510000
void Graphics::MaterialParamRef::SetValue(const void* data, unsigned size, void* block)
{
    this->data = data;
    this->size = size;
}
