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

namespace Core {
template<class T> struct VectorAtOrDefault { static void* s_default; };
}
template<class T> void* Core::VectorAtOrDefault<T>::s_default;

// FUNCTION: 0x004F8DC0
void** PtrVec::AtOrDefault(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return (void**)&Core::VectorAtOrDefault<void*>::s_default;
}
