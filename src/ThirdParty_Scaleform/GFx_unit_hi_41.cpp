class GASMatrixObject
{
  public:
    GASMatrixObject(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASMatrixCtorFunction
{
  public:
    GASMatrixObject *vfunction13(int arg);
};
// From src/ThirdParty_Scaleform/0x009C6500_FUN_009C6500.cpp
// FUNCTION: 0x009C6500
GASMatrixObject *GASMatrixCtorFunction::vfunction13(int arg)
{
    GASMatrixObject *p = (GASMatrixObject *)GMemory::Alloc(0x30);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASMatrixObject(arg);
    }
    return 0;
}

struct Entry
{
    int pad[5];
    int key;
    int rest[4];
};
// Searches sorted entries for the key and returns an index.
// From src/ThirdParty_Scaleform/0x009DBE70_FUN_009DBE70.cpp
// FUNCTION: 0x009DBE70
int FUN_009DBE70(Entry **entries, int count, int *key)
{
    int lo = 0;
    int hi = count - 1;
    if (hi > 0)
    {
        do
        {
            if (hi == -1)
                break;
            int mid = (lo + hi) / 2;
            int diff = (*entries)[mid].key - *key;
            if (diff == 0)
                return mid;
            if (diff < 0)
                lo = mid + 1;
            else
                hi = mid - 1;
        } while (lo < hi);
    }
    if (lo <= hi)
    {
        int *p = &(*entries)[lo].key;
        do
        {
            if (*p - *key >= 0)
                return lo;
            ++lo;
            p += 10;
        } while (lo <= hi);
    }
    return lo;
}
