// Candidate for 0x00496FB0 LockerManager::~LockerManager. Check: python
// tools/daocheck.py <this file>

#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
namespace ECMemory
{
}

class OnlineDownload
{
  public:
    void FUN_004244C0();
};

namespace Multithreading
{
}

namespace std
{
struct OnlineRec48
{
    int a, b, c, d;
};
struct OnlineRec68
{
    int a[17];
};
template <class T> class vector
{
  public:
    int unk0, unk4, unk8, unkC;
    void _Tidy();
    ~vector()
    {
        _Tidy();
    }
};
template <> class vector<void *>
{
  public:
    int unk0, unk4, unk8, unkC;
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
class wstring
{
  public:
    int pad[7];
    wstring(const wchar_t *s);
    ~wstring();
};
} // namespace std

class LockerManager
{
  public:
    char pad0[4];
    std::wstring wname4;
    char pad20[0x2904 - 0x20];
    std::vector<std::OnlineRec68> list2904;
    std::vector<std::OnlineRec48> list2914;
    OnlineDownload *download2924;
    OnlineDownload *download2928;
    char pad292c[0x2964 - 0x292c];
    Multithreading::Mutex mutex2964;
    Multithreading::Mutex mutex2984;
    std::vector<void *> list29a4;

    void Disconnect();
    ~LockerManager();
};

// FUNCTION: 0x00496FB0
LockerManager::~LockerManager()
{
    Disconnect();
    OnlineDownload *p = download2924;
    if (p != 0)
    {
        p->FUN_004244C0();
        ::operator delete(p);
        download2924 = 0;
    }
    p = download2928;
    if (p != 0)
    {
        p->FUN_004244C0();
        ::operator delete(p);
        download2928 = 0;
    }
}
