namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    char pad0[0x9c];
    bool unk9C;
    bool GetInitFlag();
};
}
// FUNCTION: 0x005BE530
bool EclipsePrivate::CContentRenderer_FMOD::GetInitFlag()
{
    return unk9C;
}
