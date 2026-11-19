namespace Gff4 {

struct ImageView {
    unsigned int unk0;
    unsigned int unk4;
    void* GetRootStructReader(void* out);
};

}

// FUNCTION: 0x004D5360
void* Gff4::ImageView::GetRootStructReader(void* out)
{
    unsigned int base = unk0;
    unsigned int size = unk4;
    unsigned int* o = (unsigned int*)out;
    unsigned int end = *(unsigned int*)(base + 0x18) + base;
    o[1] = size;
    o[0] = base;
    o[2] = 0;
    o[3] = end;
    if (end <= base + size) {
        if (end > base) {
            return out;
        }
    }
    o[0] = 0;
    o[1] = 0;
    o[3] = 0;
    return out;
}
