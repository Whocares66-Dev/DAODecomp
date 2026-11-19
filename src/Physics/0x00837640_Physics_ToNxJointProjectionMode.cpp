namespace Physics {
// FUNCTION: 0x00837640
int __cdecl ToNxJointProjectionMode(int* mode)
{
    int v = *mode;
    if (v == 0)
        return v;
    if (v == 1)
        return v;
    return ((v != 2) - 1) & 2;
}
}
