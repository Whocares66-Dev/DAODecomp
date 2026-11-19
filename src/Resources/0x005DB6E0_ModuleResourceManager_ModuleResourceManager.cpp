namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
}

class RIMTree;

class RIMTreeManager {
public:
    RIMTreeManager();
    virtual ~RIMTreeManager();
    char pad0[0x5C];
};

class ModuleResourceManager : public RIMTreeManager {
public:
    std::wstring loadedModuleName;
    RIMTree* currentTree;
    bool resourcesLoaded;
    bool rulesLoaded;
    std::vector<std::wstring> packageNames;
    ModuleResourceManager();
    virtual ~ModuleResourceManager();
};

// FUNCTION: 0x005DB6E0
ModuleResourceManager::ModuleResourceManager() : packageNames(0)
{
    currentTree = 0;
    resourcesLoaded = false;
    rulesLoaded = false;
}
