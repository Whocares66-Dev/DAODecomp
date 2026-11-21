namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    int pad0[0x4dc / 4];
    unsigned char unk4DC;
    __forceinline void MarkForClear() { unk4DC = 1; }
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> struct vector {
    T* first;
    T* last;
    T* cap;
    static T s_default;
    __forceinline int count() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < (unsigned int)count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline T* At(unsigned int index) {
        if (this->first != 0) {
            if (index < (unsigned int)this->count()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
};
}
namespace GraphicsStructures {
class Object {
public:
    void ClearEmittersOnNextUpdate();
private:
    int pad0[0x9c / 4];
    ECBase::ECDynArray<ObjectNodeEmitter*> emitters;
};
}

// FUNCTION: 0x005482C0
void GraphicsStructures::Object::ClearEmittersOnNextUpdate()
{
    unsigned int count = emitters.count();
    unsigned int i = 0;
    if (i < count) {
        do {
            (*emitters.At(i))->MarkForClear();
            ++i;
        } while (i < count);
    }
}
