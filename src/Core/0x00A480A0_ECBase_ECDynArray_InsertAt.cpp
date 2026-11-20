void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    void insert(volatile void* out, vector* self, T* pos, void* value);
    void push_back(void* value);
};
}
namespace ECBase {
struct Elem12 { int a, b, c; };
template<class T> class ECDynArray : public std::vector<T> {
public:
    int unk0;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    void InsertAt(void* value, unsigned index);
};
}
// FUNCTION: 0x00A480A0
template<class T> void ECBase::ECDynArray<T>::InsertAt(void* value, unsigned index)
{
    if (index < this->size()) {
        T* first = this->first;
        T* last = this->last;
        if (first > last) _invalid_parameter_noinfo();
        struct Pair { unsigned a; T* b; } local;
        local.b = first;
        T* pos = first + index;
        if (pos > this->last || pos < this->first) _invalid_parameter_noinfo();
        this->insert(&local.a, this, pos, value);
        return;
    }
    this->push_back(value);
}
template void ECBase::ECDynArray<ECBase::Elem12>::InsertAt(void*, unsigned);
