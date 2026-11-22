extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
 char data[28];
 wstring(); wstring(const wchar_t*); wstring(const char*); ~wstring();
 wstring& operator=(const wstring&);
 wstring operator+(const wstring&) const;
 wstring operator+(const wchar_t*) const;
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
 ECString() {}
 ECString(const wchar_t* s) : std::wstring(s) {}
 ECString(const char* s) : std::wstring(s) {}
 ECString& operator=(const ECString& s) { std::wstring::operator=(s); return *this; }
 ECString operator+(const ECString&) const;
 ECString operator+(const wchar_t*) const;
 ECString* Assign(const wchar_t*);
};
}
struct AddInItem { char pad0[0x38]; ECBase::ECString path; char pad54[0xe4]; int unk138; char pad13c[0x6c]; unsigned char unk1A8; char pad1a9[3]; int unk1AC; char pad1b0[0x20]; };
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
 bool AddOfferSource(const ECBase::ECString*, const ECBase::ECString*, int, bool);
 bool ReleaseOfferSource(const ECBase::ECString&);
};
// FUNCTION: 0x00498DC0
void OfferManager::ApplyTextureQuality(int quality)
{
 if (unk99) {
  ECBase::ECString current, previous;
  int value;
  switch (quality) { default: current.Assign(L"medium"); previous.Assign(L"high"); value = 1; break; case 2: current.Assign(L"high"); previous.Assign(L"medium"); value = 2; break; }
  int count = addIns0.Size();
  for (int i = count - 1; i >= 0; --i) {
   if (addIns0.Get(i).unk1AC != value && addIns0.Get(i).unk1A8) {
    switch (addIns0.Get(i).unk138) { case 0: {
     ECBase::ECString base(L"core");
     base = base + ECBase::ECString("\\") + L"textures" + ECBase::ECString("\\");
     ReleaseOfferSource(addIns0.At(i)->path + ECBase::ECString("\\") + base + L"patch_" + previous);
     ReleaseOfferSource(addIns0.At(i)->path + ECBase::ECString("\\") + base + previous);
     AddOfferSource(&addIns0.At(i)->path, &(base + current + L"\\"), 0x30d3d, true);
     AddOfferSource(&addIns0.At(i)->path, &(base + L"patch_" + current + L"\\"), 0x30d3d, true);
     addIns0.At(i)->unk1AC = value;
    } break; case 1: case 2: {
     ECBase::ECString base(L"core");
     base = base + ECBase::ECString("\\") + L"textures" + ECBase::ECString("\\");
     ReleaseOfferSource(addIns0.At(i)->path + ECBase::ECString("\\") + base + L"patch_" + previous);
     ReleaseOfferSource(addIns0.At(i)->path + ECBase::ECString("\\") + base + previous);
     AddOfferSource(&addIns0.At(i)->path, &(base + current + L"\\"), 0x30d3d, true);
     AddOfferSource(&addIns0.At(i)->path, &(base + L"patch_" + current + L"\\"), 0x30d3d, true);
     addIns0.At(i)->unk1AC = value;
    } break; }
   }
  }
 }
}

