#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
namespace Multithreading
{
}

namespace std
{
class wstring
{
  public:
    int pad[7];
    wstring(const wchar_t *s);
    ~wstring();
};

struct _Itr
{
    void *cont;
    void *node;
    _Itr(void *c, void *n) : cont(c), node(n)
    {
    }
};

template <class K, class V> class map
{
  public:
    int unk0;
    void *head;
    unsigned size;
    map()
    {
    }
    void clear();
    void DeleteAndClearMap();
    ~map();
};

template <> class map<int, int>
{
  public:
    int unk0;
    void *head;
    unsigned size;
    _Itr erase(_Itr first, _Itr last);
    void clear();
    ~map()
    {
        erase(_Itr(this, *(void **)head), _Itr(this, head));
        void *p = head;
        ::operator delete(p);
        head = 0;
        size = 0;
    }
};

template <class T> class _Tree
{
  public:
    int pad[11];
    ~_Tree();
};

template <class T> class vector
{
  public:
    int pad[4];
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};

template <> class vector<std::wstring>
{
  public:
    int pad[4];
    ~vector();
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<void *>
{
  public:
    void DeleteAll(bool deleteElements);
};
} // namespace ECBase

class PtrVector : public std::vector<void *>
{
  public:
    void DeleteAll(unsigned char release);
};

class ConsoleDeletable
{
  public:
    virtual ~ConsoleDeletable();
};

namespace Console
{
class IConsole
{
  public:
    virtual ~IConsole()
    {
    }
};

class Console : public IConsole
{
  public:
    virtual ~Console();
    virtual bool BindKey(unsigned short, void *);
    std::map<std::wstring, void *> unk04;
    int pad10[(0x30 - 0x10) / 4];
    std::map<int, int> unk30;
    int pad3C[(0x44 - 0x3C) / 4];
    std::map<int, int> unk44;
    int pad50[(0x58 - 0x50) / 4];
    ECBase::ECDynArray<void *> unk58;
    PtrVector unk68;
    int pad78[(0x80 - 0x78) / 4];
    std::_Tree<int> tree80;
    std::vector<std::wstring> unkAC;
    std::vector<std::wstring> unkBC;
    std::vector<std::wstring> unkCC;
    std::vector<void *> unkDC;
    int padEC[(0xF8 - 0xEC) / 4];
    std::wstring unkF8;
    ConsoleDeletable *unk114;
    Multithreading::Mutex unk118;
};
} // namespace Console

// FUNCTION: 0x00844130
Console::Console::~Console()
{
    unk04.DeleteAndClearMap();
    unk30.clear();
    unk44.clear();
    unk58.DeleteAll(false);
    unk68.DeleteAll(0);
    if (unk114 != 0)
    {
        delete unk114;
        unk114 = 0;
    }
}
