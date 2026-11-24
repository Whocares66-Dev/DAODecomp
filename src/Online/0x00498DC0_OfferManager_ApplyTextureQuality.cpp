 // The two headers use the same wstring spelling for different declarations.
 // Keep the STL specialization intact while giving its typedef a distinct name.
#define wstring basic_wstring
#include "ECBase/ECString.h"
#undef wstring

// AddInItem carries its own fixed-layout string and container declarations.
#define vector AddInVector
#define pair AddInPair
#define ECBase AddInText
#include "Legacy/AddInItemStandIns.h"
#undef ECBase
#undef pair
#undef vector

namespace AddInText {
struct OfferPath : ECString {
    OfferPath(const wchar_t* text) : ECString(text) {}
    OfferPath(const char* text) : ECString(text) {}
    OfferPath operator+(const OfferPath&) const;
    OfferPath operator+(const ECString&) const;
    OfferPath operator+(const wchar_t*) const;
};
}
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* begin; T* end; int unkC;
 static T s_default;
 T* At(unsigned int);
 __forceinline unsigned int Size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
 __forceinline T& operator[](unsigned int i) { if (!(i < Size())) _invalid_parameter_noinfo(); return begin[i]; }
 __forceinline T& Get(unsigned int i) { if (i < Size()) return (*this)[i]; return s_default; }
};
}
class OfferManager {
public:
 ECBase::ECDynArray<AddInItem> addIns0; char pad10[0x89]; unsigned char unk99;
 void ApplyTextureQuality(int);
 bool AddOfferSource(const std::wstring*, const std::wstring*, int, bool);
 bool ReleaseOfferSource(const std::wstring&);
};
// FUNCTION: 0x00498DC0
void OfferManager::ApplyTextureQuality(int quality)
{
 if (unk99) {
  AddInText::ECString current, previous;
  int value;
  switch (quality) { default: current.Assign(L"medium"); previous.Assign(L"high"); value = 1; break; case 2: current.Assign(L"high"); previous.Assign(L"medium"); value = 2; break; }
  int count = addIns0.Size();
  for (int i = count - 1; i >= 0; --i) {
   if (addIns0.Get(i).unk1ac != value && addIns0.Get(i).unk1a8) {
    switch (addIns0.Get(i).unk138) { case 0: {
     AddInText::OfferPath base(L"core");
     base = base + AddInText::OfferPath("\\") + L"textures" + AddInText::OfferPath("\\");
     ReleaseOfferSource(static_cast<const AddInText::OfferPath&>(addIns0.At(i)->w38) + AddInText::OfferPath("\\") + base + L"patch_" + previous);
     ReleaseOfferSource(static_cast<const AddInText::OfferPath&>(addIns0.At(i)->w38) + AddInText::OfferPath("\\") + base + previous);
     AddOfferSource(&addIns0.At(i)->w38, &(base + current + L"\\"), 0x30d3d, true);
     AddOfferSource(&addIns0.At(i)->w38, &(base + L"patch_" + current + L"\\"), 0x30d3d, true);
     addIns0.At(i)->unk1ac = value;
    } break; case 1: case 2: {
     AddInText::OfferPath base(L"core");
     base = base + AddInText::OfferPath("\\") + L"textures" + AddInText::OfferPath("\\");
     ReleaseOfferSource(static_cast<const AddInText::OfferPath&>(addIns0.At(i)->w38) + AddInText::OfferPath("\\") + base + L"patch_" + previous);
     ReleaseOfferSource(static_cast<const AddInText::OfferPath&>(addIns0.At(i)->w38) + AddInText::OfferPath("\\") + base + previous);
     AddOfferSource(&addIns0.At(i)->w38, &(base + current + L"\\"), 0x30d3d, true);
     AddOfferSource(&addIns0.At(i)->w38, &(base + L"patch_" + current + L"\\"), 0x30d3d, true);
     addIns0.At(i)->unk1ac = value;
    } break; }
   }
  }
 }
}

