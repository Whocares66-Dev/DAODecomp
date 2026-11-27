#pragma once
// GdaTables: free functions (a namespace; the address library names them GdaTables::name).
namespace ECBase { class ECString; }
namespace GdaTables {
// The name ECString of s_animNameById (0x00C32710, anim id -> ECString); AnimBase::StopAnimation 0x00A606B0
// compares GetAnimNameOrEmpty's result with ECString::operator==, AnimBase::IsAnimationLooping 0x00A5E940 passes
// GetAnimName's to FindTreeNameForClip(const ECString*)
ECBase::ECString* GetAnimName(unsigned int animId, unsigned char* flag);
bool AnimTypeHasFlag(unsigned int animId, unsigned int mask);
ECBase::ECString* GetAnimNameOrEmpty(unsigned int animId);
int __cdecl GetAnimId(void* name);
int GetAnimTransitionTo(unsigned int animId);
int GetAnimState(int animId);
int GetAnimReplacement(int animId);
unsigned char GetAnimDisableLookAt(unsigned int animId);
bool __cdecl GetSyncPlacement(int table, int row, float* percentage, float* angleAttack, float* angleTarget, float* distance);
bool ComputeSyncPlacement(int table, int row, float* partnerPos, float* partnerOrient, float* outPos, float* outFacing);
int __cdecl GetDeathAnimation(unsigned int row, int unsync, int castColumn);
bool HasAnimName(int animId);
unsigned char LoadAnimNames();
void ClearAnimNames(void);
}
