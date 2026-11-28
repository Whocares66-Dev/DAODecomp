#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned capacity;
    void Clear();
};
class GTextureImplNode
{
    char pad[0x14];
    bool unk14;
    char pad15[3];
    union {
        void *unk18;
        GArrayDataBase<void *> *array;
    };

  public:
    void FUN_00A277B0(void *p);
};
// Removes a pointer from the single entry or array of entries.
// FUNCTION: 0x00A277B0
void GTextureImplNode::FUN_00A277B0(void *p)
{
    if (unk14)
    {
        for (unsigned i = 0; i < array->size; ++i)
        {
            GArrayDataBase<void *> *a = array;
            if (array->data[i] == p)
            {
                if (a->size == 1)
                {
                    unsigned cap = a->capacity;
                    a->size = 0;
                    unsigned flags = cap >> 30;
                    if (!(flags ? (((unsigned char)(flags >> 1) & 1) && ((cap & 0x3fffffff) > 0) || (flags & 1))
                                : false))
                    {
                        a->capacity = cap & 0xc0000000;
                        if (a->data)
                            GMemory::Free(a->data);
                        a->data = 0;
                    }
                }
                else
                {
                    memmove(a->data + i, a->data + i + 1, (a->size - i - 1) * sizeof(void *));
                    --a->size;
                }
                a = array;
                if (a->size == 1)
                {
                    void *one = a->data[0];
                    if (array)
                    {
                        a->Clear();
                        GMemory::Free(a);
                    }
                    unk18 = one;
                    unk14 = false;
                }
            }
        }
    }
    else if (unk18 == p)
        unk18 = 0;
}
