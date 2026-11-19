namespace GUI { class GUIScreenshotInfo; }
namespace ECBase { template<class T> struct ECDynArray { int unk0; T* first; T* last; __forceinline int size() const { if (!first) return 0; return last-first; } }; }
namespace Stub { struct Holder { ECBase::ECDynArray<GUI::GUIScreenshotInfo*>* GetAddress_0xC(); }; }
namespace GUI { class GUICommunityFeatures { public: char pad0[0x128]; Stub::Holder holder128; void ReadScreenshotInfoAt(int); void SaveChangedScreenshotInfo(); }; }
// FUNCTION: 0x00626850
void GUI::GUICommunityFeatures::SaveChangedScreenshotInfo() {
 unsigned index = 0;
 ECBase::ECDynArray<GUIScreenshotInfo*>* list = holder128.GetAddress_0xC();
 while (index < list->size()) { ReadScreenshotInfoAt(index); ++index; }
}
