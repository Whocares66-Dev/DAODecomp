class Core {
public:
    template<class T> void VectorReserveIfLarger(unsigned int size);
};
namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
}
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
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* capacity;
    __forceinline unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline T& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline T* AtOrDefault(unsigned int index) {
        if (index < size()) return &(*this)[index];
        return &PtrVector_AtOrDefault::s_default;
    }
};
}
namespace GraphicsStructures {
class Object {
public:
    unsigned int GetNodesOfKind(int kind, std::vector<unsigned int>* outNodes);
private:
    int pad0[0x58 / 4];
    ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;
};
}
// FUNCTION: 0x0054B6C0
unsigned int GraphicsStructures::Object::GetNodesOfKind(int kind, std::vector<unsigned int>* outNodes)
{
    unsigned int count = 0;
    unsigned int n = renderableNodes.size();
    ((Core*)outNodes)->VectorReserveIfLarger<unsigned int>(n);
    for (unsigned int i = 0; i < n; ++i) {
        if ((*renderableNodes.AtOrDefault(i))->GetKind() == kind) {
            ++count;
            outNodes->push_back(*(unsigned int*)renderableNodes.AtOrDefault(i));
        }
    }
    return count;
}
