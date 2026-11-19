// Candidate for 0x005FBBD0 ModuleResourceManager::GetAreaListName.

namespace std {
struct wstring {
    void operator=(void* other);
};
}

struct RIMTree;

class ModuleResourceManager {
public:
    char pad0[0x7C];
    RIMTree* currentTree;
    bool GetAreaListName(void* outName);
};

// FUNCTION: 0x005FBBD0
bool ModuleResourceManager::GetAreaListName(void* outName)
{
    RIMTree* pRVar1 = currentTree;
    if (pRVar1 != 0) {
        ((std::wstring*)outName)->operator=(pRVar1);
        return true;
    }
    return false;
}
