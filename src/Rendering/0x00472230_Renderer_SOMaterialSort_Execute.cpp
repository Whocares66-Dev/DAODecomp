void __cdecl _invalid_parameter_noinfo();

namespace Renderer {

struct SOMaterialSortLess {
    char unk0;
};

class SOMaterialSort {
public:
    void Execute(void* nodes);
};

struct SOMaterialSortNodes {
    int unk0;
    void** first;
    void** last;
};

}

namespace std {
template<class T, class D, class P>
void _Sort(T first, T last, D count, P pred);
}

// FUNCTION: 0x00472230
void Renderer::SOMaterialSort::Execute(void* nodes)
{
    Renderer::SOMaterialSortNodes* n = (Renderer::SOMaterialSortNodes*)nodes;
    Renderer::SOMaterialSortLess pred;
    void** last;
    void** first;
    pred.unk0 = 0;
    last = n->last;
    if (n->first > last) {
        _invalid_parameter_noinfo();
    }
    first = n->first;
    if (first > n->last) {
        _invalid_parameter_noinfo();
    }
    std::_Sort(first, last, ((int)last - (int)first) >> 2, pred);
}
