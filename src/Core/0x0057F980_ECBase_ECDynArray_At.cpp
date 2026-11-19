struct PRCDownloadingContent;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class XMLBuilder;
}

namespace std {
template<class T> struct vector {
    static vector s_default;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    void* At(unsigned int index);
};
}

// FUNCTION: 0x0057F980
template<class T>
void* ECBase::ECDynArray<T>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &std::vector<GraphicsStructures::XMLBuilder*>::s_default;
}

template void* ECBase::ECDynArray<PRCDownloadingContent*>::At(unsigned int);
