#include "PCH/WorldPCH.h"
#include "CreaturePoolRef.h"

// FUNCTION: 0x0069E280
ECBase::ECString CreaturePoolRef::GetName()
{
    ECBase::ECString result;

    if (ptr)
        result = ptr->nameMember;
    return result;
}

// FUNCTION: 0x0069E300
void CreaturePoolRef::SetAvailable(bool available)
{
    if (ptr != 0)
    {
        ptr->flag1C = available;
    }
}

// FUNCTION: 0x0069E310
unsigned char CreaturePoolRef::GetAvailable()
{
    unsigned char result = 0;
    if (ptr != 0)
    {
        result = ptr->flag1C;
    }
    return result;
}

// FUNCTION: 0x0069FCC0
void CreaturePoolRef::Ensure(const ECBase::ECString &name)
{
    if (ptr == 0)
    {
        ptr = new CreaturePool(name);
    }
}
