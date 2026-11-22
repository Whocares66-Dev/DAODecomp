namespace std {
template<class T> struct _Tree_iterator {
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
    T* GetNext_0xC(std::pair<std::_Tree_iterator<unsigned int>, bool>* out);
    T* ListFrontOrDefault(std::pair<std::_Tree_iterator<unsigned int>, bool>* out);
    unsigned int GetDword_0x8();
};
}

void _invalid_parameter_noinfo();
namespace std {
template<class T> class vector;
template<class T> struct _Vector_iterator {
    vector<T>* container;
    T* pointer;
    _Vector_iterator(T* p, vector<T>* owner);
};
template<class T> class vector {
public:
    int unk0;
    T* begin;
    T* end;
    T* capacityEnd;
    vector(unsigned int count);
    void _Tidy() throw();
    void push_back(T* value);
    _Vector_iterator<T> insert(_Vector_iterator<T> where, const T& value);
    unsigned int size() const { return begin == 0 ? 0 : end - begin; }
    unsigned int capacity() const { return begin == 0 ? 0 : capacityEnd - begin; }
    T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(begin + i); }
    ~vector() { _Tidy(); }
};
}

template<class T> __forceinline std::_Vector_iterator<T>::_Vector_iterator(T* p, std::vector<T>* owner)
{
    if (!(owner && owner->begin <= p && p <= owner->end)) _invalid_parameter_noinfo();
    container = owner;
    pointer = p;
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n) : std::vector<T>(n) {}
    void ReserveIfAboveSize(unsigned int n);
    static T s_default;
    T& operator[](unsigned int i) {
        if (i >= this->size()) return s_default;
        return std::vector<T>::operator[](i);
    }
};
}

class CProjectile {
public:
    virtual ~CProjectile();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void Update(float dt);
    int pad4[(0x444-4)/4];
    int state;
};

class CClientExoApp {
public:
    CProjectile* GetProjectileById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
void _invalid_parameter_noinfo();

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

template<class T> __forceinline T* Fill(T* out, unsigned int count, const T& value)
{
    for (; count > 0; --count, ++out) *out = value;
    return out;
}

__forceinline unsigned int ReadCurrent(const unsigned int* source, unsigned int& current)
{
    unsigned int value = *source;
    current = value;
    return value;
}

// FUNCTION: 0x00679D20
void CProjectileManager::Update(float dt)
{
    ECBase::ECDynArray<unsigned int> doomed(0);
    ECBase::ECList<unsigned int>* list = &active;
    doomed.ReserveIfAboveSize(list->GetDword_0x8());
    std::pair<std::_Tree_iterator<unsigned int>, bool> r;
    unsigned int* p = list->ListFrontOrDefault(&r);
    unsigned int cur;
    unsigned int id = ReadCurrent(p, cur);
    while (r.second != 0) {
        CProjectile* __restrict pr = g_clientExoApp->GetProjectileById(id);
        if (pr != 0) {
            if (pr->state != 0) {
                pr->Update(dt);
            }
            if (pr->state == 2) {
                doomed.push_back(&cur);
            }
        }
        else {
            if (doomed.size() < doomed.capacity()) {
                doomed.end = Fill(doomed.end, 1, id);
            } else {
                unsigned int* where = doomed.end;
                doomed.insert(std::_Vector_iterator<unsigned int>(where, &doomed), cur);
            }
        }
        p = list->GetNext_0xC(&r);
        id = *p;
        cur = id;
    }
    for (unsigned int i = 0;
         i < doomed.size();
         i = i + 1) {
        this->RemoveProjectile(doomed[i]);
    }
}
