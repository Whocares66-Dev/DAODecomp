// best attempt, score 24 (0 = match), GPT-6.1 Sol (Codex): NAME: 0x005BFF70 SetMusicEventVolume cannot be right as the sole global identity for these callsites because original passes this in ecx (mov ecx,esi at +0x3f,+0x52,+0x65,+0x78,+0x8b). Diagnostic EclipsePrivate::CMusicThemeContent_FMOD::SetMusicEventVolume member declaration gives all 151 bytes identical, score 24 only from six name conflicts. Library global stdcall declaration gives 141 bytes, score 80, first diff +0x3f. Global __thiscall rejected C3865. Typed FMOD events, real base, const/restrict aliases, exact matched callee body/noinline, function pointer, inline member/static wrappers and qualification leave global score 80. Double intermediate v retains fst plus chained fmul; float-only/assignment cast shapes score 122, explicit float round score 120; reversed products, promoted operands, helper and local variants retain exact bytes with member diagnostic. Suspect folded member alias missing from library; do not accept the diagnostic member identity without resolving it. 25 daocheck invocations including one compile error.
namespace FMOD { class Event; }

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    char pad0[0x34];
    FMOD::Event* unk34;
    FMOD::Event* unk38;
    FMOD::Event* unk3C;
    FMOD::Event* unk40;
    FMOD::Event* unk44;
    FMOD::Event* unk48;
    char pad1[0x110 - 0x4c];
    float unk110;
    float unk114;
    char pad2[0x138 - 0x118];
    float unk138;


    void SetVolume(float volume);
    // Diagnostic: these call sites pass this in ecx. The library currently
    // names the shared target as a global; this member identity is unresolved.
    void SetMusicEventVolume(FMOD::Event* event, float volume);
};
}


// FUNCTION: 0x005BFFC0
void EclipsePrivate::CMusicThemeContent_FMOD::SetVolume(float volume)
{
    unk114 = volume;
    float s;
    double v = volume * unk110;
    volume = (float)v;
    s = (float)(v * unk138);
    SetMusicEventVolume(unk44, s);
    SetMusicEventVolume(unk48, volume);
    SetMusicEventVolume(unk34, volume);
    SetMusicEventVolume(unk38, volume);
    SetMusicEventVolume(unk3C, volume);
    SetMusicEventVolume(unk40, volume);
}


