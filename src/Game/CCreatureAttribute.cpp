#include "CCreatureAttribute.h"

// FUNCTION: 0x006A96C0
CCreatureAttribute::CCreatureAttribute()
    : base(0.0f), current(0.0f), total(0.0f), modifier(0.0f)
{
    AddNamedMember(L"Base", &base);
    AddNamedMember(L"Current", &current);
    AddNamedMember(L"Total", &total);
    AddNamedMember(L"Modifier", &modifier);
}

// FUNCTION: 0x006A9930
CCreatureAttribute::~CCreatureAttribute()
{
}
