// Isolate the headers' legacy dependency declarations.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#define ECString ResourceECString
#include "Resources.h"
#undef ECString
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Gff4/ImageView.h"
#include "GUI/IPaperdollLister.h"
#define wstring ReaderWString
#define ImageView ReaderImageView
#include "Gff4/StructReader.h"
#undef ImageView
#undef wstring
#define wstring NativeWString
#include "ECBase/ECString.h"
#undef wstring
namespace std {
template<> class vector<ECBase::ECString, allocator<ECBase::ECString> > {
public: int pad0; ECBase::ECString* first; ECBase::ECString* last; int pad3; unsigned size();
};
}
// ReadWStringById constructs its output in caller-provided storage.
struct ReadText {
 char storage[sizeof(std::wstring)];
 __forceinline ReadText(Gff4::StructReader* reader, unsigned id, const std::wstring& def) {
  reader->ReadWStringById(this, id, (void*)&def);
 }
 __forceinline ~ReadText() { ((std::wstring*)this)->~wstring(); }
};
namespace ECBase {
template<class T> class ECDynArray { public: static T s_default; int unk0; T* first; T* last; int cap; __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); } __forceinline T& operator[](unsigned i) { if (!first || i >= size()) return s_default; T* volatile* p = (T* volatile*)&first; return (*p)[i]; } };
}
namespace SmartData { class Attribute { public: void* Get(); }; }
class CCObject { public: void* GetModelObject(); };
extern int DAT_00AF046C;
namespace GUI {
class CharGenMorphConfig { public: static void* Get(); };
class GUIPaperdoll { public:
 char pad0[0x5c]; SmartData::Attribute attr5c; char pad1[0x298 - 0x60]; float field298; char pad2[0x2d0 - 0x29c]; IPaperdollLister* lister2d0;
 void ResetMorphEditor(); int GetHeroRaceGenderIndex(); void ReadSlidersFromRecipe(); void KeepNonSliderTargets(); void BuildAndApplyHeadMorph(int); void LoadHeadPresetFile(void*, bool); void LoadHeadFromCharFile(void*);
};
}
// FUNCTION: 0x007B4210
void GUI::GUIPaperdoll::LoadHeadFromCharFile(void* fileName) {
 if (attr5c.Get()) {
  if (attr5c.Get() && attr5c.Get()) {
   CCObject* o = (CCObject*)attr5c.Get();
   void* model = o->GetModelObject();
   void** vt = *(void***)model;
   ((void (__thiscall*)(void*))vt[0xcc / 4])(model);
  }
  ResetMorphEditor();
  Resources res = Resources::Find(fileName, DAT_00AF046C);
  if (!res.resource) return;
  {
   unsigned sz = res.Size();
   struct { void* data; unsigned size; } iv;
   iv.data = res.Data(); iv.size = sz;
   if (iv.data && sz > 0x1c && *(int*)iv.data == 0x20464647 && ((int*)iv.data)[1] == 0x302e3456) {
    Gff4::StructReader root;
    ((Gff4::ImageView*)&iv)->GetRootStructReader(&root);
    Gff4::StructReader head = root.ReadStructById(0x3d0f4);
    LoadHeadPresetFile(&head, false);
    ReadText text(&root, 0x3d0fd, std::wstring());
    int idx = GetHeroRaceGenderIndex();
    void* cfg = CharGenMorphConfig::Get();
    ECBase::ECDynArray<ECBase::ECString>* vec = (ECBase::ECDynArray<ECBase::ECString>*)((char*)cfg + (idx + 1) * 16);
    for (unsigned i = 0; i < ((std::vector<ECBase::ECString>*)vec)->size(); ++i) {
     if ((*vec)[i] == *(ECBase::ECString*)&text) { field298 = (float)i; break; }
    }
    ReadSlidersFromRecipe(); KeepNonSliderTargets(); BuildAndApplyHeadMorph(0);
    if (lister2d0) lister2d0->_purecall();
   }
  }
 }
}
