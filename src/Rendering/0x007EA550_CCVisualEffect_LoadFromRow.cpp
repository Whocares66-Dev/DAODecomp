#include <new>
#include "VfxObject.h"
#pragma optimize("", off)
#define throw(...)
#include <xstring>
// Declare the out-of-line copy assignment used by the game.
#pragma push_macro("size_type")
#define size_type size_type; basic_string& operator=(const basic_string&) __pragma(pop_macro("size_type"))
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#pragma optimize("", on)
#include "TwoDimArrayCache.h"
// The cache header carries an older base with the same object layout.
#define TwoDimArrayCache VisualEffectCacheBase
#include "VisualEffectCache.h"
#undef TwoDimArrayCache
#include "Math/VectorUA4f.h"
namespace ECBase { template<class T> class ECStaticArray { public: T* data; unsigned count; static T s_default; T& operator[](unsigned i) { if (i>=count) return s_default; return data[i]; } }; }
extern std::wstring g_emptyWString;
template<> __forceinline std::wstring& ECBase::ECStaticArray<std::wstring>::operator[](unsigned i) { if (i>=count) return g_emptyWString; return data[i]; }
class String { public: int unk0; int buf[4]; int length; unsigned capacity; int WideToLong(); };

struct Entry { char pad0[13]; bool unkD, unkE; char padF[0x2c-0xf]; String color; char pad48[0xb4-0x48]; ECBase::ECStaticArray<std::wstring> names; ECBase::ECStaticArray<float> sizes; };
extern VisualEffectCache g_visualEffectCache;
class SoundEventInstance { public: ~SoundEventInstance(); };
class Stub { public: static bool ReturnFalse(); };
namespace SmartData { class Attribute { public: int Get(); }; }

class AnimBase;
class CCVisualEffect { public:
 virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60(); virtual void vf64(); virtual void v68(); virtual void v6c(); virtual void vf70(const wchar_t*);
 SmartData::Attribute attr; char pad08[0x154-8]; AnimBase* animBase; char pad158[0x44c-0x158]; unsigned row; char pad450[8]; SoundEventInstance* durationSound;
 bool LoadModel(void*,unsigned,bool); bool LoadFromRow(void*,void*,float);
};
struct Descriptor { unsigned row; int unk4; float scale; Math::VectorUA4f* tint; };
namespace Graphics { class IBaseObject { public: virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94(); virtual void v98(); virtual void SetFlagBits(unsigned); }; }
class AnimBaseLods { public: int unk0; Graphics::IBaseObject* currentModel; }; class AnimBase { public: int pad0[6]; AnimBaseLods* lods; };
extern wchar_t DAT_00ADEE0C[];
__forceinline const wchar_t* StringChars(const std::wstring& text) { const wchar_t* p = text.heap; if (text._Myres < 8) p = text.buffer; return p; }
__forceinline Graphics::IBaseObject* CurrentModel(AnimBase* anim) { return anim->lods->currentModel; }
#pragma strict_gs_check(on)
// FUNCTION: 0x007EA550
bool CCVisualEffect::LoadFromRow(void* descriptor, void* crustTarget, float size)
{
 
 Descriptor* desc = (Descriptor*)descriptor;
 row = desc->row;
 Math::VectorUA4f* suppliedTint = desc->tint;
 Math::VectorUA4f* tint = 0;
 if (!suppliedTint) {
   Entry* entry = (Entry*)reinterpret_cast<TwoDimArrayCache*>(&g_visualEffectCache)->GetEntry(row);
   String& colorString = entry->color;
   unsigned color = colorString.WideToLong();
   if (color) {
     float a = (float)(color >> 24) / 255.0;
     float r = (float)((color >> 16) & 255) / 255.0;
     float g = (float)((color >> 8) & 255) / 255.0;
     float b = (float)(color & 255) / 255.0;
     tint = new Math::VectorUA4f(r,g,b,a);
   }
 }
 ECBase::ECStaticArray<std::wstring>* names = &((Entry*)reinterpret_cast<TwoDimArrayCache*>(&g_visualEffectCache)->GetEntry(row))->names;
 unsigned sizeKey = row;
 ECBase::ECStaticArray<float>* sizes = &((Entry*)reinterpret_cast<TwoDimArrayCache*>(&g_visualEffectCache)->GetEntry(sizeKey))->sizes;
 std::wstring name((*names)[0]);
 float baseSize = (*sizes)[0];
 if (size > 0.0f && baseSize > 0.0f) {
   unsigned count=0;
   for (unsigned j=0; j<names->count && (*names)[j]._Mysize; ++j) ++count;
   for (unsigned i=1; i<count; ++i) {
     if (!(size > (*sizes)[i-1])) break;
     if (size <= (*sizes)[i]) {
       float& lower = (*sizes)[i-1];
       float& upper = (*sizes)[i];
       double lowerDistance = size - lower;
       float upperDistance = upper - size;
       if (upperDistance >= lowerDistance) {
         name = (*names)[i-1]; baseSize = (*sizes)[i-1];
       } else {
         name = (*names)[i]; baseSize = (*sizes)[i];
       }
       break;
     }
     if (i+1 >= count) { name = (*names)[i]; baseSize=(*sizes)[i]; }
   }
 }
 name = ((ECBase::ECString&)name).Trim(DAT_00ADEE0C);
 unsigned crustKey = row;
 Entry* crustEntry = (Entry*)reinterpret_cast<TwoDimArrayCache*>(&g_visualEffectCache)->GetEntry(crustKey);
 bool crust = crustEntry->unkE;
 if (crust == true && !crustTarget) return false;
 if (!LoadModel(&name,(unsigned)crustTarget,crust)) return false;
 if (Stub::ReturnFalse()) vf70(StringChars(name));
 unsigned flagKey = row;
 Entry* flagEntry = (Entry*)reinterpret_cast<TwoDimArrayCache*>(&g_visualEffectCache)->GetEntry(flagKey);
 if (flagEntry->unkD) { Graphics::IBaseObject* obj = CurrentModel(animBase); if (obj) obj->SetFlagBits(0x2000); }
 if (durationSound) { delete durationSound; durationSound=0; }
 float ratio=1.0f; if (size>0.0f && baseSize>0.0f) ratio=size/baseSize;
 ((VfxObject*)this)->SetScale(desc->scale * ratio);
 if (desc->tint) ((VfxObject*)this)->SetTint(desc->tint); else if (tint) ((VfxObject*)this)->SetTint(tint);
 if (tint) delete tint;
 std::wstring label;
 ECBase::ECString::Format(&label,(unsigned short*)L"(%u)%ls",attr.Get(),StringChars(name));
 vf70(StringChars(label)); vf64();
 return true;
}
