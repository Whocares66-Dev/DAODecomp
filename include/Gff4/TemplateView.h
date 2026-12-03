#pragma once
namespace Gff4
{
class Field;
struct TemplateRecord
{
    int unk0;
    int fieldCount;
    int unk8;
    int structSize;
};
class TemplateView
{
  public:
    int unk0;
    int unk4;
    TemplateRecord *record;
    void *fields;
    // 0x004D5070: sets the four words; all four are cleared when the record or the fields lie outside the image
    TemplateView *FUN_004D5070(unsigned int base, unsigned int size, unsigned int recordAddress,
                               unsigned int fieldsAddress);
    int GetLabel();
    int GetFieldCount() const;
    int GetStructSize();
    void *GetFieldByIndex(int index);
    Field *FindFieldById(unsigned int fieldId);
};
} // namespace Gff4
