#include <xmmintrin.h>
#include <math.h>
// The SDK bit-test signatures conflict with VC8 intrinsics.
#include <intrin.h>
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// Supply the narrow constructor overload and tag filter used by this caller.
#include <xstring>
#pragma push_macro("size_type")
#define size_type size_type; basic_string(const char*) __pragma(pop_macro("size_type"))
#define AssignInt(a, b) AssignInt(a, b); ECString FUN_004C3BC0(); ECString(const char* text) : std::wstring(text) {}
#include "ECBase/ECString.h"
#undef AssignInt
// Isolate the effects header's one-parameter vector from the VC8 STL.
#define vector EffectsVector
#include "SEffectsHolder.h"
#undef vector
namespace SmartData { class Attribute { public: int Get(); }; }
class CCObject;
class CGameObjectArray { public: bool GetGameObject(unsigned int, CCObject**); };
class CClientExoApp { public: char pad[0xcc]; CGameObjectArray* stubObject; };
extern CClientExoApp* g_clientExoApp;
extern bool DAT_00B59409;
class CCArea { public: int pad; SmartData::Attribute unk4; int GetFirstObjectId(unsigned int*); int GetNextObjectId(unsigned int*); };
namespace Math { struct Vector4f { float x,y,z,w; }; }
class CCObject { public:
 char pad0[4]; SmartData::Attribute objectId; char pad4[0x70-8]; __declspec(align(4)) char fx70[sizeof(SEffectsHolder)];
 char pad74[0xb8-0x70-sizeof(SEffectsHolder)]; ECBase::ECString tagText; char padD4[0x120-0xd4]; Math::Vector4f position; char pad130[0x254-0x130]; int areaId;
 CCArea* Area();
 int FindNearestByTag(ECBase::ECString*, unsigned char, float, unsigned char*);
};
__forceinline bool InArea(CCObject* obj, CCArea* area) {
 int objectArea = obj->areaId;
 return objectArea == area->unk4.Get();
}
// FUNCTION: 0x006973B0
int CCObject::FindNearestByTag(ECBase::ECString* tag, unsigned char includeInactive, float maxDistance, unsigned char* found)
{

 int bestIndex = -1;
 int haveBest = maxDistance != 0.0f;
 float bestDist = maxDistance;
 CCArea* area = Area();
 if (!area || *tag == ECBase::ECString("")) return -1;
 __declspec(align(16)) Math::Vector4f origin; *(__m128*)&origin = *(__m128*)&position;
 if (found) *found = 0;
 unsigned int id;
 int r = area->GetFirstObjectId(&id);
 while (r == 1) {
   CCObject* ptr;
   CGameObjectArray* objects = g_clientExoApp->stubObject;
   if (objects->GetGameObject(id, &ptr) != DAT_00B59409) {
     r = area->GetNextObjectId(&id);
     continue;
   }
   CCObject* obj = ptr;
   __declspec(align(16)) Math::Vector4f pos; *(__m128*)&pos = *(__m128*)&obj->position;
   bool active = (unsigned char)((SEffectsHolder*)obj->fx70)->IsActive() || includeInactive;
   
   if (active == true && InArea(obj, area) && obj->tagText == tag->FUN_004C3BC0()) {
      if (haveBest) {
        if (found) *found = 1;
        __declspec(align(16)) Math::Vector4f diff; *(__m128*)&diff = _mm_sub_ps(*(__m128*)&pos, *(__m128*)&origin);
        float sq = diff.x*diff.x + diff.y*diff.y + diff.z*diff.z;
        float dist = (float)sqrt(sq);
        if (!(dist <= bestDist)) goto next;
      }
      {
        __declspec(align(16)) Math::Vector4f diff; *(__m128*)&diff = _mm_sub_ps(*(__m128*)&pos, *(__m128*)&origin);
        float sq = diff.x*diff.x + diff.y*diff.y + diff.z*diff.z;
        bestDist = (float)sqrt(sq);
      }
      bestIndex = obj->objectId.Get();
      haveBest = 1;
   }
next:
   r = area->GetNextObjectId(&id);
 }
 return bestIndex;
}




