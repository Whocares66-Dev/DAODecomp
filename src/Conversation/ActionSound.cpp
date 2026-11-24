#include "../../include/EC/Cutscene/Actor/ActionSound.h"
#include "Gff4/StructReader.h"

// VC8 passes the result string in the first, hidden stack argument.
typedef std::wstring (Gff4::StructReader::*ReadStringValue)(unsigned int, const std::wstring&);

#include <string>
namespace std {
template<> wstring::basic_string();
template<> wstring::~basic_string();
template<> wstring& wstring::operator=(const wstring&);
template<> wstring::size_type wstring::find(wchar_t, wstring::size_type) const;
template<> wstring wstring::substr(wstring::size_type, wstring::size_type) const;
}

struct SoundParamInfo { int unk0; float unk4, lo, hi; int unk10, unk14; };

extern "C" void __cdecl _invalid_parameter_noinfo();

void operator delete(void* p);

#include <stddef.h>
namespace {
typedef EC::Cutscene::Actor::ActionSound StdLayoutClass0;
typedef char StdOffset0_unk28[offsetof(StdLayoutClass0, unk28) == 0x28 ? 1 : -1];
typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];
typedef char StdOffset0_unk48[offsetof(StdLayoutClass0, unk48) == 0x48 ? 1 : -1];
}

// From src/Conversation/0x007CD2D0_EC_Cutscene_Actor_ActionSound_Stop.cpp
// FUNCTION: 0x007CD2D0
void EC::Cutscene::Actor::ActionSound::Stop()
{
    if (unk28 != 0) {
        unk28->Stop(1);
        unk48 = 0;
    }
}

// From src/Conversation/0x007CD2F0_EC_Cutscene_Actor_ActionSound_SetPaused.cpp
// FUNCTION: 0x007CD2F0
void EC::Cutscene::Actor::ActionSound::SetPaused(bool paused)
{
    if (unk28 != 0) {
        if (paused) {
            unk28->Pause();
            return;
        }
        unk28->Resume();
    }
}

// From src/Conversation/0x007D3100_EC_Cutscene_Actor_ActionSound_Update.cpp
// FUNCTION: 0x007D3100
void EC::Cutscene::Actor::ActionSound::Update(float dt, float tLocal)
{
    unsigned idx = 0;
    while (true) {
        if (idx >= curves.size()) break;
        if (CurveAt(idx)->HasVertices() && unk28) {
            SoundParamInfo info;
            float v = EvalCurve(idx, (volatile float&)tLocal);
            if (unk28->GetParameterInfoByIndex(idx, &info)) {
                float val = (float)((v + 100.0) / 100.0);
                if (val > info.hi) val = info.hi;
                if (val < info.lo) val = info.lo;
                info.unk4 = val;
                unk28->SetParameterByIndex(idx, &info);
            }
        }
        ++idx;
    }
    if (tLocal < 0.001 && tLocal - dt <= 0.0) {
        if (unk28 && !unk28->IsPlaying(1)) unk48 = 0;
    }
    if (unk28 && !unk28->IsPlaying(1) && !unk48) {
        CutscenePlayer* player = actor->player;
        if (player->state == 5) {
            if (player->clock < stop && !player->field_0x118) {
                float d = player->clock - start;
                unk48 = unk28->Start(0, true);
                float zero = 0.0f;
                if (d > zero) unk28->SetPlaybackPositionMs((unsigned long long)(__int64)(d * 1000.0));
            }
        } else {
            unk48 = unk28->Start(0, true);
        }
    }
}

// From src/Conversation/0x007D91A0_EC_Cutscene_Actor_ActionSound_ActionSound.cpp
// FUNCTION: 0x007D91A0
EC::Cutscene::Actor::ActionSound::~ActionSound()
{
    if (unk28 != 0) {
        SoundEventInstance* local = unk28;
        Emitter* em = reinterpret_cast<SoundEmitter*>(actor->soundEmitterStorage);
        em->instances.RemoveValue(local);
        if (actor->player->skipped == 0) {
            unk28->PinProject(true);
        } else {
            if (unk28 == 0) goto done;
            delete unk28;
        }
        unk28 = 0;
    }
done:;
}

// From src/Conversation/0x007DA670_EC_Cutscene_Actor_ActionSound_ActionSound.cpp
// FUNCTION: 0x007DA670
EC::Cutscene::Actor::ActionSound::ActionSound(Gff4::StructReader* reader, EC::Cutscene::Actor* actor) : Action(reader, actor)
{
    unk28 = 0;
    unk48 = 0;
    unk2C = (reader->*reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(0x1626, std::wstring());
    if (unk2C.size() != 0) {
        std::wstring sub = unk2C.substr(0, unk2C.find(L'/'));
        this->actor->player->LoadSoundProject(sub);
        unk28 = new SoundEventInstance();
        if (!unk28->Resolve(unk2C, false, false, 0) && unk28 != 0) {
            delete unk28;
            unk28 = 0;
        }
        if (unk28 != 0) {
            reinterpret_cast<SoundEmitter*>(this->actor->soundEmitterStorage)->AttachInstance(unk28);
        }
    }
}
