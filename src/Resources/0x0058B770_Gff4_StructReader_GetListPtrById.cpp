namespace Gff4 {
struct TemplateView {
    void* FindFieldById();
};
struct ImageView { int pad0[6]; int dataBase; };
class StructReader {
public:
    ImageView* image;
    unsigned int imageSize;
    int unk08;
    void* dataPtr;
    TemplateView* GetTemplateView(void* __restrict out, unsigned int id);
    void* GetListPtrById(void* __restrict out, unsigned int id);
};
}

// FUNCTION: 0x0058B770
void* Gff4::StructReader::GetListPtrById(void* __restrict out, unsigned int id)
{
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, id);
    void* f = tv->FindFieldById();
    if (f != 0) {
        char* p = *(char**)((char*)f + 8);
        int idx = *(int*)(p + (int)dataPtr);
        if (idx != -1) {
            ImageView* h = image;
            char* sum = (char*)h + h->dataBase;
            sum += idx;
            unsigned int* o = (unsigned int*)out;
            o[0] = (unsigned int)sum;
            o[1] = (unsigned int)h;
            o[2] = imageSize;
            return out;
        }
    }
    unsigned int* o = (unsigned int*)out;
    o[0] = 0;
    o[1] = 0;
    o[2] = 0;
    return out;
}


