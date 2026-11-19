namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    int pad0;
};
}

namespace std {
template<class T> class vector {
public:
    struct _Iter {
        void* cont;
        T* ptr;
    };
    _Iter erase(_Iter first, _Iter last);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    void Clear();
};
}

// FUNCTION: 0x005683F0
void ECBase::ECDynArray<Multithreading::SynchSafePointer<int> >::Clear()
{
    typedef std::vector<Multithreading::SynchSafePointer<int> > Vec;
    Multithreading::SynchSafePointer<int>* l = last;
    if (first > l) {
        _invalid_parameter_noinfo();
    }
    Multithreading::SynchSafePointer<int>* f = first;
    if (f > last) {
        _invalid_parameter_noinfo();
    }
    Vec::_Iter a;
    a.cont = this;
    a.ptr = f;
    Vec::_Iter b;
    b.cont = this;
    b.ptr = l;
    ((Vec*)this)->erase(a, b);
}
