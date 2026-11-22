// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"

namespace std { template<> void vector<SmartData::TokenPath>::_Destroy(SmartData::TokenPath*, SmartData::TokenPath*); }
namespace std { template<> __forceinline void allocator<SmartData::TokenPath>::deallocate(SmartData::TokenPath* p, unsigned int n) { __assume(p != 0); ::operator delete(p); } }

namespace {
struct Array18 { int a[18]; };
struct Array9 { int a[9]; };
// Own an insertion snapshot without changing TokenPath's published layout.
struct TokenPathCopy {
    std::wstring text;
    char storage[112];
#pragma auto_inline(off)
    __forceinline TokenPathCopy(const SmartData::TokenPath& o) : text(o.text) {
        SmartData::TokenPath* p = (SmartData::TokenPath*)this;
        *(Array18*)&p->unk1C[0] = *(const Array18*)&o.unk1C[0];
        *(Array9*)&p->unk1C[18] = *(const Array9*)&o.unk1C[18];
        p->unk1C[27] = o.unk1C[27];
    }
#pragma auto_inline(on)

};
}

// FUNCTION: 0x005C67A0 std::vector<SmartData::TokenPath>::_Insert_n
template<> void std::vector<SmartData::TokenPath>::_Insert_n(iterator _Where, size_type _Count, const SmartData::TokenPath& _Val)

		{	// insert _Count * _Val at _Where

 #if _HAS_ITERATOR_DEBUGGING
		if (_Where._Mycont != this
			|| _Where._Myptr < _Myfirst || _Mylast < _Where._Myptr)
			_DEBUG_ERROR("vector insert iterator outside range");
 #endif /* _HAS_ITERATOR_DEBUGGING */

		TokenPathCopy _Copy(_Val);
        const SmartData::TokenPath& _Tmp = *(const SmartData::TokenPath*)&_Copy;	// in case _Val is in sequence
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

			_TRY_BEGIN
			_Ptr = _Umove(_Myfirst, _VEC_ITER_BASE(_Where),
				_Newvec);	// copy prefix
			_Ptr = _Ufill(_Ptr, _Count, _Tmp);	// add new stuff
			_Umove(_VEC_ITER_BASE(_Where), _Mylast, _Ptr);	// copy suffix
			_CATCH_ALL
			_Destroy(_Newvec, _Ptr);
			this->_Alval.deallocate(_Newvec, _Capacity);
			_RERAISE;
			_CATCH_END

			_Count += size();
			if (_Myfirst != 0)
				{	// destroy and deallocate old array
				_Destroy(_Myfirst, _Mylast);
				this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
				}

 #if _HAS_ITERATOR_DEBUGGING
			this->_Orphan_all();
 #endif /* _HAS_ITERATOR_DEBUGGING */

			_Myend = _Newvec + _Capacity;
			_Mylast = _Newvec + _Count;
			_Myfirst = _Newvec;
			}
		else if ((size_type)(_Mylast - _VEC_ITER_BASE(_Where)) < _Count)
			{	// new stuff spills off end
			_Umove(_VEC_ITER_BASE(_Where), _Mylast,
				_VEC_ITER_BASE(_Where) + _Count);	// copy suffix

			_TRY_BEGIN
			_Ufill(_Mylast, _Count - (_Mylast - _VEC_ITER_BASE(_Where)),
				_Tmp);	// insert new stuff off end
			_CATCH_ALL
			_Destroy(_VEC_ITER_BASE(_Where) + _Count, _Mylast + _Count);
			_RERAISE;
			_CATCH_END

			_Mylast += _Count;

 #if _HAS_ITERATOR_DEBUGGING
			_Orphan_range(_Where._Myptr, _Mylast);
 #endif /* _HAS_ITERATOR_DEBUGGING */

			fill(_VEC_ITER_BASE(_Where), _Mylast - _Count,
				_Tmp);	// insert up to old end
			}
		else
			{	// new stuff can all be assigned
			pointer _Oldend = _Mylast;
			_Mylast = _Umove(_Oldend - _Count, _Oldend,
				_Mylast);	// copy suffix

 #if _HAS_ITERATOR_DEBUGGING
			_Orphan_range(_Where._Myptr, _Mylast);
 #endif /* _HAS_ITERATOR_DEBUGGING */

			_STDEXT _Unchecked_move_backward(_VEC_ITER_BASE(_Where), _Oldend - _Count,
				_Oldend);	// copy hole
			fill(_VEC_ITER_BASE(_Where), _VEC_ITER_BASE(_Where) + _Count,
				_Tmp);	// insert into hole
			}
		}

template void std::vector<SmartData::TokenPath>::insert(iterator, size_type, const SmartData::TokenPath&);

