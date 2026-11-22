
// best attempt, score 96 (0 = match), Claude Haiku 5.5: NAME: 0x005BFC00 ReverbChannelGroup_BlendInt, 0x005BFC40 ReverbChannelGroup_BlendFloat, 0x005BFC70 ReverbChannelGroup_ApplyToDSP cannot be right as flat free names: they are thiscall members (ReverbChannelGroup::BlendInt/BlendFloat/ApplyToDSP in the matched sibling files), and a free function cannot be __thiscall in MSVC (C3865). 0 bytes differ for 0x005C09A0 (score 96 is only the 24 name-reference warnings). Candidate uses the member names. Also FMOD::DSP::setBypass is a stdcall static member stand-in; matches. Checks: 12 of 40.
#include <windows.h>

namespace FMOD {
    class DSP {
    public:
        static int __stdcall setBypass(void* dsp, int bypass);
    };
}

struct ReverbProps;

extern int* g_fmodEventSystem;

struct ReverbBlock31 { int v[31]; };

class ReverbChannelGroup {
public:
    int unk00;
    int unk04;
    int pad08[7];
    int unk24;
    int unk28;
    float unk2C;
    float unk30;
    int unk34;
    int unk38;
    int unk3C;
    float unk40;
    float unk44;
    float unk48;
    int unk4C;
    float unk50;
    int pad54[3];
    int unk60;
    float unk64;
    int pad68[3];
    float unk74;
    float unk78;
    float unk7C;
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    float unk90;
    float unk94;
    float unk98;
    int pad9C[2];
    int unkA4;
    float unkA8;
    float unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    float unkBC;
    float unkC0;
    float unkC4;
    int unkC8;
    float unkCC;
    int padD0[3];
    int unkDC;
    float unkE0;
    int padE4[3];
    float unkF0;
    float unkF4;
    float unkF8;
    float unkFC;
    float unk100;
    float unk104;
    float unk108;
    float unk10C;
    float unk110;
    float unk114;
    int pad118;
    int unk11C;
    int unk120;
    float unk124;
    float unk128;
    int unk12C;
    int unk130;
    int unk134;
    float unk138;
    float unk13C;
    float unk140;
    int unk144;
    float unk148;
    int pad14C[3];
    int unk158;
    float unk15C;
    int pad160[3];
    float unk16C;
    float unk170;
    float unk174;
    float unk178;
    float unk17C;
    float unk180;
    float unk184;
    float unk188;
    float unk18C;
    float unk190;
    int pad194;
    float unk198;
    float unk19C;
    int unk1A0;

    void BlendInt(int target, int start, int* out);
    void BlendFloat(float target, float start, float* out);
    bool ApplyToDSP(ReverbProps* props, float value);
    void UpdateFade(float dt);
};

// Callee bodies (stand-ins, defined earlier so the register use is tracked)
void ReverbChannelGroup::BlendInt(int target, int start, int* out)
{
    float s = (float)start;
    s = s + ((float)target - s) * (1.0f - unk198);
    *out = (int)s;
}

void ReverbChannelGroup::BlendFloat(float target, float start, float* out)
{
    *out = (1.0f - unk198) * (target - start) + start;
}

// FUNCTION: 0x005C09A0
void ReverbChannelGroup::UpdateFade(float dt)
{
    float zero = 0.0f;
    if (unk198 > zero) {
        unk198 = unk198 - dt / unk19C;
        BlendInt(unk34, unkB0, &unk12C);
        if (unk04 != 0) {
            if (unk12C > -10000) FMOD::DSP::setBypass((void*)unk04, 0);
            else FMOD::DSP::setBypass((void*)unk04, 1);
        }
        if (unk198 > zero) {
            BlendFloat(unk84, unk100, &unk17C);
            BlendFloat(unk44, unkC0, &unk13C);
            BlendFloat(unk48, unkC4, &unk140);
            BlendFloat(unk40, unkBC, &unk138);
            BlendFloat(unk98, unk114, &unk190);
            BlendFloat(unk94, unk110, &unk18C);
            BlendFloat(unk78, unkF4, &unk170);
            BlendFloat(unk74, unkF0, &unk16C);
            BlendFloat(unk30, unkAC, &unk128);
            BlendInt(unk28, unkA4, &unk120);
            BlendFloat(unk2C, unkA8, &unk124);
            BlendFloat(unk88, unk104, &unk180);
            BlendFloat(unk8C, unk108, &unk184);
            BlendFloat(unk80, unkFC, &unk178);
            BlendFloat(unk7C, unkF8, &unk174);
            BlendInt(unk4C, unkC8, &unk144);
            BlendFloat(unk50, unkCC, &unk148);
            BlendInt(unk60, unkDC, &unk158);
            BlendFloat(unk64, unkE0, &unk15C);
            BlendInt(unk38, unkB4, &unk130);
            BlendInt(unk3C, unkB8, &unk134);
            BlendFloat(unk90, unk10C, &unk188);
        } else {
            int old = unk04;
            unk198 = 0.0f;
            *(ReverbBlock31*)&unk11C = *(ReverbBlock31*)&unk24;
            if (old != 0) {
                if (unk34 <= -10000) FMOD::DSP::setBypass((void*)old, 1);
                else FMOD::DSP::setBypass((void*)old, 0);
            }
        }
        if (unk04 != 0) {
            ApplyToDSP((ReverbProps*)&unk11C, 0.0f);
            return;
        }
        int* fs = g_fmodEventSystem;
        if (fs != 0) {
            unk11C = unk1A0 - 1;
            void** vt = *(void***)fs;
            typedef int (__stdcall *Fn)(void*, int*);
            ((Fn)vt[0x5c / 4])(fs, &unk11C);
        }
    }
}

