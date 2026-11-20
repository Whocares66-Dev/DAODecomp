struct OnlineRec24 { int pad[9]; };
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index);
    static T s_default;
};
template<class T> T ECDynArray<T>::s_default;
}
// FUNCTION: 0x004780F0
void* ECBase::ECDynArray<OnlineRec24>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}
