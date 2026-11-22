#pragma optimize("", off)
#define __forceinline __declspec(noinline)
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline
#pragma optimize("", on)
namespace ECBase {
template<class T> class ECDynArray { public: int unk0; T* first; T* last; static T s_default; __forceinline T& operator[](unsigned i) { T* f = first; unsigned n = f ? (unsigned)(last-f) : 0; if (n > i) return ((T* volatile&)first)[i]; return s_default; } };
}
namespace GUI {
class GUIPaperdoll { public:
 char pad0[0x1e4]; char* field_0x1E4; char pad1[0x34]; float unk21C;
 void SetMorphMaterialFloat(void*,void*,int,float); void QueueMorphUpdate(); void SetEyeShadowIntensity(float);
}; }
// FUNCTION: 0x00803450
void GUI::GUIPaperdoll::SetEyeShadowIntensity(float value) {
 ECBase::ECDynArray<ECBase::ECString>* arr = (ECBase::ECDynArray<ECBase::ECString>*)(field_0x1E4 + 0x10);
 unk21C = value;
 if ((*arr)[4]._Mysize) {
  { std::wstring a(L"mml_vTintMaskColours"); std::wstring b(L"FaceM1"); SetMorphMaterialFloat(&b,&a,1,unk21C); }
  QueueMorphUpdate();
 }
}
