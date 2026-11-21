class RIMTree;
namespace ECBase { template<class T> class ECDynArray { public: static T s_default; }; }
namespace std {
template<class T>
struct vector {
    int pad0;
    T* first;
    T* last;
    int pad1;
    vector(unsigned int count = 0);
    void _Tidy() throw();
    void push_back(const T& value);
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() {
        return first ? (unsigned int)(last - first) : 0;
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return first[i];
        return ECBase::ECDynArray<T>::s_default;
    }
};
}

class Core {
public:
    template<class T> void VectorRemoveValue(T value);
    int VectorIndexOf(unsigned int* value);
};

class RIMTree {
public:
    void CollectDescendants(void* outVector);
    bool UpdateUnload();
};

class RIMTreeManager {
public:
    char pad0[0xC];
    std::vector<RIMTree*> loadedTrees;      // +0xC
    std::vector<RIMTree*> loadingTrees;     // +0x1C
    std::vector<RIMTree*> queuedTrees;      // +0x2C
    std::vector<RIMTree*> unloadingTrees;   // +0x3C
    bool IsLoaded(unsigned int treeId);
    bool IsLoading(unsigned int treeId);
    bool Unload(RIMTree* tree);
};

// FUNCTION: 0x00A59620
bool RIMTreeManager::Unload(RIMTree* tree)
{
    if (tree != 0) {
        std::vector<RIMTree*> descendants(0);
        if (IsLoaded((unsigned int)tree) || IsLoading((unsigned int)tree)) {
            tree->CollectDescendants(&descendants);
            unsigned int count = descendants.first == 0 ? 0 : (unsigned int)(descendants.last - descendants.first);
            for (unsigned int i = 0; i < count; ++i) {
                RIMTree** p = &descendants[i];
                ((Core*)&loadedTrees)->VectorRemoveValue<void*>(p);
                RIMTree** q = &descendants[i];
                (*q)->UpdateUnload();
                RIMTree** r = &descendants[i];
                if (((Core*)&unloadingTrees)->VectorIndexOf((unsigned int*)r) == -1) {
                    unloadingTrees.push_back(*r);
                }
            }
            return true;
        }
    }
    return false;
}
