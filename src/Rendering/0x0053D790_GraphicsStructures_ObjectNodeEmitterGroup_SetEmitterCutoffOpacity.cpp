void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    virtual void unk0();
    T* first;
    T* last;
    T* limit;
    T* end();
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T* begin() {
        if (size() > 0) {
            T* p = first;
            if (p > last) _invalid_parameter_noinfo();
            if (p >= last) _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }
};
}
namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    int pad0[0x4e0/4];
    float cutoffOpacity;
};
class ObjectNodeEmitterGroup {
public:
    void SetEmitterCutoffOpacity(float opacity);
    int pad0[0x240/4];
    std::vector<ObjectNodeEmitter*> emitters;
};
}
// FUNCTION: 0x0053D790
void GraphicsStructures::ObjectNodeEmitterGroup::SetEmitterCutoffOpacity(float opacity)
{
    ObjectNodeEmitter** endp = emitters.end();
    ObjectNodeEmitter** p = emitters.begin();
    for (; p != endp; ++p) (*p)->cutoffOpacity = opacity;
}

