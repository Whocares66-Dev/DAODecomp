#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
extern int DAT_00c313c4;

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int n);
    unsigned int size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    __forceinline T& operator[](unsigned int i) {
        T* p;
        if (i < size()) {
            if (i >= size()) _invalid_parameter_noinfo();
            p = &_Myfirst[i];
            _ReadWriteBarrier();
        } else {
            p = (T*)&DAT_00c313c4;
        }
        return *p;
    }
    int unk0;
    T* _Myfirst;
    T* _Mylast;
};
}

namespace Animation {
class AnimationTree {
public:
    void* GetNodeName(unsigned int index);
    bool GetNodeNames(std::vector<void*>* outVector);
private:
    char pad0[0x10];
    int unk10;
    int unk14;
    int* unk18;
    unsigned int unk1C;
};
}

// FUNCTION: 0x008128E0
bool Animation::AnimationTree::GetNodeNames(std::vector<void*>* outVector)
{
    outVector->resize(unk1C);
    for (unsigned int index = 0; index < unk1C; ++index) {
        void** dst = &(*outVector)[index];
        void* n = GetNodeName(index);
        *dst = n;
    }
    return true;
}
