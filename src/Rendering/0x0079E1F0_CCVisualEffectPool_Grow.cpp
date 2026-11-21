class CCVisualEffect { public: int pad[0x460/4]; };
extern "C" void __cdecl _invalid_parameter_noinfo();
void* __cdecl operator_new(unsigned int size);
namespace std {
template<class T> struct vector {
    int unk0; T* first; T* last; T* end;
    void push_back(const T& value);
    void resize(unsigned int n);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;
    T& operator[](unsigned int i) { if (!(i < this->size())) _invalid_parameter_noinfo(); return this->first[i]; }
    T& Get(unsigned int i) { if (i < this->size()) return (*this)[i]; return s_default; }
};
}
class CCVisualEffectPool {
public:
    std::vector<void*> blocks;
    ECBase::ECDynArray<CCVisualEffect*> slots;
    unsigned int inUse;
    bool Grow(unsigned int n);
};
// FUNCTION: 0x0079E1F0
bool CCVisualEffectPool::Grow(unsigned int n) {
    if (n <= 1) n = 1;
    CCVisualEffect* p = (CCVisualEffect*)operator_new(n * sizeof(CCVisualEffect));
    if (!p) return false;
    blocks.push_back(p);
    unsigned int used = slots.size();
    slots.resize(used+n);
    for (unsigned int i=0; i<n; ++i, ++p)
        slots.Get(used+i)=p;
    return true;
}
