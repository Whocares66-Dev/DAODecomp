namespace EclipsePrivate {
class CContent_FMOD {
public:
    char pad0[0xd8];
    float unkD8;
    float GetPitchOffset();
};
}
// FUNCTION: 0x005BEF90
float EclipsePrivate::CContent_FMOD::GetPitchOffset()
{
    return unkD8;
}
