#include <xhash>
#include <string>
namespace stdext {
template<class _Kty,	// key type
	class _Ty,	// mapped type
	class _Tr,	// comparator predicate type
	class _Alloc,	// actual allocator type (should be value allocator)
	bool _Mfl>	// true if multiple equivalent keys are permitted
	class _Hmap_traits
		: public _STD _Container_base
	{	// traits required to make _Hash behave like a map
public:
	typedef _Kty key_type;
	typedef _STD pair<const _Kty, _Ty> value_type;
	typedef _Tr key_compare;
	typedef typename _Alloc::template rebind<value_type>::other
		allocator_type;

 #if _HAS_IMMUTABLE_SETS
	typedef _POINTER_X(value_type, allocator_type) _ITptr;
	typedef _REFERENCE_X(value_type, allocator_type) _IReft;
 #endif /* _HAS_IMMUTABLE_SETS */

	enum
		{	// make multi parameter visible as an enum constant
		_Multi = _Mfl};

	_Hmap_traits()
		: comp()
		{	// construct with default comparator
		}

	_Hmap_traits(const _Tr& _Traits)
		: comp(_Traits)
		{	// construct with specified comparator
		}

	class value_compare
		: public _STD binary_function<value_type, value_type, bool>
		{	// functor for comparing two element values
		friend class _Hmap_traits<_Kty, _Ty, _Tr, _Alloc, _Mfl>;

	public:
		bool operator()(const value_type& _Left,
			const value_type& _Right) const
			{	// test if _Left precedes _Right by comparing just keys
			return (comp(_Left.first, _Right.first));
			}

		value_compare(const key_compare& _Traits)
			: comp(_Traits)
			{	// construct with specified predicate
			}

	protected:
		key_compare comp;	// the comparator predicate for keys
		};

	static const _Kty& _Kfn(const value_type& _Val)
		{	// extract key from element value
		return (_Val.first);
		}

	_Tr comp;	// the comparator predicate for keys
	};

template<class K, class V, class Tr = hash_compare<K, std::less<K> >, class Alloc = std::allocator<std::pair<const K,V> > >
class hash_map : public _Hash<_Hmap_traits<K,V,Tr,Alloc,false> > {
public:
 typedef _Hash<_Hmap_traits<K,V,Tr,Alloc,false> > base;
 typedef typename base::iterator iterator;
 __declspec(noinline) iterator find(const K& key);
};
template<class K,class V,class Tr,class Alloc>
typename hash_map<K,V,Tr,Alloc>::iterator hash_map<K,V,Tr,Alloc>::find(const K& key) { return this->lower_bound(key); }
}
template<class T> class StringMap { public:
 stdext::hash_map<std::wstring,T> map; std::wstring name; T defaultValue;
 T* FindOrDefault(const std::wstring& key);
};
// FUNCTION: 0x00680000
template<class T> T* StringMap<T>::FindOrDefault(const std::wstring& key) {
 if (!map.empty()) { typename stdext::hash_map<std::wstring,T>::iterator it = map.find(key); if (it != map.end()) return &it->second; }
 return &defaultValue;
}
template class StringMap<int>;

