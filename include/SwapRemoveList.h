#pragma once

extern unsigned int DAT_00c355f8;
#include <xutility>

struct Core
{
    template <class T> unsigned int VectorIndexOf(T *value);
    template <class T> void VectorClear(bool release); // 0x0046DBD0 (<Physics::Contact>)
    int unk0;
    unsigned int *first;
    unsigned int *last;
    unsigned int *end;
    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    unsigned int &operator[](unsigned int i)
    {
        if (i < size())
        {
            return vec_at(i);
        }
        return DAT_00c355f8;
    }
    unsigned int &vec_at(unsigned int i)
    {
        if (!(i < size()))
        {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
};

class SwapRemoveList
{
  public:
    void Remove(unsigned int *value);
    void Clear();
    char pad_0000[0x10]; // +0x0 unproven
    Core list;           // +0x10 own, 1 files [width from tsv]
    unsigned int count;  // +0x20 own, 1 files
    int mutex;           // +0x24 own, 1 files
};
