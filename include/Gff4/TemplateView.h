#pragma once
namespace Gff4 {
struct TemplateRecord { int unk0; int fieldCount; int unk8; int structSize; };
class TemplateView {
public:
    int unk0;
    int unk4;
    TemplateRecord* record;
    void* fields;
    int GetLabel();
    int GetFieldCount() const;
    int GetStructSize();
    void* GetFieldByIndex(int index);
    void* FindFieldById(unsigned int fieldId);
};
}
