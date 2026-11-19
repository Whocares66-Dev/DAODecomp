namespace std {
template <class T>
struct vector {
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    int unk0C;
};

class EffectsManager {
public:
    static void AgeEffect(void* effect);
    void ForEachMatchingEffect(void* holder, void* filter, void* callback);
    void Update(void* param_2);
    void** applyHandlers;
    void** removeHandlers;
};

// FUNCTION: 0x007A1500
void EffectsManager::Update(void* param_2)
{
    EffectMatcherVector matcher(0);
    ForEachMatchingEffect(param_2, &matcher, AgeEffect);
}
