namespace std {
struct _Nonscalar_ptr_iterator_tag {};
struct _Scalar_ptr_iterator_tag {};

template<class _T1, class _T2>
struct _Ptr_cat_helper {
    typedef _Nonscalar_ptr_iterator_tag _Ptr_cat;
};

template<class _Ty>
struct _Ptr_cat_helper<_Ty**, _Ty**> {
    typedef _Scalar_ptr_iterator_tag _Ptr_cat;
};

template<class _T1, class _T2> inline
typename _Ptr_cat_helper<_T1, _T2>::_Ptr_cat _Ptr_cat(_T1&, _T2&)
{
    typename _Ptr_cat_helper<_T1, _T2>::_Ptr_cat _Cat;
    return (_Cat);
}

template<class _Ty> inline
void _Destroy(_Ty *_Ptr)
{
    (_Ptr)->~_Ty();
}

template<class _Ty>
class allocator {
public:
    typedef _Ty* pointer;
    void destroy(pointer _Ptr) { _Destroy(_Ptr); }
};

template<class _Alloc> inline
void _Destroy_range(typename _Alloc::pointer _First, typename _Alloc::pointer _Last, _Alloc& _Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_First)
        _Al.destroy(_First);
}

template<class _Alloc> inline
void _Destroy_range(typename _Alloc::pointer _First, typename _Alloc::pointer _Last, _Alloc& _Al, _Scalar_ptr_iterator_tag)
{
}

template<class _Alloc> inline
void _Destroy_range(typename _Alloc::pointer _First, typename _Alloc::pointer _Last, _Alloc& _Al)
{
    _Destroy_range(_First, _Last, _Al, _Ptr_cat(_First, _Last));
}

template<class _Ty, class _Ax = allocator<_Ty> >
class vector {
public:
    typedef typename _Ax::pointer pointer;
    _Ax _Alval;
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;

    unsigned int size() const
    {
        unsigned n = (_Myfirst == 0 ? 0 : _Mylast - _Myfirst); unsigned short m = (unsigned short)(unsigned)_Mylast; return n;
    }
    bool empty() const
    {
        return (size() == 0);
    }
    void pop_back()
    {
        if (!empty())
        {
            _Destroy(_Mylast - 1, _Mylast);
            --_Mylast;
        }
    }
    void resize(unsigned int _Newsize)
    {
        resize(_Newsize, _Ty());
    }
    void resize(unsigned int _Newsize, _Ty _Val)
    {
        if (size() < _Newsize)
            _Insert_n(_Mylast, _Newsize - size(), _Val);
        else if (_Newsize < size())
            erase(_Myfirst + _Newsize, _Mylast);
    }
    void _Insert_n(pointer _Where, unsigned int _Count, const _Ty& _Val);
    void erase(pointer _First, pointer _Last)
    {
        if (_First != _Last)
        {
            pointer _Ptr = _First;
            _Destroy(_Ptr, _Mylast);
            _Mylast = _Ptr;
        }
    }
    void _Destroy(pointer _First, pointer _Last)
    {
        _Destroy_range(_First, _Last, this->_Alval);
    }
};
}

namespace GUI {

class CharGenMorphConfig {
public:
    void HandleEndElement(void* name);
    std::vector<void*> ptrs0;
};
}

// FUNCTION: 0x007FF990
void GUI::CharGenMorphConfig::HandleEndElement(void* name)
{
    if (!ptrs0.empty())
        ptrs0.pop_back();
}



