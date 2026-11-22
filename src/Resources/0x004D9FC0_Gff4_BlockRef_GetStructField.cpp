#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
class File { public: TemplateView* GetTemplateViewRef(void*, unsigned); };
class Block { public: File* file; };
class BlockRef {
public:
 Block* block; unsigned unk4; unsigned offset;
 BlockRef() { unk4=0; offset=0; block=0; }
 BlockRef(Block* b, unsigned o, TypeWord t):block(b),unk4(o),offset(t.value) {}
 ~BlockRef() {}
 BlockRef GetStructField(unsigned fieldId);
};
}
static __forceinline Gff4::Field* Find(Gff4::BlockRef* r, void* out, unsigned id) {
 Gff4::File* f = r->block->file;
 return static_cast<Gff4::Field*>(f->GetTemplateViewRef(out, r->offset)->FindFieldById(id));
}
// FUNCTION: 0x004D9FC0
Gff4::BlockRef Gff4::BlockRef::GetStructField(unsigned fieldId) {
 TemplateView view;
 Field* field=Find(this,&view,fieldId);
 if (field) {
  fieldId=field->typeWord;
  unsigned char isStruct=(unsigned char)(fieldId >> 30);
  if (isStruct & 1) {
   unsigned o=field->unk08;
   fieldId &= 0xbfffffff;
   return BlockRef(block,o+unk4,TypeWord(fieldId));
  }
 }
 return BlockRef();
}
