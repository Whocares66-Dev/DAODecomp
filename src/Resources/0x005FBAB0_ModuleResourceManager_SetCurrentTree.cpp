namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    ~vector();
};
}

class RIMTree {
public:
    char pad0[0x58];
    RIMTree* parent;
    bool AreAllRimsLoaded();
};

class RIMTreeManager {
public:
    virtual ~RIMTreeManager();
    char pad0[0x5C];
    RIMTree* FindNode(void* name);
    void Unload(RIMTree* tree);
    void RequestLoad(RIMTree* tree);
    bool Update(float seconds);
};

class ModuleResourceManager : public RIMTreeManager {
public:
    std::wstring loadedModuleName;
    RIMTree* currentTree;
    bool resourcesLoaded;
    bool rulesLoaded;
    std::vector<std::wstring> packageNames;
    bool SetCurrentTree(void* name);
};

// FUNCTION: 0x005FBAB0
bool ModuleResourceManager::SetCurrentTree(void* name)
{
    RIMTree* node = FindNode(name);
    if (node != 0) {
        if (!node->AreAllRimsLoaded()) {
            RIMTree* cur = currentTree;
            RIMTree* p = node->parent;
            if (cur != 0 && cur != p) {
                Unload(cur);
            }
            RequestLoad(p);
            currentTree = p;
            Update(0.0f);
            return true;
        }
    }
    return false;
}
