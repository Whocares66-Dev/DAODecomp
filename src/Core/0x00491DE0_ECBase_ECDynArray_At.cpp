extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
struct LockerDownloadRequest {
    int pad[18];
};

template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    int pad0;
    T* first;
    T* last;
    static T s_default;
};
}

// FUNCTION: 0x00491DE0
void* ECBase::ECDynArray<ECBase::LockerDownloadRequest>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
