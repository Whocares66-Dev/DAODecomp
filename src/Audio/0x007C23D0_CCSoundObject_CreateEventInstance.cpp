#include <math.h>
#include <xmmintrin.h>
namespace std {
class wstring { public:
 int pad0; wchar_t data[8]; unsigned int size; int capacity;
 ~wstring();
 unsigned int find(const wstring& s, unsigned int pos) const;
};
}
namespace ECBase { class ECString : public std::wstring { public:
 ECString Left(unsigned int n);
 int FUN_004C1090(const wchar_t* s, unsigned int pos);
}; }
class String : public ECBase::ECString { public: std::wstring ToLowerAscii(); };
extern std::wstring DAT_00C38BE8;
struct EventProperties { int v[20]; };
class SoundEventInstance { public:
 char pad[0xbd]; unsigned char occludable; char pad2[0xc8-0xbe];
 SoundEventInstance(); ~SoundEventInstance();
 bool Resolve(void*, bool, bool, int);
 bool GetEventProperties(void*, bool);
 bool SetEventProperties(EventProperties*);
};
namespace Math { struct __declspec(align(16)) Vector4f { float x,y,z,w; }; }
class CCObject { public:
 char pad[0x74];
 void SetPosition(const Math::Vector4f*, bool);
 void SetOrientation(const __m128*);
};
class CCSoundObject : public CCObject { public:
 char pad0[0x120-0x74]; float field_0x120, field_0x124, field_0x128; int pad1;
 float field_0x130, field_0x134, field_0x138; char pad2[0x440-0x13c];
 SoundEventInstance* eventInstance; std::wstring sound; int pad3[7];
 float volume, pitch; int fadeInMs, fadeOutMs; float maxDistanceMult, coneInside, coneOutside, coneVolume;
 char pad4[7]; unsigned char occludable;
 int CreateEventInstance();
};
__forceinline float DecibelToLinear(float v) { return (float)pow(10.0, (double)(float)(v / 20.0)); }
// FUNCTION: 0x007C23D0
int CCSoundObject::CreateEventInstance() {
 if (sound.size != 0) {
   eventInstance = new SoundEventInstance();
   bool flag = true;
   int n = ((ECBase::ECString*)&sound)->FUN_004C1090(L"/", 0);
   if (n > 0) {
     std::wstring lower = ((String*)&((ECBase::ECString*)&sound)->Left(n))->ToLowerAscii();
     if (lower.find(DAT_00C38BE8, 0) == 0) flag = false;
   }
   if (!eventInstance->Resolve(&sound, true, flag, 0)) {
      if (eventInstance) { delete eventInstance; eventInstance = 0; }
      return false;
   }
   eventInstance->occludable = occludable;
 }
 struct { float x,y,z,w; } orient;
 Math::Vector4f pos; pos.x=field_0x120; pos.y=field_0x124; pos.z=field_0x128;
 orient.x=field_0x130; orient.y=field_0x134; orient.z=field_0x138;
 SetPosition(&pos,true); SetOrientation((const __m128*)&orient);
 if (maxDistanceMult > 0.0f) {
   EventProperties props;
   if (eventInstance->GetEventProperties(&props,true)) {
     if (volume <= 0.0f) {
       float t=DecibelToLinear(volume); t = (volatile float&)t; if(t<=0.001f)t=0.0f;
       ((float*)props.v)[1] *= t;
     }
     ((float*)props.v)[2] = pitch + ((float*)props.v)[2];
     props.v[17]=fadeInMs; props.v[18]=fadeOutMs;
     ((float*)props.v)[8] *= maxDistanceMult; ((float*)props.v)[7] *= maxDistanceMult;
     ((float*)props.v)[10]=coneInside; ((float*)props.v)[11]=coneOutside;
     if(coneVolume<=0.0f) {
       float t=DecibelToLinear(coneVolume); t = (volatile float&)t; if(t<=0.001f)t=0.0f;
       ((float*)props.v)[12] *= t;
     }
     eventInstance->SetEventProperties(&props);
   }
 }
 return true;
}
