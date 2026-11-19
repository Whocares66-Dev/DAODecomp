namespace Physics {
// FUNCTION: 0x00837700
int __cdecl ToNxControllerAction(int* action)
{
    switch (*action) {
    case 0:
        return 0;
    case 1:
        return 1;
    }
    return 0;
}
}
