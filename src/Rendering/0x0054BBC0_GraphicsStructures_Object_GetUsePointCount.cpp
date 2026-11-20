// Candidate for 0x0054BBC0 GraphicsStructures::Object::GetUsePointCount.
#include <vector>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* Begin() { return !this->empty() ? &this->front() : 0; }
    T* End() { return !this->empty() ? &this->back() + 1 : 0; }
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual int GetNodeType();
    int pad0[3];
    ECBase::ECDynArray<ObjectNode*> children;
};

class Object {
public:
    unsigned int GetUsePointCount();
private:
    int pad0[0x50 / 4];
    ObjectNode* rootNode;
    int pad1[(0xC8 - 0x54) / 4];
    std::vector<unsigned int> usePointNodes;
    char pad2[2];
    bool usePointsBuilt;
};
}

// FUNCTION: 0x0054BBC0
unsigned int GraphicsStructures::Object::GetUsePointCount()
{
    if (!usePointsBuilt) {
        for (ObjectNode** it = rootNode->children.Begin(); it != rootNode->children.End(); ++it) {
            if ((*it)->GetNodeType() == 0xf)
                usePointNodes.push_back(*(unsigned int*)it);
        }
        usePointsBuilt = true;
    }
    return usePointNodes.size();
}
