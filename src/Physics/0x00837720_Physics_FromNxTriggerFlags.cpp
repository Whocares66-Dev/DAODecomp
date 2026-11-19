namespace Physics {
unsigned int __cdecl FromNxTriggerFlags(unsigned int* flags);
}

// FUNCTION: 0x00837720
unsigned int __cdecl Physics::FromNxTriggerFlags(unsigned int* flags)
{
    unsigned int r = 0;
    unsigned int f = *flags;
    if (f & 1) r = 1;
    if (f & 4) r |= 2;
    if (f & 2) r |= 4;
    return r;
}
