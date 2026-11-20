void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector;
template<class T> struct _Vector_iterator {
    const vector<T>* _Mycont;
    T* _Myptr;
    _Vector_iterator(T* p, const vector<T>* v) {
        if (!(v != 0 && v->_Myfirst <= p && p <= v->_Mylast))
            _invalid_parameter_noinfo();
        _Mycont = v;
        _Myptr = p;
    }
    T& operator*() const {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->_Mylast)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
};
template<class T> struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    bool empty() const { return size() == 0; }
    __forceinline T* data() { if (!empty()) return &*begin(); return 0; }
    _Vector_iterator<T> begin() { return _Vector_iterator<T>(_Myfirst, this); }
};
}
namespace Renderer {
class FrameBufferInstruction {
public:
    virtual ~FrameBufferInstruction();
    virtual void Execute();
};
class FrameBufferFilter {
public:
    virtual ~FrameBufferFilter();
    void Execute();
private:
    int pad4[8];
    std::vector<FrameBufferInstruction*> instructions;
};
}
// FUNCTION: 0x0045FBD0
void Renderer::FrameBufferFilter::Execute()
{
    FrameBufferInstruction** start = instructions.data();
    unsigned count = instructions.size();
    for (unsigned i = 0; i < count; ++i) start[i]->Execute();
}
