namespace Physics {
// FUNCTION: 0x00837670
int __cdecl ToNxD6JointMotion(int* motion)
{
    if (*motion == 0)
        return 0;
    if (*motion == 1)
        return 1;
    if (*motion == 2)
        return 2;
    return 2;
}
}
