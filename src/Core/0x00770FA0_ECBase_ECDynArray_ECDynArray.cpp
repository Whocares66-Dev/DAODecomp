namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    T* first;
    T* last;
    T* end;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void DeleteAll(bool freeStorage);
    ~ECDynArray();
    static T s_default;
};
}

// FUNCTION: 0x00770FA0
ECBase::ECDynArray<void*>::~ECDynArray()
{
    DeleteAll(false);
}
