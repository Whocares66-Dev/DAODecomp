namespace ECBase {
template<class T> struct ECDynArray { static T s_default; };
}

namespace std {
template<class T>
struct vector {
    int pad0;
    T* first;
    T* last;
    int pad[1];
    vector(unsigned int count = 0);
    void _Tidy() throw();
    void push_back(void* value);
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) {
        if (first == 0 || i >= size()) return ECBase::ECDynArray<T>::s_default;
        return first[i];
    }
};
}

class RIMTree {
public:
    char pad0[0x58];
    RIMTree* parent;
    void CollectDescendants(std::vector<RIMTree*>* outVector);
};

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};

class RIMTreeManager {
public:
    virtual ~RIMTreeManager();
    char pad0[0x28];
    std::vector<RIMTree*> queuedTrees;      // +0x2C
    bool IsLoaded(unsigned int treeId);
    bool IsLoading(unsigned int treeId);
    void RequestLoad(RIMTree* tree);
};

// FUNCTION: 0x00A59770
void RIMTreeManager::RequestLoad(RIMTree* tree)
{
    if (tree != 0) {
        std::vector<RIMTree*> found(0);
        tree->CollectDescendants(&found);
        unsigned int count = found.first == 0 ? 0 : (unsigned int)(found.last - found.first);
        for (unsigned int i = 0; i < count; ++i) {
            if (!IsLoading((unsigned int)tree) && !IsLoaded((unsigned int)tree)) {
                RIMTree** value = &found.at(i);
                if (((Core*)&queuedTrees)->VectorIndexOf<unsigned int>((unsigned int*)value) == -1) {
                    queuedTrees.push_back(value);
                }
            }
        }
    }
}
