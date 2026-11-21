namespace ECBase { class ECString; }

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void*);
    ~SynchSafePointer() { Release(); }
    void Release();
    T* target;
    unsigned char weak;
};
}
class ResourceHandle : public Multithreading::SynchSafePointer<int> {
public:
    ResourceHandle() : Multithreading::SynchSafePointer<int>(0) {}
    ResourceHandle& operator=(const ResourceHandle&);
};
namespace GUI { namespace HeadPreset {
struct ModelWeight { ResourceHandle handle; float weight; ModelWeight() : weight(0.0f) {} };
} }
namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c();
    virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c();
    virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c();
    virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c();
    virtual void f90(); virtual ResourceHandle GetMorph(const ECBase::ECString&); virtual void f98(); virtual ResourceHandle GetMorph2(const ECBase::ECString&);
};
}
namespace std { template<class T> class vector { public: void push_back(const T&); void erase(unsigned int); void* allocator; T* first; T* last; T* end; }; }
namespace ECBase { class ECString { public: char pad0[0x14]; unsigned length; }; template<class T> class ECDynArray : public std::vector<T> { public: T* At(unsigned int); static T s_default;
    __forceinline unsigned size() const { if (!this->first) return 0; return this->last - this->first; }
    __forceinline const T& ElementAt(unsigned i) const { if (!(i < size())) _invalid_parameter_noinfo(); return this->first[i]; }
    __forceinline const T& At(unsigned i) const { if (this->first && i < size()) return ElementAt(i); return s_default; } }; }
namespace GUI {
struct PaperdollData { char pad0[0x20]; ECBase::ECDynArray<HeadPreset::ModelWeight> weights; };
class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    static const float s_morphWeightThreshold;
    int FindMorphTarget(const ECBase::ECString&);
    void SetMorphTargetWeight(const ECBase::ECString&, float, bool);
};
}
const float GUI::GUIPaperdoll::s_morphWeightThreshold = 0.0010000000474974513f;

// FUNCTION: 0x00807D10
void GUI::GUIPaperdoll::SetMorphTargetWeight(const ECBase::ECString& name, float weight, bool add)
{
    if (name.length) {
        int index = FindMorphTarget(name);
        if (index < 0) {
            HeadPreset::ModelWeight mw;
            mw.handle = GraphicsStructures::GraphicsStructuresManager::Get()->GetMorph(name);
            if (!mw.handle.target) {
                mw.handle = GraphicsStructures::GraphicsStructuresManager::Get()->GetMorph2(name);
                if (!mw.handle.target) return;
            }
            PaperdollData* data; ECBase::ECDynArray<HeadPreset::ModelWeight>* a; HeadPreset::ModelWeight* first;
            data=field_0x1E4; a=&data->weights; first=a->first;
            if (!first) index=0; else index=a->last-first;
            a->push_back(mw);
        }
        HeadPreset::ModelWeight* p = field_0x1E4->weights.At(index);
        if (add) { p = (HeadPreset::ModelWeight*)&p->weight; *(float*)p += weight; } else p->weight = weight;
        ECBase::ECDynArray<HeadPreset::ModelWeight>& a = field_0x1E4->weights;
        const HeadPreset::ModelWeight* q = &((const ECBase::ECDynArray<HeadPreset::ModelWeight>&)a).At(index);
        if (q->weight > -0.0010000000474974513f) { HeadPreset::ModelWeight* r = field_0x1E4->weights.At(index); if (r->weight < s_morphWeightThreshold) field_0x1E4->weights.erase(index); }
    }
}



