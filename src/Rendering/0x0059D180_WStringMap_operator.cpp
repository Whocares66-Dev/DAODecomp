// Candidate for 0x0059D180 WStringMap<Gff4::FlatRef>::operator[]. Check: python
// tools/daocheck.py <this file> The body is VC8's std::map::operator[] written
// out (the original has it inlined, probably by LTCG, with the wstring copy
// ctor/dtor left out of line: declared as explicit specializations so they are
// called).
#include <string>
#include "Gff4/FlatRef.h" // verified class header (tools/adopt.py)

namespace std {
template <>
basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(
    const basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >
        &right);
template <>
basic_string<wchar_t, char_traits<wchar_t>,
             allocator<wchar_t> >::~basic_string();
} // namespace std

#include <xtree>

namespace std {
template <class _Kty,   // key type
          class _Ty,    // mapped type
          class _Pr,    // comparator predicate type
          class _Alloc, // actual allocator type (should be value allocator)
          bool _Mfl>    // true if multiple equivalent keys are permitted
class _Tmap_traits : public _Container_base { // traits required to make _Tree
                                              // behave like a map
public:
  typedef _Kty key_type;
  typedef pair<const _Kty, _Ty> value_type;
  typedef _Pr key_compare;
  typedef typename _Alloc::template rebind<value_type>::other allocator_type;
  typedef _POINTER_X(value_type, allocator_type) _ITptr;
  typedef _REFERENCE_X(value_type, allocator_type) _IReft;
  enum { // make multi parameter visible as an enum constant
    _Multi = _Mfl
  };

  _Tmap_traits() : comp() { // construct with default comparator
  }

  _Tmap_traits(_Pr _Parg) : comp(_Parg) { // construct with specified comparator
  }

  class value_compare : public binary_function<value_type, value_type,
                                               bool> { // functor for comparing
                                                       // two element values
    friend class _Tmap_traits<_Kty, _Ty, _Pr, _Alloc, _Mfl>;

  public:
    bool operator()(const value_type &_Left,
                    const value_type &_Right)
        const { // test if _Left precedes _Right by comparing just keys
      return (comp(_Left.first, _Right.first));
    }

    value_compare(key_compare _Pred)
        : comp(_Pred) { // construct with specified predicate
    }

  protected:
    key_compare comp; // the comparator predicate for keys
  };

  static const _Kty &
  _Kfn(const value_type &_Val) { // extract key from element value
    return (_Val.first);
  }

  _Pr comp; // the comparator predicate for keys
};

template <class K, class V, class Compare = less<K>,
          class Alloc = allocator<pair<const K, V> > >
class map : public _Tree<_Tmap_traits<K, V, Compare, Alloc, false> > {
public:
  typedef _Tree<_Tmap_traits<K, V, Compare, Alloc, false> > _Base;
  typedef typename _Base::_Nodeptr _Nodeptr;
  // The executable's lower_bound returns its node directly.
  _Nodeptr lower_bound(const K &key) const;
};
} // namespace std

template <class T> class WStringMap : public std::map<std::wstring, T> {
public:
  typedef std::map<std::wstring, T> _Base;
  WStringMap(T defaultValue);
  T *operator[](const std::wstring &key);
  std::wstring name;
  T defaultValue;
};

template <class T> inline T MapDefaultValue() { return T(); }

template <> inline Gff4::FlatRef MapDefaultValue<Gff4::FlatRef>() {
  Gff4::FlatRef value;
  value.file = 0;
  return value;
}

// FUNCTION: 0x0059D180
template <class T> T *WStringMap<T>::operator[](const std::wstring &key) {
  typename _Base::iterator where(this->lower_bound(key), this);
  if (where == this->end() || this->comp(key, this->_Key(where._Mynode())))
    where = this->insert(where,
                         typename _Base::value_type(key, MapDefaultValue<T>()));
  return &where->second;
}

template Gff4::FlatRef *
WStringMap<Gff4::FlatRef>::operator[](const std::wstring &);
