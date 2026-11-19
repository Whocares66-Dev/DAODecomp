namespace EclipsePrivate {
class CContent_FMOD {
public:
    char pad0[0xa8];
    int unkA8;
    int GetEvent();
};
}
// FUNCTION: 0x005BEFF0
int EclipsePrivate::CContent_FMOD::GetEvent()
{
    return unkA8;
}
