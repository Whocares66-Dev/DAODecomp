extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class IRenderableNode {
public:
    unsigned int pad0[9];
    unsigned int flags;
    void SyncUmbraProperties(unsigned int oldFlags);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& Checked(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned int i) { if (i < size()) return Checked(i); return s_default; }
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual Graphics::IRenderableNode* vf2C();
    int pad4[4];
    ECBase::ECDynArray<ObjectNode*> children;
};

void __cdecl AddNodeTreeRenderFlags(ObjectNode* node, unsigned int flags);
}

namespace GraphicsStructures {
// FUNCTION: 0x00555FC0
void __cdecl AddNodeTreeRenderFlags(ObjectNode* node, unsigned int flags)
{
    if (node != 0) {
        Graphics::IRenderableNode* r = node->vf2C();
        if (r != 0) {
            unsigned int old = r->flags;
            r->flags = old | flags;
            if ((old | flags) != old)
                r->SyncUmbraProperties(old);
        }
        for (unsigned int i = 0; i < node->children.size(); ++i) {
            AddNodeTreeRenderFlags(node->children[i], flags);
        }
    }
}
}

