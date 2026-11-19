class AbilityInstance;

namespace std {
template<class T> struct list {
    void push_back(const T& v);
};
}

class Destroyer {
public:
    template<class T>
    class DestroyerHelper {
    public:
        DestroyerHelper(T* i) : instance(i) {}
        virtual void Destroy();
        T* instance;
    };

    std::list<void*> helpers;
    void AddAbilityInstance(AbilityInstance* instance);
    __forceinline void Add(void* h) { helpers.push_back(h); }
};

// FUNCTION: 0x0062CF10
void Destroyer::AddAbilityInstance(AbilityInstance* instance)
{
    Add(new DestroyerHelper<AbilityInstance>(instance));
}
