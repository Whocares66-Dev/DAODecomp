#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

class CameraRig { public: void SetPosition(float* pos, float w, int mode); char pad0[0x70]; __m128 position; char pad1[0x10]; Quaternion rotation; };
class GameModePartyPicker { public: char pad0[0x58]; CameraRig* camera; bool HandleMessage_PanCameraLeftMessage(void* msg); };
// FUNCTION: 0x00765990
bool GameModePartyPicker::HandleMessage_PanCameraLeftMessage(void* msg) {
 CameraRig* rig = camera;
 __declspec(align(16)) float axis[4], pos[4];
 Quaternion* __restrict q = &rig->rotation;
 float* a = (q->*reinterpret_cast<float* (Quaternion::*)(float*)>(static_cast<void (Quaternion::*)(float*)>(&Quaternion::GetXAxis)))(axis);
 _mm_store_ps(pos, _mm_sub_ps(rig->position, *(__m128*)a));
 camera->SetPosition(pos, 1.0f, 3); return true;
}
