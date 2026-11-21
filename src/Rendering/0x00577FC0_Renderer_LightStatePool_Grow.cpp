namespace Renderer { class LightState { public: int pad[0x220/4]; }; }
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
namespace Renderer { class LightStatePool {
public:
    std::vector<void*> items;
    ECBase::ECDynArray<LightState*> freeList;
    unsigned int unk20;
    bool Grow(unsigned int n);
}; }
// FUNCTION: 0x00577FC0
bool Renderer::LightStatePool::Grow(unsigned int n) {
    if (n <= 1) n = 1;
    LightState* p = (LightState*)operator_new(n * sizeof(LightState));
    if (!p) return false;
    items.push_back(p);
    unsigned int used = freeList.size();
    freeList.resize(used+n);
    for (unsigned int i=0; i<n; ++i, ++p)
        freeList.Get(used+i)=p;
    return true;
}
