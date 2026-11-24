#include "ECBase/ECDynArray.h"

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4;
    int unk8;
    int unkC;
    ECBase::ECDynArray<unsigned int>* objects;
    int GetObject(unsigned int index);
};

// FUNCTION: 0x00A5A2B0
int CDataArrays::GetObject(unsigned int index)
{
    if (objects && index < objects->Count())
        return *(int*)objects->At(index);
    return -1;
}
