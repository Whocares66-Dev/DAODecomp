namespace std {
template<class T>
struct vector {
    int pad[4];
    void push_back(const T& v);
};
}

namespace GraphicsStructures {
class ObjectNode;

class ObjectNode {
public:
    int pad0[0x10 / 4];
    std::vector<ObjectNode*> children;  // at +0x10
    int pad1[(0x170 - 0x10 - 0x10) / 4];
    ObjectNode* parent;  // at +0x170
    void AddChild(ObjectNode* child);
};
}

// FUNCTION: 0x0055F060
void GraphicsStructures::ObjectNode::AddChild(ObjectNode* child)
{
    children.push_back(child);
    child->parent = this;
}
