// Supply the missing Object member declaration without changing the shared layout.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); unsigned GetSnapToPointCount()
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
namespace std {
template<class T> class _Vector_const_iterator {
public:
    const vector<T>* _Mycont;
    T* _Myptr;
    _Vector_const_iterator(T* p, const vector<T>* v) {
        if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
        _Mycont = v;
        _Myptr = p;
    }
    T& operator*() const {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
    _Vector_const_iterator& operator+=(int n) {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr+n <= _Mycont->last && _Myptr+n >= _Mycont->first)) _invalid_parameter_noinfo();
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
}
template<class T> __forceinline T* CheckedBegin(std::vector<T>& v) {
    return v.size()!=0 ? &*std::_Vector_iterator<T>(v.first,&v) : 0;
}
template<class T> __forceinline T* CheckedEnd(std::vector<T>& v) {
    return v.size()!=0 ? &*(std::_Vector_iterator<T>(v.last,&v)-1)+1 : 0;
}
namespace GraphicsStructures {
// Fields in the region described by Object::pad30.
struct SnapToPointState {
    char pad30[0x50-0x30];
    ObjectNode* rootNode;
    char pad54[0xb8-0x54];
    std::vector<unsigned> snapToPointNodes;
    char padC8[0xd9-0xc8];
    bool snapToPointsBuilt;
};
}
// FUNCTION: 0x0054BAC0
unsigned GraphicsStructures::Object::GetSnapToPointCount()
{
    SnapToPointState* state = reinterpret_cast<SnapToPointState*>(pad30);
    if (!state->snapToPointsBuilt) {
        for (ObjectNode** it=CheckedBegin(state->rootNode->children); it!=CheckedEnd(state->rootNode->children); ++it) {
            if ((*it)->GetKind()==0x10)
                state->snapToPointNodes.push_back(*reinterpret_cast<unsigned*>(it));
        }
        state->snapToPointsBuilt=true;
    }
    return state->snapToPointNodes.size();
}
