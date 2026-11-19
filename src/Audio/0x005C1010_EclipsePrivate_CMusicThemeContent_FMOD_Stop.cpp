extern char DAT_00adef14;

namespace ECBase {
class ECString {
public:
    void Assign(const char* s);
};
}

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    void StopAllEvents(int flag);
    char pad0[0xd8];
    ECBase::ECString unkD8;    // +0xD8
    char pad1[0x120 - 0xd8 - 4];
    int unk120;                // +0x120
    int unk124;                // +0x124
    int unk128;                // +0x128
    void Stop(int unused);
};
}

// FUNCTION: 0x005C1010
void EclipsePrivate::CMusicThemeContent_FMOD::Stop(int unused)
{
    StopAllEvents(0);
    unk128 = 1;
    unkD8.Assign(&DAT_00adef14);
    unk120 = 0;
}
