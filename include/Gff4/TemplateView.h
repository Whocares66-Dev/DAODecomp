#pragma once
#include <stddef.h>
namespace Gff4
{
class Field;
struct TemplateHeader
{
    unsigned int templateId;
    unsigned int fieldCount;
    int fieldOffset;
    unsigned int structSize;
};
typedef TemplateHeader TemplateRecord;
class TemplateView
{
  public:
    int imageBase;
    int imageSize;
    TemplateRecord *record;
    Field *fields;
    // 0x004D5070: sets the four words; all four are cleared when the record or the fields lie outside the image
    TemplateView *Init(unsigned int base, unsigned int size, unsigned int recordAddress, unsigned int fieldsAddress);
    int GetLabel();
    int GetFieldCount() const;
    int GetStructSize();
    Field *GetFieldByIndex(int index);
    Field *FindFieldById(unsigned int fieldId);
};
} // namespace Gff4

// Constructs an object in a TemplateView-sized stack slot (the unaligned orientation read between field reads).
inline void *operator new(size_t, Gff4::TemplateView *storage)
{
    return storage;
}
