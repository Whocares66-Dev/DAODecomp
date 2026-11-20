extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Graphics {
class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
    virtual int GetVertexCount();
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
    int SumNodeBatchVertexCounts();
private:
    int pad0[0x5c / 4];
    NodeVec nodes;
};
}

// FUNCTION: 0x00546280
int GraphicsStructures::Object::SumNodeBatchVertexCounts()
{
    int total = 0;
    for (unsigned int i = 0; i < nodes.size(); ++i) {
        Graphics::IRenderableNode* node = *nodes.AtOrDefault(i);
        total += node->GetVertexCount();
    }
    return total;
}
