namespace std { template<class T> class vector { public: unsigned size(); }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; int unkC;
 unsigned size() const { return first == 0 ? 0u : (unsigned)(last-first); }
 T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T* At(unsigned i) { if (i < size()) return &vec_at(i); return &s_default; }
 void RemoveAt(unsigned);
 static T s_default;
};
}
namespace SmartData { class Attribute { public: int Get(); }; }
class PRCDownloadingContent { public: char pad0[0xd0]; SmartData::Attribute id; };
class Stub { public:
 virtual void unk0(); virtual void unk1(); virtual void unk2(); virtual void unk3(); virtual void unk4(); virtual void unk5(); virtual void unk6(); virtual void unk7(); virtual void unk8(); virtual void unk9();
 void* GetAddress_0xC();
};
class ContentManager { public: char pad0[0xa4]; Stub field_0xA4; };
class OnlineFeatures { public: char pad0[0x6d20]; ContentManager* contentManager; };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
class DADM { public:
 struct ContentEntry { int unk0; int requestId; };
 char pad0[0x18c]; ECBase::ECDynArray<ContentEntry*> entries;
 void RemoveContentEntry(int requestId, int kind);
};
// FUNCTION: 0x004A63D0
void DADM::RemoveContentEntry(int requestId, int kind)
{
 if (kind != 1 && kind != 4 && kind != 6) {
  unsigned i = 0;
  while (i < entries.size()) {
   if ((*entries.At(i))->requestId == requestId) { ((ECBase::ECDynArray<unsigned int>*)&entries)->RemoveAt(i); break; }
   ++i;
  }
  if (EclipseGame::Get()) {
   ContentManager* cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
   if (cm) {
    Stub* field = &cm->field_0xA4;
    ECBase::ECDynArray<PRCDownloadingContent*>* arr = (ECBase::ECDynArray<PRCDownloadingContent*>*)field->GetAddress_0xC();
    unsigned j = 0;
    if (((std::vector<unsigned int>*)arr)->size() > 0) {
     do {
      if ((*arr->At(j))->id.Get() == requestId) { ((ECBase::ECDynArray<unsigned int>*)arr)->RemoveAt(j); break; }
      ++j;
     } while (j < ((std::vector<unsigned int>*)arr)->size());
    }
    field->unk9();
   }
  }
 }
}

