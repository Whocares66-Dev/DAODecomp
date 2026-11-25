#include "CCObject.h"

// FUNCTION: 0x00699F20
unsigned char CCObject::GetObjectType()
{
    return (unsigned char)(int)GetTypeTag();
}
