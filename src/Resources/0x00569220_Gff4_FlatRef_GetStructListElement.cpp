namespace Gff4 {

struct TemplateView {
    unsigned int GetStructSize();
};

struct File {
    TemplateView* GetTemplateView(void* out, unsigned int index);
};

struct FlatRef {
    File* file;
    int offset;
    unsigned int field8;
    void* Set(File* file, unsigned int index, unsigned int offset);
    void* GetStructListElement(void* out, unsigned int index);
};

}

// FUNCTION: 0x00569220
void* Gff4::FlatRef::GetStructListElement(void* out, unsigned int index) {
    int local[4];
    TemplateView* tv = file->GetTemplateView(local, field8);
    unsigned int size = tv->GetStructSize();
    ((FlatRef*)out)->Set(file, field8, size * index + 4 + offset);
    return out;
}
