namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
    int pad[2];
};
}

struct ResourceHandle {
    Multithreading::SynchSafePointer<int> ptr;
    ResourceHandle() : ptr(0) {}
    void operator=(ResourceHandle* other);
};

void __cdecl operator_delete(void* p);

struct TreeIter {
    void* tree;
    void* node;
    TreeIter(void* t, void* n) : tree(t), node(n) {}
};

namespace std {
template<class K, class V>
struct map {
    int unk0;
    void* head;
    int size;
    TreeIter erase(TreeIter first, TreeIter last);
    ~map() {
        erase(TreeIter(this, *(void**)head), TreeIter(this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};
}

namespace Graphics {
class TextureParameterMap : public std::map<unsigned int, Multithreading::SynchSafePointer<int> > {
public:
    unsigned int defaultKey;
    ResourceHandle defaultValue;
    ~TextureParameterMap();
};
}

// FUNCTION: 0x004F4E30
Graphics::TextureParameterMap::~TextureParameterMap()
{
}
