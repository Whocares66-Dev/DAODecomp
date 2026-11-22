#include <intrin.h>
namespace std {
class wstring {
public:
 int unk0; wchar_t buf[8]; unsigned size, capacity;
 wstring(); wstring(const wchar_t*); wstring(const char*); ~wstring();
 wstring& operator=(const wstring&);
 __forceinline wstring(const char* s, int) { this->std::wstring::wstring(s); }
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
 ECString() {} __forceinline ECString(const wchar_t* s) : std::wstring(s) {} ECString(const char*);
 __forceinline ECString& operator=(const ECString& other) { std::wstring::operator=(other); return *this; }
 ECString* Assign(const wchar_t*);
 ECString operator+(const std::wstring&) const;
 ECString operator+(const wchar_t*) const;
};
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; int unkC;
 static T s_default;
 T* At(unsigned int);
 __forceinline T& FirstAt(unsigned i) { if (first) { unsigned n=(unsigned)(last-first); if (i<n) { _WriteBarrier(); return first[i]; } } return s_default; }
 __forceinline T& operator[](unsigned i) { if (first) { unsigned n=(unsigned)(last-first); if (i<n) { _ReadWriteBarrier(); return first[i]; } } return s_default; }
};
}
struct AddInRecord {
 char pad0[0x1c]; ECBase::ECString name; char pad38[0x150-0x38]; int unk150; char pad154[9]; char unk15D; char pad15E[0x177-0x15e]; char unk177; int unk178; char pad17C[0x2a4-0x17c];
};
class AddInsManager : public ECBase::ECDynArray<AddInRecord> {
public:
 char pad10[0x2f4-0x10]; char unk2F4;
 bool AddFolderSource(const void*,const void*,int,bool);
 bool ReleaseFolderSource(const void*);
 void SetTextureQualitySources(int);
};
// FUNCTION: 0x005EE270
void AddInsManager::SetTextureQualitySources(int quality)
{
 if (!unk2F4) return;
 ECBase::ECString current, previous;
 int desired;
 switch (quality) { default: current.Assign(L"medium"); previous.Assign(L"high"); desired=1; break; case 2: current.Assign(L"high"); previous.Assign(L"medium"); desired=2; break; }
 int priority=0x2325;
 int count; if (!first) count=0; else count=last-first;
 for (int i = count-1; i>=0; --i, priority-=7) {
  if (FirstAt(i).unk15D) {
   if ((*this)[i].unk178 != desired && (*this)[i].unk177) {
    int type=At(i)->unk150;
    switch (type) { case 0: {
     ECBase::ECString path(L"core");
     path = path + std::wstring("\\", 0) + L"textures" + std::wstring("\\", 0);
     ReleaseFolderSource(&(At(i)->name + std::wstring("\\", 0) + path + L"patch_" + previous));
     ReleaseFolderSource(&(At(i)->name + std::wstring("\\", 0) + path + previous));
     AddFolderSource(&At(i)->name, &(path + current + L"\\"), priority, true);
     AddFolderSource(&At(i)->name, &(path + L"patch_" + current + L"\\"), priority, true);
     At(i)->unk178=desired;
    } break; default: switch ((unsigned)(type-1)) { case 0: case 1: {
     ECBase::ECString path(L"core");
     path = path + std::wstring("\\", 0) + L"textures" + std::wstring("\\", 0);
     ReleaseFolderSource(&(At(i)->name + std::wstring("\\", 0) + path + L"patch_" + previous));
     ReleaseFolderSource(&(At(i)->name + std::wstring("\\", 0) + path + previous));
     AddFolderSource(&At(i)->name, &(path + current + L"\\"), priority, true);
     AddFolderSource(&At(i)->name, &(path + L"patch_" + current + L"\\"), priority, true);
     At(i)->unk178=desired;
    } break; default: continue; } break; }
   }
  } else if ((*this)[i].unk178) {
   ECBase::ECString path(L"core");
   path = path + std::wstring("\\", 0) + L"textures" + std::wstring("\\", 0);
   ReleaseFolderSource(&((*this)[i].name + std::wstring("\\", 0) + path + L"patch_" + previous));
   ReleaseFolderSource(&((*this)[i].name + std::wstring("\\", 0) + path + previous));
   (*this)[i].unk178=0;
  }
 }
}

