void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class A, class B, class C> class Attribute {
public:
    Attribute(const T& value = T());
    Attribute(const Attribute& o) : pad0(o.pad0), pad1(o.pad1), pad2(o.pad2), pad3(o.pad3) {}
    ~Attribute();
    int pad0, pad1, pad2, pad3;
};
}

typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrU;
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrI;

namespace std {
template<class T> inline void swap(T& l, T& r) { T tmp = l; l = r; r = tmp; }
template<class T> class allocator {
public:
};
template<class T, class U> inline bool operator==(const allocator<T>&, const allocator<U>&) { return true; }
template<class T> class vector {
public:
    struct iterator {
        const vector* _Mycont;
        T* _Myptr;
        iterator(T* p, const vector* c) {
            if (!(c == 0 || (c->_Myfirst <= p && p <= c->_Mylast))) _invalid_parameter_noinfo();
            _Mycont = c;
            _Myptr = p;
        }
    };
    vector() { _Buy(0); }
    unsigned int max_size() const { return 0x0fffffff; }
    void _Xlen() const;
    T* allocate(unsigned int n);
    bool _Buy(unsigned int cap) {
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
        if (cap == 0)
            return false;
        else if (max_size() < cap)
            _Xlen();
        else {
            _Myfirst = allocate(cap);
            _Mylast = _Myfirst;
            _Myend = _Myfirst + cap;
        }
        return true;
    }
    ~vector() { _Tidy(); }
    iterator begin() { return iterator(_Myfirst, this); }
    iterator end() { return iterator(_Mylast, this); }
    unsigned int size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    bool empty() const { return size() == 0; }
    iterator erase(iterator first, iterator last);
    void clear() { erase(begin(), end()); }
    void resize(unsigned int n) { resize(n, T()); }
    void resize(unsigned int n, T val);
    vector(const vector& r);
    vector& operator=(const vector& r);
    void swap(vector& r) {
        if (_Alval == r._Alval) {
            std::swap(_Myfirst, r._Myfirst);
            std::swap(_Mylast, r._Mylast);
            std::swap(_Myend, r._Myend);
        } else {
            vector ts = *this;
            *this = r;
            r = ts;
        }
    }
    void _Tidy();
    allocator<T> _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}

// FUNCTION: 0x005E3D80
void ECBase::ECDynArray<AttrI>::Clear(bool release)
{
    if (release) {
        this->clear();
        std::vector<AttrI>().swap(*this);
    }
    else if (!this->empty()) {
        this->resize(0);
    }
}

