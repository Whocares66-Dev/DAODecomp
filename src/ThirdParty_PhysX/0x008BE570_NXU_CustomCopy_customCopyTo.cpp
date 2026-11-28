#include <stdlib.h>
namespace NXU
{
struct Entry
{
    const char *name;
};
struct Source
{
    int unk0;
    char pad4[8];
    const char *actor;
    char pad10[0x64];
    const char *field;
    int shapes[4];
    Entry **first;
    Entry **last;
};
struct Dest
{
    char pad0[0x30];
    void *actor;
    char pad34[4];
    int shapes[4];
    void **first;
    void **last;
    void **end;
    char pad54[0x18];
    void *field;
};
class CustomCopy
{
  public:
    void *getActorFromName(const char *);
    void *FUN_008BC9B0(const char *);
    void *FUN_008BC910(const char *);
    void copyForceFieldShapesTo(int *, int *, int);
    void customCopyTo(Dest *, Source *);
};
} // namespace NXU
// FUNCTION: 0x008BE570
void NXU::CustomCopy::customCopyTo(Dest *dest, Source *src)
{
    dest->actor = getActorFromName(src->actor);
    dest->field = FUN_008BC9B0(src->field);
    copyForceFieldShapesTo(dest->shapes, src->shapes, src->unk0);
    for (unsigned int i = 0; i < (unsigned int)(src->last - src->first); ++i)
    {
        void *value = FUN_008BC910((*(Entry * *volatile *)&src->first)[i]->name);
        if (dest->end <= dest->last)
        {
            unsigned int count = (dest->last - dest->first) * 2 + 2;
            unsigned int capacity;
            if (!dest->first)
                capacity = 0;
            else
                capacity = dest->end - dest->first;
            if (capacity < count)
            {
                void **p = (void **)malloc(count * sizeof(void *));
                void **out = p;
                void **finish = dest->last;
                for (void **in = dest->first; in != finish; ++in)
                    *out++ = *in;
                if (dest->first)
                    free(dest->first);
                dest->end = p + count;
                dest->last = p + (dest->last - dest->first);
                dest->first = p;
            }
        }
        *dest->last++ = value;
    }
}
