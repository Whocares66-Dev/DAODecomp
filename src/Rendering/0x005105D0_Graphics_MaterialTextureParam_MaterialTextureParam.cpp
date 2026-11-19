// Candidate for 0x005105D0 Graphics::MaterialTextureParam::MaterialTextureParam.

namespace std {
template<class T> struct char_traits {
    static void assign(T& l, const T& r) { l = r; }
};
template<class T> class allocator {
public:
    template<class O> struct rebind { typedef allocator<O> other; };
    allocator() throw() {}
    allocator(const allocator&) throw() {}
    template<class O> allocator(const allocator<O>&) throw() {}
};
class _Container_base {
};
class _String_base : public _Container_base {
};
template<class T, class A>
class _String_val : public _String_base {
protected:
    typedef typename A::template rebind<T>::other _Alty;
    _String_val(_Alty _Al = _Alty()) : _Alval(_Al) {}
    _Alty _Alval;
};
template<class E, class Tr, class A>
class basic_string : public _String_val<E, A> {
public:
    typedef _String_val<E, A> _Mybase;
    enum { _BUF_SIZE = 16 / sizeof(E) < 1 ? 1 : 16 / sizeof(E) };
    union { E _Buf[_BUF_SIZE]; E* _Ptr; } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
    static const unsigned int npos;
    basic_string(const basic_string& r) : _Mybase(r._Alval)
    {
        _Tidy();
        assign(r, 0, npos);
    }
    basic_string& assign(const basic_string& r, unsigned int pos, unsigned int count)
    {
        return FUN_004C1670(r, pos, count);
    }
    E* _Myptr() { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }
    void _Eos(unsigned int _Newsize)
    {
        Tr::assign(_Myptr()[_Mysize = _Newsize], E());
    }
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0)
    {
        if (!_Built)
            ;
        else if (_BUF_SIZE <= _Myres) {
        }
        _Myres = _BUF_SIZE - 1;
        _Eos(_Newsize);
    }
    ~basic_string();
    basic_string& FUN_004C1670(const basic_string& r, unsigned int pos, unsigned int count);
};
template<class E, class Tr, class A>
const unsigned int basic_string<E, Tr, A>::npos = (unsigned int)(-1);
typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

namespace Graphics {
class MaterialParam {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual void* GetSamplerName(void* out);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver) = 0;
    virtual void vf18() = 0;
    virtual void vf1C();
    virtual void SetValue(void* data, unsigned int size, void* block) = 0;
    virtual void vf24();
    void SetName(void* name);
    char pad0[0x20 - 0x04];
    int usage;
};

class MaterialTextureParam : public MaterialParam {
public:
    MaterialTextureParam(unsigned short stage, void* name, const std::string& samplerName, int usage);
    virtual ~MaterialTextureParam();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual void* GetSamplerName(void* out);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void vf1C();
    virtual void SetValue(void* texture, unsigned int bytes, void* pass);
    char pad1[0x28 - 0x24];
    unsigned short unk28;
    std::string unk2C;
};
}

// FUNCTION: 0x005105D0
Graphics::MaterialTextureParam::MaterialTextureParam(unsigned short stage, void* name, const std::string& samplerName, int usage)
    : Graphics::MaterialParam(usage), unk28(stage), unk2C(samplerName)
{
    SetName(name);
}
