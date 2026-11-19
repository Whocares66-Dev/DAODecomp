namespace EclipsePrivate {
class CContent_FMOD {
public:
    char pad0[0xd4];
    float unkD4;
    float GetVolume();
};
}
// FUNCTION: 0x005BEF80
float EclipsePrivate::CContent_FMOD::GetVolume()
{
    return unkD4;
}
