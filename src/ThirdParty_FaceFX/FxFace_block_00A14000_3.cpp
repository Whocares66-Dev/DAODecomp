#include "NXU_NxJointLimitSoftDesc.h"

inline void *operator new(unsigned int, void *p)
{
    return p;
}
void operator delete(void *, void *);

// FUNCTION: 0x00A16840
void FUN_00A16840_Construct(void *p)
{
    new (p) NXU::NxJointLimitSoftDesc;
}
