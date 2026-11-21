#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace std { struct wstring { int data[7]; wstring& operator=(const wstring&); }; }
namespace Math {  }
namespace GUI { namespace HeadPreset {
struct MaterialVector { std::wstring name; std::wstring texture; int unk38; Math::VectorUA4f vector; };
}}
namespace std {
template<class I, class T> void fill(I, I, const T&);
template<> void fill<GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector>(GUI::HeadPreset::MaterialVector* first, GUI::HeadPreset::MaterialVector* last, const GUI::HeadPreset::MaterialVector& value) {
 if (first != last) do {
  first->name = value.name;
  first->texture = value.texture;
  first->unk38 = value.unk38;
  first->vector.Math::VectorUA4f::VectorUA4f(&value.vector);
  ++first;
 } while (first != last);
}
}
// FUNCTION: 0x007B28A0 std::fill<GUI::HeadPreset::MaterialVector *,GUI::HeadPreset::MaterialVector>
