#include <vector>
// Supply the missing Object member declaration without changing the shared layout.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); unsigned GetSnapToPointCount()
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
namespace CheckedRange {
template<class T> class ConstIterator {
public:
    const ObjectNodeStorage::Array<T>* _Mycont;
    T* _Myptr;
    ConstIterator(T* p, const ObjectNodeStorage::Array<T>* v) {
        if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
        _Mycont = v;
        _Myptr = p;
    }
    T& operator*() const {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
    ConstIterator& operator+=(int n) {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr+n <= _Mycont->last && _Myptr+n >= _Mycont->first)) _invalid_parameter_noinfo();
        _Myptr += n;
        return *this;
    }
};
template<class T> class Iterator : public ConstIterator<T> {
public:
    Iterator(T* p, const ObjectNodeStorage::Array<T>* v) : ConstIterator<T>(p,v) {}
    T& operator*() const { return **(ConstIterator<T>*)this; }
    Iterator& operator+=(int n) { (*(ConstIterator<T>*)this) += n; return *this; }
    Iterator& operator-=(int n) { return *this += -n; }
    Iterator operator-(int n) const { Iterator tmp=*this; return tmp -= n; }
};
}
template<class T> __forceinline T* CheckedBegin(ObjectNodeStorage::Array<T>& v) {
    return v.size()!=0 ? &*CheckedRange::Iterator<T>(v.first,&v) : 0;
}
template<class T> __forceinline T* CheckedEnd(ObjectNodeStorage::Array<T>& v) {
    return v.size()!=0 ? &*(CheckedRange::Iterator<T>(v.last,&v)-1)+1 : 0;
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
