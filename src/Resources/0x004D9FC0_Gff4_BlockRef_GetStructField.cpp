namespace Gff4 {
struct TypeWord {
 unsigned v;
 TypeWord(unsigned x):v(x) {}
 TypeWord(const TypeWord& x):v(x.v) {}

 bool IsStruct() const { return ((v >> 30) & 1) != 0; }
};
struct Field { unsigned unk0; TypeWord typeWord; unsigned offset; };
struct TemplateView { int pad0[4]; Field* FindFieldById(unsigned); };
class File { public: TemplateView* GetTemplateViewRef(void*, unsigned); };
class Block { public: File* file; };
class BlockRef {
public:
 Block* block; unsigned unk4; unsigned offset;
 BlockRef() { unk4=0; offset=0; block=0; }
 BlockRef(Block* b, unsigned o, TypeWord t):block(b),unk4(o),offset(t.v) {}
 ~BlockRef() {}
 BlockRef GetStructField(unsigned fieldId);
};
}
static __forceinline Gff4::Field* Find(Gff4::BlockRef* r, void* out, unsigned id) {
 Gff4::File* f = r->block->file;
 return f->GetTemplateViewRef(out, r->offset)->FindFieldById(id);
}
// FUNCTION: 0x004D9FC0
Gff4::BlockRef Gff4::BlockRef::GetStructField(unsigned fieldId) {
 TemplateView view;
 Field* field=Find(this,&view,fieldId);
 if (field) {
  fieldId=field->typeWord.v;
  unsigned char isStruct=(unsigned char)(fieldId >> 30);
  if (isStruct & 1) {
   unsigned o=field->offset;
   fieldId &= 0xbfffffff;
   return BlockRef(block,o+unk4,TypeWord(fieldId));
  }
 }
 return BlockRef();
}
