namespace std {
struct wstring {
 int pad[5]; unsigned length; int pad1;
 wstring(); ~wstring();
 unsigned rfind(const wchar_t*);
 wstring& operator=(const wstring&);
 wstring operator+(const wchar_t*) const;
};

}
namespace ECBase { class ECString : public std::wstring { public: std::wstring Right(int) const; }; }
extern const unsigned DAT_00AF046C;
class Resources {
public:
 void* handle;
 Resources(); ~Resources() { Release(); }
 void Release();
 Resources& operator=(const Resources&);
 int Size(); void* Data();
 static Resources Find(const std::wstring&, unsigned);
};
namespace Gff4 {
struct Field { unsigned unk0; unsigned short type, unk6; unsigned offset; };
struct TemplateView { int pad[4]; Field* FindFieldById(unsigned); };
struct StructReader { void* image; unsigned imageSize, typeIndex; char* dataPtr; TemplateView GetTemplateView(); };
struct ImageView { void* data; unsigned size; StructReader GetRootStructReader(); };
struct ListRef { void* data; void* image; unsigned size, type; };
__forceinline int ReadAt(char* base, unsigned offset) { int __based(base)* value = (int __based(base)*)offset; return *value; }
__forceinline ListRef ReadList(StructReader& sr, Field* fld) {
 ListRef r; int iv;
 if (fld && (iv = ReadAt(sr.dataPtr, fld->offset)) != -1) {
  r.type = fld->type; r.image = sr.image;
  r.data = (char*)sr.image + *(int*)((char*)sr.image + 0x18) + iv;
  r.size = sr.imageSize;
 } else { r.data = 0; r.image = 0; r.size = 0; r.type = -1; }
 return r;
}
}
namespace AnimBase {
class ClipEventsEntry {
public:
 void* listData; void* listImage; unsigned listImageSize, listType;
 Resources resource; unsigned animId; std::wstring name; unsigned char valid;
 ClipEventsEntry(const ECBase::ECString& clipName, unsigned id);
};
}
// FUNCTION: 0x00A385B0
AnimBase::ClipEventsEntry::ClipEventsEntry(const ECBase::ECString& clipName, unsigned id)
 : listData(0), listImage(0), listImageSize(0), listType(0), animId(id), valid(0)
{
 resource = Resources::Find(clipName + L".evt", DAT_00AF046C);
 if (resource.handle) {
  unsigned size = resource.Size();
  Gff4::ImageView view;
  view.data = resource.Data(); view.size = size;
  if (view.data && size > 0x1c && *(unsigned*)view.data == 0x20464647 && *((unsigned*)view.data+1) == 0x302e3456) {
   Gff4::StructReader sr = view.GetRootStructReader();
   Gff4::Field* fld = sr.GetTemplateView().FindFieldById(0xfb4);
   Gff4::ListRef r = Gff4::ReadList(sr, fld);
   *(Gff4::ListRef*)&listData = r;
   if (listData) { valid = 1; unsigned idx = ((ECBase::ECString&)clipName).rfind(L"."); unsigned count = clipName.length - idx - 1; name = clipName.Right(count); }
  }
 }
}





