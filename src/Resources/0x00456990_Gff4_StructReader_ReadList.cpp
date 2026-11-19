namespace Gff4 {
struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    void* ReadList(void* field, void* valueRef);
};
}

// FUNCTION: 0x00456990
void* Gff4::StructReader::ReadList(void* field, void* valueRef)
{
    if (valueRef != 0) {
        int idx = *(int*)((char*)dataPtr + *(int*)((char*)valueRef + 8));
        if (idx != -1) {
            unsigned int count = *(unsigned short*)((char*)valueRef + 4);
            unsigned int* img = (unsigned int*)unk0;
            unsigned int size = unk4;
            *(int*)field = (int)img + idx + *(int*)((char*)img + 0x18);
            *(unsigned int*)((char*)field + 0xc) = count;
            *(unsigned int**)((char*)field + 4) = img;
            *(unsigned int*)((char*)field + 8) = size;
            return field;
        }
    }
    *(int*)field = 0;
    *(int*)((char*)field + 4) = 0;
    *(int*)((char*)field + 8) = 0;
    *(int*)((char*)field + 0xc) = -1;
    return field;
}
