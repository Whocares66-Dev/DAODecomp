// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4: all 358 bytes identical, only destructor name rejected. Defining StringMap<int>::Insert in this file preserves the address-taken loop index in esi and spills this; inline GetBoneName with integer offset then base addition fixes addressing; inline FxWString::GetData fixes all remaining register/order differences. NAME: 0x0084C6F0 OC3Ent::Face::FxString::~FxString cannot be right because the temporary at esp+0x28 is an 8-byte FxWString returned by FxString::ToWide (its matched implementation calls FxWString::FxWString), while the narrow Substring temporary is 12 bytes and destroyed inline through FxFree. This destructor address needs the FxWString destructor alias or folded-code treatment; renaming the wide class to FxString would falsify the types.
#include <windows.h>
namespace std { class wstring { public: char pad[20]; unsigned size, res; wstring(const wchar_t*); wstring(const wstring&); ~wstring(); }; }
namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxWString { public: wchar_t* data; int unk4; ~FxWString(); __forceinline const wchar_t* GetData() const { return data; } };
class FxString { public: void* data; unsigned len, size; ~FxString() { FxFree(data, len); data = 0; size = 0; len = 0; } FxString Substring(unsigned pos, unsigned count); FxWString ToWide(); };
class FxName { public: FxString& GetAsString(); };
class FxActor { public: char pad[16]; char* entries; int unk14; unsigned count; __forceinline FxName* GetBoneName(unsigned index) { unsigned offset = index*0x58; offset += (unsigned)entries; return (FxName*)(offset+4); } };
} }
template<class T> class StringMap { public: StringMap(int); ~StringMap(); unsigned char Insert(const std::wstring&, const unsigned&); void* insert(int*, void*); int pad[18]; };
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(); virtual int GetBoneIndex(void*); }; }
namespace FacialAnimation { class IFacialAnimationBlueprint {}; class FacialAnimationBlueprint : public Graphics::IMemoryFootprint, public IFacialAnimationBlueprint { public: FacialAnimationBlueprint(OC3Ent::Face::FxActor*); virtual ~FacialAnimationBlueprint(); virtual void GetMemoryFootprint(); virtual int GetBoneIndex(void*); virtual void vf0C(); OC3Ent::Face::FxActor* actor; StringMap<int> boneIndices; }; }
template<class T> unsigned char StringMap<T>::Insert(const std::wstring& key, const unsigned& value) {
 struct Pair { std::wstring first; unsigned second; Pair(const std::wstring& k, unsigned v) : first(k), second(v) {} };
 Pair p(key, value); int out[3];
 return *((unsigned char*)insert(out, &p)+8);
}
// FUNCTION: 0x0084D4F0
FacialAnimation::FacialAnimationBlueprint::FacialAnimationBlueprint(OC3Ent::Face::FxActor* param) : actor(param), boneIndices(0) {
 std::wstring defaultName(L"default_");
 unsigned pos = defaultName.size;
 for (unsigned i = 0; i < param->count; ++i) {
  OC3Ent::Face::FxName* name = param->GetBoneName(i);
  OC3Ent::Face::FxString& text = name->GetAsString();
  std::wstring key(text.Substring(pos, 0xffffffff).ToWide().GetData());
  boneIndices.Insert(key, i);
 }
}


