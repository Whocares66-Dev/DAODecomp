#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace FacialAnimation { namespace FacialAnimationPlayer { struct PoseEntry { int d[22]; PoseEntry& operator=(const PoseEntry& o) { d[0]=o.d[0]; d[1]=o.d[1]; d[2]=o.d[2]; d[3]=o.d[3]; d[4]=o.d[4]; d[5]=o.d[5]; d[6]=o.d[6]; d[7]=o.d[7]; d[8]=o.d[8]; d[9]=o.d[9]; d[10]=o.d[10]; d[11]=o.d[11]; d[12]=o.d[12]; d[13]=o.d[13]; d[14]=o.d[14]; d[15]=o.d[15]; d[16]=o.d[16]; d[17]=o.d[17]; d[18]=o.d[18]; d[19]=o.d[19]; d[20]=o.d[20]; d[21]=o.d[21]; return *this; } bool operator==(const PoseEntry& o) const { return d[0]==o.d[0]; } bool operator<(const PoseEntry& o) const { return d[0]<o.d[0]; } };  } }
namespace std { template<class I, class O> O copy_backward(I first, I last, O result, int extra) { (void)extra; return std::copy_backward(first,last,result); } }
// FUNCTION: 0x0084F070 std::copy_backward<FacialAnimation::FacialAnimationPlayer::PoseEntry*,FacialAnimation::FacialAnimationPlayer::PoseEntry*>
void* g_0_0 = (void*)(FacialAnimation::FacialAnimationPlayer::PoseEntry*(*)(FacialAnimation::FacialAnimationPlayer::PoseEntry*,FacialAnimation::FacialAnimationPlayer::PoseEntry*,FacialAnimation::FacialAnimationPlayer::PoseEntry*,int))&std::copy_backward<FacialAnimation::FacialAnimationPlayer::PoseEntry*,FacialAnimation::FacialAnimationPlayer::PoseEntry*>;
void* g_0_1 = (void*)(FacialAnimation::FacialAnimationPlayer::PoseEntry*(*)(FacialAnimation::FacialAnimationPlayer::PoseEntry*,FacialAnimation::FacialAnimationPlayer::PoseEntry*,FacialAnimation::FacialAnimationPlayer::PoseEntry*,int))&stdext::unchecked_copy_backward<FacialAnimation::FacialAnimationPlayer::PoseEntry*,FacialAnimation::FacialAnimationPlayer::PoseEntry* >;




