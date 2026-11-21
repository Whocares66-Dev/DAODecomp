// best attempt, score 12 (0 = match), Claude Haiku 5.5: Bytes match (0 differ, score 12 from name refs only). Remaining issue is NAME: 0x005C0060 library name SetMusicEventPitch is listed as a free function, but the original sets ecx=this before each call and callee is ret 8, so it is a __thiscall member (I declared it as CMusicThemeContent_FMOD::SetMusicEventPitch(void*, float)). Free-function declaration cannot reproduce the mov ecx,esi. NAME: 0x005C0060 library name SetMusicEventPitch cannot be a free function as listed; likely a member of CMusicThemeContent_FMOD or a base. Candidate in scratch/0x005C00B0/candidate.cpp.
namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    char pad0[0x2c];
    void* unk2C;               // +0x2C
    void* unk30;               // +0x30
    void* unk34;               // +0x34
    char pad1[0x118 - 0x38];
    float unk118;              // +0x118
    float unk11C;              // +0x11C
    void SetMusicEventPitch(void* event, float pitch);
    void SetPitch(float pitch);
};
}

// FUNCTION: 0x005C00B0
void EclipsePrivate::CMusicThemeContent_FMOD::SetPitch(float pitch)
{
    unk11C = pitch;
    float p = pitch + unk118;
    SetMusicEventPitch(unk2C, p);
    SetMusicEventPitch(unk30, p);
    SetMusicEventPitch(unk34, p);
}
