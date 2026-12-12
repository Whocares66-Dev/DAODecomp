#pragma once
// GdaTables: free functions (a namespace; the address library names them
// GdaTables::name).
namespace ECBase
{
class ECString;
}
namespace Math
{
class Vector4f;
}
namespace GdaTables
{
// The name ECString of s_animNameById (0x00C32710, anim id -> ECString);
// AnimBase::StopAnimation 0x00A606B0 compares GetAnimNameOrEmpty's result with
// ECString::operator==, AnimBase::IsAnimationLooping 0x00A5E940 passes
// GetAnimName's to FindTreeNameForClip(const ECString*)
ECBase::ECString *GetAnimName(int animId,
                              bool *outFound);                // 0x005CB720
bool AnimTypeHasFlag(unsigned int animId, unsigned int mask); // 0x005CA610
ECBase::ECString *GetAnimNameOrEmpty(unsigned int animId);    // 0x005CB810
int __cdecl GetAnimId(const ECBase::ECString &name);          // 0x005CB780
int GetAnimTransitionTo(unsigned int animId);                 // 0x005CA6B0
int GetAnimState(int animId);                                 // 0x005CA710
int GetAnimReplacement(int animId);                           // 0x005CA6E0
unsigned char GetAnimDisableLookAt(unsigned int animId);      // 0x005CA660
bool __cdecl GetSyncPlacement(int table, int row, float *percentage, float *angleAttack, float *angleTarget,
                              float *distance); // 0x005CA7B0
bool ComputeSyncPlacement(int table, int row, const Math::Vector4f *partnerPos, const Math::Vector4f *partnerOrient,
                          Math::Vector4f *outPos, Math::Vector4f *outFacing); // 0x005CA860
int __cdecl GetDeathAnimation(unsigned int row, bool unsync,
                              bool castColumn); // 0x005CA740
unsigned char HasAnimName(int animId);          // 0x005CAAF0
unsigned char LoadAnimNames();                  // 0x005CB4F0
void ClearAnimNames(void);                      // 0x005CB690
} // namespace GdaTables
