#pragma once
#include "Gff4/TemplateView.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int unk0; T* first; T* last; T* end;
 vector(unsigned count = 0); ~vector();
 __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
 __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
class wstring {
public:
 char pad0[20]; unsigned length; unsigned capacity;
 wstring(); wstring(const wchar_t*); ~wstring();
 wstring& operator=(const wstring&); unsigned find(wchar_t, unsigned pos = 0) const; wstring substr(unsigned, unsigned) const;
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 __forceinline T& operator[](unsigned i) { if (i < this->size()) return std::vector<T>::operator[](i); return s_default; }
};
}
class SoundEventInstance {
public:
 char pad[0xc8];
 SoundEventInstance(); ~SoundEventInstance();
 bool Resolve(const std::wstring&, bool, bool, int);
 void PinProject(bool); void Stop(unsigned char); void Pause(); void Resume();
 bool IsPlaying(int); unsigned char SetPlaybackPositionMs(unsigned long long);
 bool GetParameterInfoByIndex(int, void*); unsigned char SetParameterByIndex(int, const void*); bool Start(int, bool);
};
namespace Core { struct InstanceList { void VectorRemoveValue(void* const& value); }; }
class SoundEmitter {
public:
 char pad0[0x20]; Core::InstanceList instances;
 void AttachInstance(SoundEventInstance*);
};
typedef SoundEmitter Emitter;
class CutscenePlayer {
public:
 char pad0[0xc]; float clock; char pad1[0x84]; int state; char pad2[0x80]; unsigned char unk118; char pad3[0x9b]; unsigned char skipped;
 bool LoadSoundProject(const std::wstring&);
};
namespace Gff4 {
class StructReader {
public:
 TemplateView* GetTemplateView(void*); unsigned char ReadByte(void*, unsigned char*); float ReadFloat(void*, float*);
 std::wstring ReadWStringById(unsigned int, const std::wstring&);
};
}
namespace EC { namespace Cutscene {
class Curve { public: int pad0; struct Data { int* p; __forceinline bool valid() { return p && *p > 0; } } data; };
class Actor {
public:
 char pad0[0x150]; CutscenePlayer* player; char pad1[0x3f0-0x154]; SoundEmitter soundEmitter;
 class Action {
 public:
  Action(Gff4::StructReader*, Actor*); void LoadCurves(Gff4::StructReader*); float EvalCurve(int, float);
  virtual ~Action(); virtual void Update(float, float); virtual void Reset(); virtual void Stop(); virtual void SetPaused(bool); virtual void CollectDependencies(void*); virtual void vf18(); virtual void WantsSubsteps(); virtual void OnBind();
  float start, stop; unsigned char type, category; Actor* actor; bool firstFrame; char pad0[3]; ECBase::ECDynArray<Curve*> curves;
 };
 class ActionSound : public Action {
 public:
  ActionSound(Gff4::StructReader*, Actor*); virtual ~ActionSound(); virtual void Update(float, float); virtual void Stop(); virtual void SetPaused(bool); virtual void vf18();
  SoundEventInstance* unk28; std::wstring unk2C; unsigned char unk48;
 };
};
}}
