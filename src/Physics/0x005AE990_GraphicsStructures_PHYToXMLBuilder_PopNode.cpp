namespace std {
template<class T>
class vector {
public:
    unsigned first;
    unsigned second;
    unsigned last;
    void resize(int newSize);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[8];
    std::vector<void*> nodes8;
    int unk14;
    int unk18;
    int PopNode();
};
}

// FUNCTION: 0x005AE990
int GraphicsStructures::PHYToXMLBuilder::PopNode()
{
    std::vector<void*>* v = &nodes8;
    struct { unsigned a; unsigned b; } volatile tmp;
    unsigned last = v->last;
    if (v->second > last) {
        _invalid_parameter_noinfo();
    }
    tmp.b = last;
    if (last <= v->second) {
        _invalid_parameter_noinfo();
    }
    unsigned p = last - 4;
    if (p >= v->last) {
        _invalid_parameter_noinfo();
    }
    void* e = *(void**)p;
    typedef void (__stdcall *DelFn)(void*);
    DelFn f = (DelFn)((*(void***)e)[2]);
    f(e);
    unsigned sec = v->second;
    int cnt;
    if (sec == 0) {
        cnt = 0;
    } else {
        cnt = (int)(v->last - sec) >> 2;
    }
    int n = cnt - 1;
    v->resize(n);
    return n;
}
