extern "C" void __cdecl _invalid_parameter_noinfo(void);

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
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void NoOp_4_30(void* parameters);
};
}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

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
    void SetUserParametersOnNodes(void* parameters);
private:
    int pad0[0x5c / 4];
    NodeVec nodes;
};
}

// FUNCTION: 0x005462F0
void GraphicsStructures::Object::SetUserParametersOnNodes(void* parameters)
{
    unsigned int count = nodes.size();
    unsigned int i = 0;
    if (count > 0) {
        do {
            Graphics::IRenderableNode* node = *nodes.AtOrDefault(i);
            node->NoOp_4_30(parameters);
            ++i;
        } while (i < count);
    }
}
