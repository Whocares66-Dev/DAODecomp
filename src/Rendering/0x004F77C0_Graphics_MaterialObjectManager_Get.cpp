namespace std {
template<class K, class V> class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
    };
    _Tree();
    ~_Tree();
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
    MaterialObjectManager();
    ~MaterialObjectManager();
    static MaterialObjectManager* Get();
};
}

// FUNCTION: 0x004F77C0
Graphics::MaterialObjectManager* Graphics::MaterialObjectManager::Get()
{
    static Graphics::MaterialObjectManager s_instance;
    return &s_instance;
}
