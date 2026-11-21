// Candidate for 0x00545D20 GraphicsStructures::Object::HasNodeOfKind.

namespace Graphics {
class IRenderableNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int GetKind();
};
}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct NodeVec {
    Graphics::IRenderableNode** first;
    Graphics::IRenderableNode** last;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(((int)last - (int)first) >> 2); }
    __forceinline Graphics::IRenderableNode*& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline Graphics::IRenderableNode** AtOrDefault(unsigned int index) {
        if (index < size())
            return &(*this)[index];
        return &PtrVector_AtOrDefault::s_default;
    }
};

namespace GraphicsStructures {
class Object {
public:
    bool HasNodeOfKind(int kind);
private:
    int pad0[0x5C / 4];
    NodeVec nodes;
};
}

// FUNCTION: 0x00545D20
bool GraphicsStructures::Object::HasNodeOfKind(int kind)
{
    unsigned self_i;
    Object* self = this;
    unsigned count;
    if (self->nodes.first == 0) {
        count = 0;
    } else {
        count = (unsigned)(((int)self->nodes.last - (int)self->nodes.first) >> 2);
    }
    self_i = 0;
    while (self_i < count) {
        Graphics::IRenderableNode* node = *self->nodes.AtOrDefault(self_i);
        if (node->GetKind() == kind) {
            return true;
        }
        ++self_i;
    }
    return false;
}
