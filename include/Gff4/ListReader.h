#pragma once
namespace Gff4 {
class StructReader;
class ImageView;
class ListReader {
public:
    unsigned int GetCount();
    StructReader GetStructReader(unsigned int index);
    ImageView* GetElementTemplateView(void* out);
    StructReader GetStructElement(unsigned int index);
    int IsValid();
    void* GetElement(void* out, unsigned int index);
    union { unsigned int unk0; unsigned int* first; int* elements; void* base; };
    union { unsigned int unk4; int fieldBase; };
    unsigned int unk8, unkC;
};
}
