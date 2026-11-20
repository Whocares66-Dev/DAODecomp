namespace CCModule { struct TagIndexEntry { int pad[0x22]; }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void* At(unsigned int i);
};
}
// FUNCTION: 0x005FE5E0
void* ECBase::ECDynArray<CCModule::TagIndexEntry>::At(unsigned int i) {
    if (i < size())
        return &(*this)[i];
    return &s_default;
}
