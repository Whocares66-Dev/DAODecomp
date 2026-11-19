namespace std {
template<class T> struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectMatcherVector : public std::vector<void*> {
public:
    int unk0C;
    EffectMatcherVector(unsigned int count);
};

class EffectsManager {
public:
    void RemoveAllEffectsAndDrop(void* holder);
    int ForEachMatchingEffect(void* holder, void* filter, void* callback);
    static int RemoveEffectAndDrop(void* holder, void* effect);
};

// FUNCTION: 0x007A1570
void EffectsManager::RemoveAllEffectsAndDrop(void* holder)
{
    EffectMatcherVector matches(0);
    ForEachMatchingEffect(holder, &matches, &EffectsManager::RemoveEffectAndDrop);
}
