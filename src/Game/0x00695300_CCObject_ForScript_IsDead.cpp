#include "CCObject.h"

// FUNCTION: 0x00695300
int CCObject::ForScript_IsDead()
{
    int v = GetHealth();
    return v <= 0;
}