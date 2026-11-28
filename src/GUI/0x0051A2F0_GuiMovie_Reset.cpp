#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
#include "Graphics.h"                  // verified class header (tools/adopt.py)
namespace std
{
struct wstring
{
    int pad[7];
    ~wstring();
};
template <class A, class B> struct pair
{
    A first;
    B second;
};
template <class T> struct list
{
    int unk0;
    void *head;
    void clear();
};
} // namespace std
namespace Multithreading
{
}
namespace Eclipse
{
class IGraphicsInternal
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual bool GetByte_0x16C();
};
} // namespace Eclipse
extern Eclipse::IGraphicsInternal *g_graphics;
extern char g_observerMutex;
typedef std::list<std::pair<unsigned int, std::wstring> > TokenList;
struct Pair
{
    void *first;
    void *second;
};
__forceinline Pair MakePair(void *a, void *b)
{
    Pair p;
    p.second = b;
    p.first = a;
    return p;
}
class HashTable
{
  public:
    void FUN_00519860(int, Pair *);
};
class GuiMovie
{
  public:
    char pad0[0x38];
    int state;
    int pad3c;
    TokenList tokens;
    int pad48;
    HashTable buckets;
    char pad50[0x5c - 0x50];
    int unk5c, unk60;
    char pad64[0x84 - 0x64];
    void RemoveFromRenderer();
    void DeleteTokenObserversByID();
    void Reset();
};
// FUNCTION: 0x0051A2F0
void GuiMovie::Reset()
{
    RemoveFromRenderer();
    Multithreading::ScopedLock lock(&g_observerMutex, false);
    if (g_graphics && g_graphics->GetByte_0x16C())
        lock.Lock(-1);
    TokenList *l = &tokens;
    l->clear();
    Pair key = MakePair(l, l->head);
    buckets.FUN_00519860(9, &key);
    unk5c = 1;
    unk60 = 1;
    ((GuiMovie *)((char *)this + 0x84))->DeleteTokenObserversByID();
    state = 0;
}
