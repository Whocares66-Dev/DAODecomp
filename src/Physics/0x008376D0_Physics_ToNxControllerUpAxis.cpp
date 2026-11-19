class Physics {
public:
    static int __cdecl ToNxControllerUpAxis(int* axis);
};

// FUNCTION: 0x008376D0
int __cdecl Physics::ToNxControllerUpAxis(int* axis)
{
    int v = *axis;
    switch (v) {
    case 0:
        return 2;
    case 1:
        return 1;
    case 2:
        return 2;
    default:
        return 0xff;
    }
}
