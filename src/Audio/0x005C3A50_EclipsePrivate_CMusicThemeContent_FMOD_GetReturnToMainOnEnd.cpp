namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    char pad0[0x15c];
    bool unk15C;
    bool GetReturnToMainOnEnd();
};
}
// FUNCTION: 0x005C3A50
bool EclipsePrivate::CMusicThemeContent_FMOD::GetReturnToMainOnEnd()
{
    return unk15C;
}
