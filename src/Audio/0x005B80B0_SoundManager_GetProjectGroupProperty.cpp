class ContentBank_FMOD {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual bool GetGroupProperty(void* group, void* property, int* out);
};

void __cdecl _invalid_parameter_noinfo();

struct wstring_ { int pad[7]; };

struct ProjectPair {
    wstring_ first;
    ContentBank_FMOD* second;
};

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    ProjectPair val;
};

struct TreeBase {
    int unk0;
    TreeNode* head;
};

struct TreeIterator {
    TreeBase* cont;
    TreeNode* ptr;
    ProjectPair& operator*() const
    {
        if (cont == 0) _invalid_parameter_noinfo();
        if (ptr == cont->head) _invalid_parameter_noinfo();
        return ptr->val;
    }
    ProjectPair* operator->() const { return &**this; }
};

struct FindResult {
    TreeIterator first;
    bool second;
};

namespace std {
template<class K, class V> struct map {
    int unk0;
    __declspec(noinline) FindResult find(void* key)
    {
        FindResult r;
        r.first.cont = (TreeBase*)this;
        r.first.ptr = (TreeNode*)key;
        r.second = unk0 != 0;
        return r;
    }
};
}

class SoundManager {
public:
    char pad0[0x94];
    std::map<int, int>* projects;

    bool GetProjectGroupProperty(void* projectName, void* groupName, void* propertyName, int* out);
};

// FUNCTION: 0x005B80B0
bool SoundManager::GetProjectGroupProperty(void* projectName, void* groupName, void* propertyName, int* out)
{
    FindResult r = projects->find(projectName);
    if (r.second) {
        ContentBank_FMOD* bank = r.first->second;
        if (bank != 0) {
            return bank->GetGroupProperty(groupName, propertyName, out);
        }
    }
    return false;
}
