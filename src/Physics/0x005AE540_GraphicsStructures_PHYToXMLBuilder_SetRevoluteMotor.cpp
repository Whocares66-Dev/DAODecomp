namespace ECBase {
class ECString {
public:
    int unk0; void* data4; int unk8, unkC, unk10, unk14; unsigned capacity18;
    static void __cdecl Format(void*, unsigned short*, ...);
    void* c_str() { return capacity18 >= 8 ? data4 : &data4; }
};
}
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    void* _Myproxy; T* _Myfirst; T* _Mylast;
    struct _Iter {
        vector<T>* _Mycont; T* _Myptr;
        _Iter(vector<T>* c, T* p) : _Mycont(c), _Myptr(p) {}
        _Iter& operator-=(int n) { if (_Myptr <= _Mycont->_Myfirst) _invalid_parameter_noinfo(); _Myptr -= n; return *this; }
        _Iter operator-(int n) const { _Iter t = *this; t -= n; return t; }
        T& operator*() const { if (_Myptr >= _Mycont->_Mylast) _invalid_parameter_noinfo(); return *_Myptr; }
    };
    T& back() { T* e = _Mylast; if (_Myfirst > e) _invalid_parameter_noinfo(); return *(_Iter(this, e) - 1); }
};
}
namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[8]; std::vector<void*> nodes8; int unk14, unk18, unk1C; ECBase::ECString str20;
    bool SetAttribute(void*, void*, void*);
    void SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin);
};
}
// FUNCTION: 0x005AE540
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    static const wchar_t* s_Motor = L"Motor";
    ECBase::ECString::Format(&str20, (unsigned short*)L"%f %f %d", (double)velocityTarget, (double)maxForce, (int)freeSpin);
    SetAttribute(nodes8.back(), (void*)s_Motor, str20.c_str());
}
