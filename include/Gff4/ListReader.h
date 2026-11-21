#pragma once
namespace Gff4 {
struct StructReader {
    unsigned int a, b, c, d;
    StructReader(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {}
    StructReader(unsigned int b_, unsigned int c_, unsigned int a_, unsigned int d_) {
        b = b_; c = c_; a = a_; d = d_;
        if (d_ > a_ + b_ || d_ <= a_) { a = 0; b = 0; d = 0; }
    }
};
class ImageView {
public:
    void GetTemplateView(void* out, unsigned int index);
    unsigned int unk0, unk4;
};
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
