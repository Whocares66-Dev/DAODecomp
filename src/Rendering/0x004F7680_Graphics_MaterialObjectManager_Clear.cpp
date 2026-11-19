namespace std {
template<class K, class V> class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
    };
    void _Erase(Node* node);
    int pad0;
    Node* head;
    unsigned int size;
};
}

class RefHandle;

namespace Graphics {
class MaterialObjectManager {
public:
    int pad0;
    std::_Tree<int, RefHandle> IMemoryFootprint_data;
    void Clear();
};
}

// FUNCTION: 0x004F7680
void Graphics::MaterialObjectManager::Clear()
{
    std::_Tree<int, RefHandle>* t = &IMemoryFootprint_data;
    t->_Erase(t->head->parent);
    t->head->parent = t->head;
    t->size = 0;
    t->head->left = t->head;
    t->head->right = t->head;
}
