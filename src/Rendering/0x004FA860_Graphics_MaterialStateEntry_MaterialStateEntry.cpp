namespace ECMemory
{
}

namespace std
{
struct _Tree_iter
{
    void *_Cont;
    void *_Ptr;
    _Tree_iter(void *c, void *p) : _Cont(c), _Ptr(p)
    {
    }
};

class _Tree
{
  public:
    void *unk0;
    void *unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    _Tree_iter erase(_Tree_iter first, _Tree_iter last);
    __forceinline _Tree_iter begin()
    {
        return _Tree_iter(this, *(void **)unk4);
    }
    __forceinline _Tree_iter end()
    {
        return _Tree_iter(this, unk4);
    }
    __forceinline void _Tidy()
    {
        erase(begin(), end());
        ::operator delete(unk4);
        unk4 = 0;
        unk8 = 0;
    }
};

class wstring
{
  public:
    union {
        void *_Ptr;
        int _Bx[4];
        unsigned char _Buf0;
    };
    unsigned _Mysize;
    unsigned _Myres;
    __forceinline void _Tidy()
    {
        if (_Myres >= 0x10)
        {
            ::operator delete(_Ptr);
        }
        _Myres = 0xf;
        _Mysize = 0;
        _Buf0 = 0;
    }
};
} // namespace std

namespace Graphics
{
class MaterialStateEntry
{
  public:
    int unk00[5];
    std::_Tree tree;   // 0x14
    std::wstring name; // 0x2c
    ~MaterialStateEntry();
};
} // namespace Graphics

// FUNCTION: 0x004FA860
Graphics::MaterialStateEntry::~MaterialStateEntry()
{
    name._Tidy();
    tree._Tidy();
}
