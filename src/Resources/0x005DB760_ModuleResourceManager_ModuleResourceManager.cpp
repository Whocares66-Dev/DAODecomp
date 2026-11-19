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

class RIMTree;

class RIMTreeManager {
public:
    ~RIMTreeManager();
    char pad0[0x60];
};

class ModuleResourceManager : public RIMTreeManager {
public:
    std::wstring loadedModuleName;
    RIMTree* currentTree;
    bool resourcesLoaded;
    bool rulesLoaded;
    std::vector<std::wstring> packageNames;
    ~ModuleResourceManager();
};

// FUNCTION: 0x005DB760
ModuleResourceManager::~ModuleResourceManager()
{
}
