#include <xmmintrin.h>
#include <math.h>
namespace std { class wstring { public: int pad[7]; wstring(const char*); ~wstring(); }; }
namespace ECBase {
class ECString : public std::wstring {
public:
 ECString(const char* s) : std::wstring(s) {}
 bool operator==(const ECString&);
 ECString FUN_004C3BC0();
};
}
namespace SmartData { class Attribute { public: int Get(); }; }
class CCObject;
class CGameObjectArray { public: bool GetGameObject(unsigned int, CCObject**); };
class CClientExoApp { public: char pad[0xcc]; CGameObjectArray* stubObject; };
extern CClientExoApp* g_clientExoApp;
extern bool DAT_00B59409;
class SEffectsHolder { public:virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
 virtual unsigned char IsActive();
};
class CCArea { public: int pad; SmartData::Attribute unk4; int GetFirstObjectId(unsigned int*); int GetNextObjectId(unsigned int*); };
namespace Math { struct Vector4f { float x,y,z,w; }; }
class CCObject { public:
 char pad0[4]; SmartData::Attribute objectId; char pad4[0x70-8]; SEffectsHolder fx70;
 char pad74[0xb8-0x74]; ECBase::ECString tagText; char padD4[0x120-0xd4]; Math::Vector4f position; char pad130[0x254-0x130]; int areaId;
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
   bool active = obj->fx70.IsActive() || includeInactive;
   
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




