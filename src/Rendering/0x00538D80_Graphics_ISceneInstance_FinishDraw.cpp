// Candidate for 0x00538D80 Graphics::ISceneInstance::FinishDraw.

namespace Graphics { class ISceneInstanceManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
}; }

void __cdecl _invalid_parameter_noinfo();

namespace Renderer {
void __cdecl ClearAuxRenderTargets();
}

namespace std {
template<class T> struct allocator {};
template<class T, class A = allocator<T> > class vector;
template<class T, class A> class _Vector_const_iterator {
public:
    const vector<T,A>* _Mycont;
    T* _Myptr;
    _Vector_const_iterator(T* p, const vector<T,A>* c) {
        if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
        _Mycont = c;
        _Myptr = p;
    }
    T& operator*() const {
        if (_Mycont == 0) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
    _Vector_const_iterator& operator+=(int n) {
        if (_Mycont == 0) _invalid_parameter_noinfo();
        if (!(_Myptr+n <= _Mycont->last && _Myptr+n >= _Mycont->first)) _invalid_parameter_noinfo();
        _Myptr += n;
        return *this;
    }
};
template<class T, class A> class _Vector_iterator : public _Vector_const_iterator<T,A> {
public:
    _Vector_iterator(T* p, const vector<T,A>* c): _Vector_const_iterator<T,A>(p,c) {}
    _Vector_iterator& operator-=(int n) { return (*this += -n); }
    _Vector_iterator& operator+=(int n) { _Vector_const_iterator<T,A>::operator+=(n); return *this; }
    _Vector_iterator operator-(int n) const { _Vector_iterator tmp=*this; return tmp -= n; }
};
template<class T, class A> class vector {
public:
    typedef _Vector_iterator<T,A> iterator;
    int unk0;
    T* first;
    T* last;
    T* capacity;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    iterator begin() { return iterator(first,this); }
    iterator end() { return iterator(last,this); }
};
}
namespace ECBase {
template<class T> class ECDynArray: public std::vector<T> {
public:
    T* begin() {
        if (this->first != 0) {
            if (this->size() != 0) return &*std::vector<T>::begin();
        }
        return 0;
    }
    T* end() {
        if (this->first != 0) {
            if (this->size() != 0) return &*(std::vector<T>::end()-1)+1;
        }
        return 0;
    }
};
}
namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x15];          // +0x00 .. +0x53
    ECBase::ECDynArray<ISceneInstanceManager*> field54;            // +0x54
    int pad1[0x0b];          // +0x60 .. +0x8F
    int pad2[0x12];          // +0x90 .. +0xD7
    ISceneInstanceManager* animManager;     // +0xD8
    ISceneInstanceManager* lightManager;    // +0xDC
    ISceneInstanceManager* emitterManager;  // +0xE0
    void FinishDraw();
};
}

// FUNCTION: 0x00538D80
void Graphics::ISceneInstance::FinishDraw()
{
    animManager->vf08();
    lightManager->vf08();
    emitterManager->vf08();
    Renderer::ClearAuxRenderTargets();
    ECBase::ECDynArray<ISceneInstanceManager*>* array = &field54;
    for (ISceneInstanceManager** it = array->begin(); it != array->end(); ++it) {
        (*it)->vf08();
    }
}
