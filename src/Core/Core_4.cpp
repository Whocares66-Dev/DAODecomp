#include <vector>

void __cdecl _invalid_parameter_noinfo();

struct InsertResult {
    int first;
    int last;
    char flag;
};

class Core {
public:
    int pad0[11];
    void* InsertedValue(void* insertResult);
};

namespace Multithreading { template<class T> class SynchSafePointer { public: T* a; T* b; void Release(); ~SynchSafePointer() { Release(); } SynchSafePointer& operator=(const SynchSafePointer&); }; }
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: void erase_at(unsigned int index); }; }

// From src/Core/0x004CD610_Core_InsertedValue.cpp
// FUNCTION: 0x004CD610
void* Core::InsertedValue(void* insertResult)
{
    InsertResult* r = (InsertResult*)insertResult;
    if (r->flag != 0) {
        if (r->first == 0) {
            _invalid_parameter_noinfo();
        }
        if (r->last == ((int*)r->first)[1]) {
            _invalid_parameter_noinfo();
        }
        return (void*)(r->last + 0xc);
    }
    return (void*)((char*)this + 0x2c);
}

// From src/Core/0x00847E80_Core_VectorEraseAt.cpp
// FUNCTION: 0x00847E80
template<class T> void ECBase::ECDynArray<T>::erase_at(unsigned int index) {
 if (index < this->size()) this->erase(this->begin() + index, this->begin() + index + 1);
}
template class ECBase::ECDynArray<Multithreading::SynchSafePointer<int> >;
