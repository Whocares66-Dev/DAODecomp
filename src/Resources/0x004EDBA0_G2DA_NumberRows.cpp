namespace Gff4 {
class StructReader {
public:
    void* image;
    int imageSize;
    int unk8;
    void* dataPtr;
    void* GetTemplateView(void* out);
};

class ListReader {
public:
    int* listPtr;
    void* image;
    int imageSize;
    unsigned int elemSize;
    __forceinline int* Set(int* p, void* i, int size, unsigned elem) { listPtr = p; image = i; imageSize = size; elemSize = elem; return p; }
    __forceinline unsigned int GetCount() { if (listPtr) return *listPtr; return 0; }
    StructReader GetStructElement(unsigned int index);
};

class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class ImageView {
public:
    void* GetRootStructReader(void* out);
};
}

class G2DA {
public:
    int pad0;
    unsigned char unk4;
    char pad5[0x23];
    void* imageData;   // +0x28
    int unk2C;
    int unk30;
    bool NumberRows(unsigned int first);
};

// FUNCTION: 0x004EDBA0
bool G2DA::NumberRows(unsigned int first)
{
    unsigned int next;
    Gff4::ListReader lr;
    Gff4::StructReader sr;
    ((Gff4::ImageView*)imageData)->GetRootStructReader(&sr);
    void* f;
    {
        Gff4::StructReader buf;
        f = ((Gff4::TemplateView*)sr.GetTemplateView(&buf))->FindFieldById(0x2713);
    }
    int off;
    if (f != 0 && (off = *(int*)((char*)sr.dataPtr + *(int*)((char*)f + 8))) != -1) {
        lr.Set((int*)((char*)sr.image + off + *(int*)((char*)sr.image + 0x18)), sr.image, sr.imageSize, *(unsigned short*)((char*)f + 4));
    } else {
        lr.listPtr = 0;
        lr.image = 0;
        lr.imageSize = 0;
        lr.elemSize = 0xffffffff;
    }
    unsigned int count = lr.GetCount();
    next = first;
    unsigned int i = 0;
    for (; i < count; i++) {
        Gff4::StructReader row = lr.GetStructElement(i);
        Gff4::StructReader buf2;
        void* f2 = ((Gff4::TemplateView*)row.GetTemplateView(&buf2))->FindFieldById(0x2715);
        if (f2 != 0) {
            unsigned int* p = (unsigned int*)(*(int*)((char*)f2 + 8) + (char*)row.dataPtr);
            if (p != 0) {
                *p = next;
                next++;
            }
        }
    }
    return true;
}
