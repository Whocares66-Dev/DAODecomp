#include "CResGFF.h"
#include "CCTriggerAudioMusicVolume.h"
#include "SoundManager.h"
#include "CClientExoApp.h"
#include "Gff4/RootedFile.h"

// From src/Audio/0x00799350_CCTriggerAudioMusicVolume_SetEnterState.cpp
// FUNCTION: 0x00799350
void CCTriggerAudioMusicVolume::SetEnterState(int enterState) {
  unk510 = enterState;
  if (unk520) {
    OnEnter(true);
  }
}

// From src/Audio/0x00799380_CCTriggerAudioMusicVolume_OnEnter.cpp
// FUNCTION: 0x00799380
void CCTriggerAudioMusicVolume::OnEnter(bool controlled) {
  if (controlled) {
    float state = (float)unk510;
    ((SoundManager *)SoundManager::Get())->SetMusicIntensity(state, unk518);
    unk520 = 1;
  }
}

// From src/Audio/0x00799A80_CCTriggerAudioMusicVolume_OnExit.cpp
// FUNCTION: 0x00799A80
void CCTriggerAudioMusicVolume::OnExit(bool controlled) {
  if (controlled) {
    if (g_clientExoApp->GetGameMode() != 9) {
      float state = (float)unk514;
      ((SoundManager *)SoundManager::Get())->SetMusicIntensity(state, unk51C);
      unk520 = 0;
    }
  }
}

// From src/Audio/0x00799AD0_CCTriggerAudioMusicVolume_ReadFields.cpp
// FUNCTION: 0x00799AD0
int CCTriggerAudioMusicVolume::ReadFields(CResGFF *gff, unsigned int *gffStruct,
                                          unsigned int mode) {
  void *structHandle = gffStruct;
  unk510 = ((CResGFF *)gff)
               ->ReadFieldINT((unsigned int *)structHandle, "EnterState",
                              (int *)&gffStruct, 0);
  unk514 = ((CResGFF *)gff)
               ->ReadFieldINT((unsigned int *)structHandle, "ExitState",
                              (int *)&gffStruct, 0);
  unk518 = (float)((CResGFF *)gff)
               ->ReadFieldINT((unsigned int *)structHandle, "EnterStateDelay",
                              (int *)&gffStruct, 0) *
           0.0010000000474974513;
  unk51C = (float)((CResGFF *)gff)
               ->ReadFieldINT((unsigned int *)structHandle, "ExitStateDelay",
                              (int *)&gffStruct, 0) *
           0.0010000000474974513;
  if (gffStruct != 0) {
    if (CCTrigger::ReadFields(gff, (unsigned int *)structHandle, mode) != 0) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: 0x0079B440
CCTriggerAudioMusicVolume::CCTriggerAudioMusicVolume() {
  unk518 = 0.0f;
  unk510 = 0;
  unk51C = 0.0f;
  unk514 = 0;
  unk520 = 0;
}

// From src/Audio/0x0079B4A0_CCTriggerAudioMusicVolume_GetDataClass.cpp
// FUNCTION: 0x0079B4A0
int CCTriggerAudioMusicVolume::GetDataClass() { return s_dataClass; }

// From src/Audio/0x0079BC80_CCTriggerAudioMusicVolume_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BC80
void __cdecl CCTriggerAudioMusicVolume::RegisterSaveStruct(void *registry) {
  Gff4::Template fr(0x4d415254);
  CCTriggerAudioMusicVolume::DefineSaveStruct(&fr, registry);
  s_dataClass = ((Gff4::RootedFile *)registry)->AddTemplate(&fr);
}
