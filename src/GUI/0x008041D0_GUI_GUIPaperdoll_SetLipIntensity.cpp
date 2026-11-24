#include <windows.h>
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
// Preserve the original out-of-line string construction and cleanup calls.
#pragma push_macro("__forceinline")
#define __forceinline __declspec(noinline)
#pragma push_macro("throw")
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
void __cdecl operator delete(void*) throw();
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#pragma pop_macro("__forceinline")

namespace ECBase {

template<class T> class ECDynArray { public: int unk0; T* first; T* last; static T s_default; __forceinline T& operator[](unsigned i) { T* f = first; unsigned n = f ? (unsigned)(last-f) : 0; if (n > i) return ((T* volatile&)first)[i]; return s_default; } };
}
namespace GUI {
class GUIPaperdoll { public:
 char pad0[0x1e4]; char* field_0x1E4; char pad1[0xD4]; float unk2BC;
 void SetMorphMaterialFloat(const ECBase::ECString&, const ECBase::ECString&,int,float); void QueueMorphUpdate(); void SetLipIntensity(float);
}; }
// FUNCTION: 0x008041D0
void GUI::GUIPaperdoll::SetLipIntensity(float value) {
 ECBase::ECDynArray<ECBase::ECString>* arr = (ECBase::ECDynArray<ECBase::ECString>*)(field_0x1E4 + 0x10);
 unk2BC = value;
 if ((*arr)[1].size()) {
  { SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours",0,unk2BC); }
  QueueMorphUpdate();
 }
}

