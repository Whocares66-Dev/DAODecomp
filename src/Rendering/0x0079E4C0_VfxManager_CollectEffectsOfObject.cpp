extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { template<class T> class vector { public: void push_back(const T& value); }; }
class CCVisualEffect { public: char pad0[0x450]; int owner; int crustTarget; };
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned size() { return first == 0 ? 0 : (unsigned)(((int)last - (int)first) >> 2); }
    T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned i) { if (first && i < size()) return ElementAt(i); return s_default; }
};
template<class T> T ECDynArray<T>::s_default;
}
class VfxManager {
public:
    char pad0[0x48];
    ECBase::ECDynArray<CCVisualEffect*> effects;
    void CollectEffectsOfObject(int objectId, std::vector<CCVisualEffect*>* outVector);
};
// FUNCTION: 0x0079E4C0
void VfxManager::CollectEffectsOfObject(int objectId, std::vector<CCVisualEffect*>* outVector)
{
    for(unsigned i=0; i<effects.size(); ++i) {
        if(effects[i]->owner == objectId || effects[i]->crustTarget == objectId)
            outVector->push_back(effects[i]);
    }
}
