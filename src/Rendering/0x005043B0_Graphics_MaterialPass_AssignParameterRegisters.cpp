#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

#include "Graphics/IMemoryFootprint.h"

namespace std {
template<class T> struct char_traits;
template<class T> class allocator;
template<class T, class Traits, class Alloc> class basic_string;
typedef basic_string<char, char_traits<char>, allocator<char> > string;

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        return first ? (unsigned)(last - first) : 0;
    }
    __forceinline T& At(unsigned i) {
        if (first && i < size()) {
            unsigned n = size();
            switch (unsigned(i < n)) {
            case 0: _invalid_parameter_noinfo(); break;
            }
            T* data = first;
            _ReadBarrier();
            return data[i];
        }
        return s_default;
    }
};
}

namespace Graphics {
// AssignParameterRegisters consumes the integer result of virtual slot 0x18.
class MaterialParam : public IMemoryFootprint {
public:
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual std::string GetSamplerName() const;
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver) = 0;
    virtual int vf18() = 0;

    unsigned int nameId;
    unsigned int unk8;
    unsigned int unkC;
    unsigned short s10, s12, s14;
    unsigned short s16, s18, s1A;
    unsigned char flag1C, flag;
    int usage;
};

class MaterialPass : public IMemoryFootprint {
public:
    static void __stdcall AssignParameterRegisters(std::vector<MaterialParam*>* volatile parameters, unsigned int* offset, bool vertex);
};
}

// FUNCTION: 0x005043B0
void __stdcall Graphics::MaterialPass::AssignParameterRegisters(std::vector<MaterialParam*>* volatile parameters, unsigned int* offset, bool vertex)
{
    std::vector<MaterialParam*>* list = parameters;
    unsigned int i = 0;
    unsigned int count;
    volatile unsigned int& countSlot = count;
    if (list->first == 0) {
        countSlot = 0;
    } else {
        countSlot = (unsigned int)(list->last - list->first);
    }
    if (i < count) {
        do {
            MaterialParam* parameter = list->At(i);
            bool unused;
            if (vertex) {
                unused = parameter->unk8 == 0;
            } else {
                unused = parameter->unkC == 0;
            }
            if (!unused) {
                unsigned int registerCount;
                if (vertex) {
                    registerCount = parameter->s14;
                } else {
                    registerCount = parameter->s1A;
                }
                switch (parameter->vf18()) {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6: {
                    unsigned int firstRegister = *offset;
                    *offset = firstRegister + registerCount;
                    list = parameters;
                    if (vertex) {
                        parameter->s10 = (unsigned short)firstRegister;
                    } else {
                        parameter->s16 = (unsigned short)firstRegister;
                    }
                    break;
                }
                default:
                    list = parameters;
                    break;
                }
            }
        } while (++i < count);
    }
}
