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
namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual int GetNodeType();
    int pad0[3];
    ECBase::ECDynArray<ObjectNode*> children;
};
class Object {
public:
    unsigned GetSnapToPointCount();
private:
    int pad0[0x50/4];
    ObjectNode* rootNode;
    int pad1[(0xb8-0x54)/4];
    std::vector<unsigned> snapToPointNodes;
    char pad2[0xd9-0xc8];
    bool snapToPointsBuilt;
};
}
// FUNCTION: 0x0054BAC0
unsigned GraphicsStructures::Object::GetSnapToPointCount()
{
    if (!snapToPointsBuilt) {
        for (ObjectNode** it=rootNode->children.Begin(); it!=rootNode->children.End(); ++it) {
            if ((*it)->GetNodeType()==0x10)
                snapToPointNodes.push_back(*(unsigned*)it);
        }
        snapToPointsBuilt=true;
    }
    return snapToPointNodes.size();
}
