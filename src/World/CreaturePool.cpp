#include "../../include/CreaturePool.h"

// From src/World/0x0069F870_CreaturePool_CreaturePool_conststd_wstring.cpp
// FUNCTION: 0x0069F870
CreaturePool::CreaturePool(const std::wstring& name)
{
    nameMember = name;
    flag1C = true;
}
