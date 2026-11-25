#pragma once
// GdaTables: free functions (a namespace; the address library names them GdaTables::name).
namespace GdaTables {
void* GetAnimName(unsigned int animId, unsigned char* flag);
bool AnimTypeHasFlag(unsigned int animId, unsigned int mask);
void* GetAnimNameOrEmpty(unsigned int animId);
int __cdecl GetAnimId(void* name);
int GetAnimTransitionTo(unsigned int animId);
int GetAnimState(int animId);
int GetAnimReplacement(int animId);
unsigned char GetAnimDisableLookAt(unsigned int animId);
bool __cdecl GetSyncPlacement(int table, int row, float* percentage, float* angleAttack, float* angleTarget, float* distance);
bool ComputeSyncPlacement(int table, int row, float* partnerPos, float* partnerOrient, float* outPos, float* outFacing);
int __cdecl GetDeathAnimation(unsigned int row, int unsync, int castColumn);
int HasAnimName(int animId);
unsigned char LoadAnimNames();
void ClearAnimNames(void);
}
