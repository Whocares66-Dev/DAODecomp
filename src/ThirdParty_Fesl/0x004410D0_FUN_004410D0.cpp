#include <windows.h>

struct Range;
struct FeslBuffer;

struct Pair
{
    FeslBuffer *first;
    bool second;
};

bool FUN_00438210(const Range *a, const Range *b);
FeslBuffer *FUN_00438970(FeslBuffer *head, FeslBuffer *end, const char **key, unsigned char flag);

namespace std
{
template <class T> class vector
{
  public:
    T *first;
    T *last;
    T *end;
    T *FUN_00440FA0(T *pos, const char **value);
};
} // namespace std

struct FeslBuffer
{
    int data[25];
};

struct FUN_004410D0_Obj
{
    FeslBuffer *head;
    FeslBuffer *end;
    int pad8[2];
    unsigned char flag10;
    Pair FUN_004410D0(const char **key);
};

// FUNCTION: 0x004410D0
Pair FUN_004410D0_Obj::FUN_004410D0(const char **key)
{
    Pair r;
    FeslBuffer *last = end;
    FeslBuffer *node = FUN_00438970(head, last, key, flag10);
    if (node != last)
    {
        if (!FUN_00438210(reinterpret_cast<const Range *>(key), reinterpret_cast<const Range *>(node)))
        {
            r.first = node;
            r.second = false;
            return r;
        }
    }
    r.first = reinterpret_cast<std::vector<FeslBuffer> *>(this)->FUN_00440FA0(node, key);
    r.second = true;
    return r;
}
