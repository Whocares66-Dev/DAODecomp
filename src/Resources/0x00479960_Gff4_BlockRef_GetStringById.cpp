#include "Gff4/BlockRef.h"
#include "ECBase/ECString.h"
#include "Gff4/TypeWord.h"     // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/Field.h"        // verified class header (tools/adopt.py)

namespace Gff4 {

struct ScopedTypeWord : TypeWord {
  ScopedTypeWord(unsigned int x) : TypeWord(x) {}
  ~ScopedTypeWord() {}
};

__forceinline unsigned int GetOffset(const Field *field) {
  return field->unk08;
}

class File {
public:
  void *GetTemplateViewRef(TemplateView *out, unsigned int index);
};

class Block {
public:
  File *file; // +0
  ECBase::ECString ReadStringChecked(unsigned int offset, TypeWord typeWord);
};

} // namespace Gff4

// FUNCTION: 0x00479960
ECBase::ECString
Gff4::BlockRef::GetStringById(unsigned int id,
                              const ECBase::ECString &defaultValue) {
  Gff4::TemplateView view;
  block->file->GetTemplateViewRef(&view, offset);
  Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(id));
  if (field != 0)
    return block->ReadStringChecked(unk4 + GetOffset(field),
                                    Gff4::ScopedTypeWord(field->typeWord));
  return defaultValue;
}
