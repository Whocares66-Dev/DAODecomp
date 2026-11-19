namespace std {
struct _Tree_iterator_stub {
    int unk0;
    int unk4;
};
template<class K, class V> struct pair {
    K first;
    V second;
    pair();
};
}

namespace ECBase {
template<class T> class ECList {
public:
    int unk0, unk4, unk8, unkC;
    T* GetNext_0xC(std::pair<std::_Tree_iterator_stub, unsigned char>* out);
    T* ListFrontOrDefault(std::pair<std::_Tree_iterator_stub, unsigned char>* out);
};
}

namespace std {
template<class T> class vector {
public:
    int unk0, unk4, unk8, unkC;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CProjectileManager {
public:
    virtual void RemoveProjectile(unsigned int id);
    virtual void RemoveAllProjectiles();
    virtual ~CProjectileManager();
    virtual void Update(float dt);
    int hitHooks[2];
    int missHooks[2];
    int result4Hooks[2];
    ECBase::ECList<unsigned int> active;
    std::vector<unsigned int> loading;
};

// FUNCTION: 0x006799A0
void CProjectileManager::RemoveAllProjectiles()
{
    std::pair<std::_Tree_iterator_stub, unsigned char> r;
    ECBase::ECList<unsigned int>* list = &active;
    unsigned int* p = list->ListFrontOrDefault(&r);
    unsigned int id = *p;
    while (r.second == 1) {
        p = list->GetNext_0xC(&r);
        unsigned int next = *p;
        this->RemoveProjectile(id);
        id = next;
    }
}
