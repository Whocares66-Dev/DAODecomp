// Candidate for 0x005039A0 Graphics::MaterialPass::HasVertexStream. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class VertexStreamMask {
public:
    bool HasUsage(int usage);
};

class MaterialPass {
public:
    int pad0[0x38];
    VertexStreamMask vertexStreamMask;
    bool HasVertexStream(int usage);
};
}

// FUNCTION: 0x005039A0
bool Graphics::MaterialPass::HasVertexStream(int usage)
{
    return vertexStreamMask.HasUsage(usage);
}
