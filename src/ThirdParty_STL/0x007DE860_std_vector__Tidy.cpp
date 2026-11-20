#pragma inline_depth(255)
#include <vector>
#include <memory>
#include <utility>
#include <string>
namespace std { template<> vector<wstring>::~vector(); }
namespace ECBase { struct ECString { int unk0; }; template<class T> struct ECDynArray { int unk[4]; }; }
namespace CutscenePlayer {
struct Quaternion { float x,y,z,w; };
struct BindRecord {
 unsigned objectId; float position[3]; float facing[3]; float finalPos[3]; Quaternion finalOri; bool putBack;
 std::vector<std::wstring> animationTreeNames;
};
}
// FUNCTION: 0x007DE860 std::vector<CutscenePlayer::BindRecord>::_Tidy
template class std::vector<CutscenePlayer::BindRecord>;


