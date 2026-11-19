extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T>
struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};

void _Sort(void** first, void** last, int ideal, int pred);
}

namespace Renderer {
class LightGroup {
public:
    void Sort();
    std::vector<void*> indices;
};
}

// FUNCTION: 0x0046AE60
void Renderer::LightGroup::Sort()
{
    union { unsigned char c; int i; } flag;
    void** lastp = indices._Mylast;
    flag.c = 0;
    if (indices._Myfirst > lastp) {
        _invalid_parameter_noinfo();
    }
    void** firstp = indices._Myfirst;
    if (firstp > indices._Mylast) {
        _invalid_parameter_noinfo();
    }
    std::_Sort(firstp, lastp, (int)(lastp - firstp), flag.i);
}
