#include <memory>
#include <string.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
// VC8 vector subset; the insertion bodies preserve the compiler's reference-escape analysis.
namespace std {
template<class T, class A = allocator<T> > class vector;
template<class T, class A> class _Vector_const_iterator : public _Ranit<T, ptrdiff_t, const T*, const T&> {
public:
    typedef vector<T,A> _Myvec;
    typedef _Vector_const_iterator<T,A> _Myt;
    T* _Myptr;
    _Vector_const_iterator(T* p, const _Container_base* c) {
        if (!(c != 0 && ((_Myvec*)c)->_Myfirst <= p && p <= ((_Myvec*)c)->_Mylast)) _invalid_parameter_noinfo();
        this->_Mycont = c; _Myptr = p;
    }
    const T& operator*() const {
        if (this->_Mycont == 0) _invalid_parameter_noinfo();
        if (!(_Myptr < ((_Myvec*)this->_Mycont)->_Mylast)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
    _Myt& operator+=(ptrdiff_t n) {
        if (this->_Mycont == 0) _invalid_parameter_noinfo();
        if (!(_Myptr+n <= ((_Myvec*)this->_Mycont)->_Mylast && _Myptr+n >= ((_Myvec*)this->_Mycont)->_Myfirst)) _invalid_parameter_noinfo();
        _Myptr += n; return *this;
    }
    ptrdiff_t operator-(const _Myt& r) const {
        if (!(this->_Mycont != 0 && this->_Mycont == r._Mycont)) _invalid_parameter_noinfo();
        return _Myptr-r._Myptr;
    }
    bool operator!=(const _Myt& r) const {
        if (!(this->_Mycont != 0 && this->_Mycont == r._Mycont)) _invalid_parameter_noinfo();
        return _Myptr != r._Myptr;
    }
};
template<class T, class A> class _Vector_iterator : public _Vector_const_iterator<T,A> {
public:
    typedef _Vector_const_iterator<T,A> _Mybase;
    typedef _Vector_iterator<T,A> _Myt;
    _Vector_iterator(T* p, const _Container_base* c) : _Mybase(p,c) {}
    T& operator*() const { return (T&)**(_Mybase*)this; }
    _Myt& operator+=(ptrdiff_t n) { (*(_Mybase*)this) += n; return *this; }
    _Myt operator+(ptrdiff_t n) const { _Myt t=*this; return t+=n; }
    ptrdiff_t operator-(const _Mybase& r) const { return *(_Mybase*)this-r; }
    _Myt& operator-=(ptrdiff_t n) { return *this += -n; }
    _Myt operator-(ptrdiff_t n) const { _Myt t=*this; return t-=n; }
};
template<class T, class A> class _Vector_val : public _Container_base { public: A _Alval; };
template<class T, class A> class vector : public _Vector_val<T,A> {
public:
    typedef _Vector_iterator<T,A> iterator;
    T* _Myfirst; T* _Mylast; T* _Myend;
    iterator begin() { return iterator(_Myfirst, this); }
    iterator end() { return iterator(_Mylast, this); }
    T& back() { return *(end()-1); }
    typedef T _Ty;
    typedef T* pointer;
    typedef unsigned size_type;
    unsigned size() const { return _Myfirst==0 ? 0 : _Mylast-_Myfirst; }
    unsigned capacity() const { return _Myfirst==0 ? 0 : _Myend-_Myfirst; }
    unsigned max_size() const { return this->_Alval.max_size(); }
    static void _Xlen();
    void _Destroy(T* first,T* last) { std::_Destroy_range(first,last,this->_Alval); }
    template<class I> T* _Umove(I first,I last,T* out) { return stdext::_Unchecked_uninitialized_move(first,last,out,this->_Alval); }
    T* _Ufill(T* out,unsigned n,const T& value) {
        stdext::unchecked_uninitialized_fill_n(out,n,value,this->_Alval);
        return out+n;
    }
	void _Insert_n(iterator _Where,
		size_type _Count, const _Ty& _Val)
		{	// insert _Count * _Val at _Where

		_Ty _Tmp = _Val;	// in case _Val is in sequence
		size_type _Capacity = capacity();

		if (_Count == 0)
			;
		else if (max_size() - size() < _Count)
			_Xlen();	// result too long
		else if (_Capacity < size() + _Count)
			{	// not enough room, reallocate
			_Capacity = max_size() - _Capacity / 2 < _Capacity
				? 0 : _Capacity + _Capacity / 2;	// try to grow by 50%
			if (_Capacity < size() + _Count)
				_Capacity = size() + _Count;
			pointer _Newvec = this->_Alval.allocate(_Capacity);
			pointer _Ptr = _Newvec;

			try {
			_Ptr = _Umove(_Myfirst, _Where._Myptr,
				_Newvec);	// copy prefix
			_Ptr = _Ufill(_Ptr, _Count, _Tmp);	// add new stuff
			_Umove(_Where._Myptr, _Mylast, _Ptr);	// copy suffix
			} catch (...) {
			_Destroy(_Newvec, _Ptr);
			this->_Alval.deallocate(_Newvec, _Capacity);
			throw;
			}

			_Count += size();
			if (_Myfirst != 0)
				{	// destroy and deallocate old array
				_Destroy(_Myfirst, _Mylast);
				this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
				}

			_Myend = _Newvec + _Capacity;
			_Mylast = _Newvec + _Count;
			_Myfirst = _Newvec;
			}
		else if ((size_type)(_Mylast - _Where._Myptr) < _Count)
			{	// new stuff spills off end
			_Umove(_Where._Myptr, _Mylast,
				_Where._Myptr + _Count);	// copy suffix

			try {
			_Ufill(_Mylast, _Count - (_Mylast - _Where._Myptr),
				_Tmp);	// insert new stuff off end
			} catch (...) {
			_Destroy(_Where._Myptr + _Count, _Mylast + _Count);
			throw;
			}

			_Mylast += _Count;

			fill(_Where._Myptr, _Mylast - _Count,
				_Tmp);	// insert up to old end
			}
		else
			{	// new stuff can all be assigned
			pointer _Oldend = _Mylast;
			_Mylast = _Umove(_Oldend - _Count, _Oldend,
				_Mylast);	// copy suffix

			stdext::_Unchecked_move_backward(_Where._Myptr, _Oldend - _Count,
				_Oldend);	// copy hole
			fill(_Where._Myptr, _Where._Myptr + _Count,
				_Tmp);	// insert into hole
			}
		}

    __forceinline unsigned inlineSize() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    __forceinline unsigned inlineCapacity() const { return _Myfirst == 0 ? 0 : _Myend - _Myfirst; }
    T& operator[](unsigned i) {
        if (!(i < inlineSize())) _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
    void push_back(const T& v) {
        if (size()<capacity()) _Mylast=_Ufill(_Mylast,1,v);
        else insert(end(),v);
    }
    __declspec(noinline) iterator insert(iterator where, const T& value) {
        unsigned off=size()==0 ? 0 : where-begin();
        _Insert_n(where,1,value);
        return begin()+off;
    }
    iterator erase(iterator first, iterator last) {
        if (first != last) {
            T* p = stdext::unchecked_copy(last._Myptr, _Mylast, first._Myptr);
            std::_Destroy_range(p, _Mylast, this->_Alval);
            _Mylast = p;
        }
        return first;
    }
};
}
#include <Pathfinding/SearchEnvironment.h>
namespace Pathfinding {
class NodeWordTable { public: int pad0[9]; unsigned* NodeWordRef(unsigned node); };
class FineSearch : public NodeWordTable { public: int NodeState(unsigned node); void BuildPath(SearchEnvironment* environment, unsigned endNode, std::vector<unsigned>* outPath); };
}
using namespace Pathfinding;
__forceinline unsigned pathSize(std::vector<unsigned>* path) { return path->_Myfirst == 0 ? 0 : path->_Mylast - path->_Myfirst; }
__forceinline unsigned pathCapacity(std::vector<unsigned>* path) { return path->_Myfirst == 0 ? 0 : path->_Myend - path->_Myfirst; }
__forceinline void appendPath(std::vector<unsigned>* path, unsigned& node) {
    if (pathSize(path) < pathCapacity(path)) {
        unsigned* p = path->_Mylast;
        *p = node;
        path->_Mylast = p + 1;
    } else path->insert(path->end(), node);
}
__forceinline void tracePath(FineSearch* self, unsigned& endNode, std::vector<unsigned>* outPath) {
    unsigned node = endNode;
    unsigned* w = self->NodeWordRef(node);
    unsigned dc = (*w >> 26) & 15;
    unsigned q = dc / 3;
    endNode = (((q * 3 - dc) + 1 + node) & 0xffff) + (1 - q) * 0x10000 + (node & 0xffff0000);
    for (;;) {
        if (endNode == outPath->back()) break;
        outPath->push_back(endNode);
        if (self->NodeState(endNode) != 1) break;
        w = self->NodeWordRef(endNode);
        dc = (*w >> 26) & 15;
        q = dc / 3;
        endNode = (endNode & 0xffff0000) + ((((q * 3 - dc) + 1 + endNode) & 0xffff) + (1 - q) * 0x10000);
    }
}
// FUNCTION: 0x00A54EF0
void FineSearch::BuildPath(SearchEnvironment* environment, unsigned endNode, std::vector<unsigned>* outPath)
{
    outPath->push_back(endNode);
    tracePath(this, endNode, outPath);
    unsigned idx = 0;
    for (; idx < outPath->size(); ++idx) {
        if (environment->IsDoorCell((*outPath)[idx])) {
            endNode = (*outPath)[idx];
            if (endNode != 0xffffffff) {
                outPath->erase(outPath->begin(), outPath->end());
                appendPath(outPath, endNode);
            }
            break;
        }
    }
}

