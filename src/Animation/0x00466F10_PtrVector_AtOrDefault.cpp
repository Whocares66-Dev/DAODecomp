extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct PtrVec {
    void* firstIter;
    void** first;
    void** last;
    void** endp;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void*& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    void** AtOrDefault(unsigned int index);
};

namespace PtrVector_AtOrDefault { extern void* s_default; }
void* PtrVector_AtOrDefault::s_default;

// FUNCTION: 0x00466F10
void** PtrVec::AtOrDefault(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &PtrVector_AtOrDefault::s_default;
}
