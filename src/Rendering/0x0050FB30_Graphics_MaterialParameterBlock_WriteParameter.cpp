#include <string.h>

namespace std {
template <class T>
class vector {
public:
    void _Tidy(bool built);
private:
    int pad[4];
};
}

struct D3DDISPLAYMODE;

namespace Graphics {
class MaterialPass {
public:
    static int s_parameterPoolBlock;
};

struct ParamRange {
    unsigned short offset;
    unsigned short unk2;
    unsigned short size;
};

struct MaterialParameterDesc {
    int unk0;
    int unk4;
    int vsEnabled;
    int psEnabled;
    ParamRange vs;
    ParamRange ps;
};

class MaterialParameterBlock {
public:
    void WriteParameter(void* param, void* src, unsigned int bytes);
    std::vector<D3DDISPLAYMODE> modes;
    int unk10;
    int unk14;
};

static __forceinline void CopyRange(MaterialParameterBlock* b, const ParamRange& r, void* src, unsigned int bytes) {
    memcpy((void*)((r.offset << 4) + b->unk10 + MaterialPass::s_parameterPoolBlock), src, bytes < (unsigned)(r.size << 4) ? bytes : (unsigned)(r.size << 4));
}
}

// FUNCTION: 0x0050FB30
void Graphics::MaterialParameterBlock::WriteParameter(void* param, void* src, unsigned int bytes)
{
    MaterialParameterDesc* p = (MaterialParameterDesc*)param;
    if (p->vsEnabled != 0) {
        CopyRange(this, p->vs, src, bytes);
    }
    if (p->psEnabled != 0) {
        CopyRange(this, p->ps, src, bytes);
    }
}
