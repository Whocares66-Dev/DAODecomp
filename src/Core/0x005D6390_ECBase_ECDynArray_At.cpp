extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {

struct Pair {
    int pad[14];
};

class ECDynArray {
public:
    void* At(unsigned int index);
    int pad0;
    Pair* first;
    Pair* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    Pair& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    static Pair s_default;
};

}

// FUNCTION: 0x005D6390
void* ECBase::ECDynArray::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
