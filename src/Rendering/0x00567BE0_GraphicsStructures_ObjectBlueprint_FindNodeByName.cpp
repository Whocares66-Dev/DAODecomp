// Minimal VC8 checked vector declarations and accessors used by ECDynArray.
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector;
template<class T> class _Vector_const_iterator {
public:
    const vector<T>* _Mycont;
    T* _Myptr;
    _Vector_const_iterator(T* p, const vector<T>* v) {
        if (!(v != 0 && v->_Myfirst <= p && p <= v->_Mylast)) _invalid_parameter_noinfo();
        _Mycont = v;
        _Myptr = p;
    }
    T& operator*() const {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->_Mylast)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
    _Vector_const_iterator& operator+=(int n) {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr+n <= _Mycont->_Mylast && _Myptr+n >= _Mycont->_Myfirst)) _invalid_parameter_noinfo();
        _Myptr += n;
        return *this;
    }
};
template<class T> class _Vector_iterator : public _Vector_const_iterator<T> {
public:
    _Vector_iterator(T* p, const vector<T>* v) : _Vector_const_iterator<T>(p,v) {}
    T& operator*() const { return **(_Vector_const_iterator<T>*)this; }
    _Vector_iterator& operator+=(int n) { (*(_Vector_const_iterator<T>*)this) += n; return *this; }
    _Vector_iterator& operator-=(int n) { return *this += -n; }
    _Vector_iterator operator-(int n) const { _Vector_iterator tmp=*this; return tmp -= n; }
};
template<class T> class vector {
public:
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    typedef _Vector_iterator<T> iterator;
    iterator begin() { return iterator(_Myfirst,this); }
    iterator end() { return iterator(_Mylast,this); }
    unsigned size() const { return _Myfirst==0 ? 0 : _Mylast-_Myfirst; }
    bool empty() const { return size()==0; }
    T& front() { return *begin(); }
    T& back() { return *(end()-1); }
    void push_back(const T&);
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* Begin() { return !this->empty() ? &this->front() : 0; }
    T* End() { return !this->empty() ? &this->back()+1 : 0; }
};
}

namespace ECBase { class ECString { public: bool operator==(const ECString&); }; }
namespace std { template<class T> struct list { int pad[4]; ~list() throw(); void push_back(const T&); }; }
namespace Core { template<class T> class ListQueue : public std::list<T> { public: ListQueue(int); T PopFront(); }; }
namespace GraphicsStructures {
class ObjectNodeBlueprint { public:
 ECBase::ECString* GetName();
 int pad0[0xf8/4];
 ECBase::ECDynArray<ObjectNodeBlueprint*> children;
};
class ObjectBlueprint { public:
 int pad0[0x44/4]; ObjectNodeBlueprint* rootNodeBlueprint;
 ObjectNodeBlueprint* FindNodeByName(const ECBase::ECString& name);
};
}
// FUNCTION: 0x00567BE0
GraphicsStructures::ObjectNodeBlueprint* GraphicsStructures::ObjectBlueprint::FindNodeByName(const ECBase::ECString& name) {
 Core::ListQueue<ObjectNodeBlueprint*> queue(0);
 ObjectNodeBlueprint* node = rootNodeBlueprint;
 while(node) {
  if(node->GetName()->operator==(name)) return node;
  ECBase::ECDynArray<ObjectNodeBlueprint*>& children=node->children;
  for(ObjectNodeBlueprint** it=children.Begin(); it!=children.End(); ++it)
   queue.push_back(*it);
  node=queue.PopFront();
 }
 return 0;
}
