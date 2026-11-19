namespace Physics {
class Physics {
public:
    static int __cdecl ToNxPlatform(int* platform);
};
}

// FUNCTION: 0x008376A0
int __cdecl Physics::Physics::ToNxPlatform(int* platform)
{
    switch (*platform) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    default:
        return 0xff;
    }
}
