namespace XMLParser3000 {
struct TextBuffer {
    int unk0;
    int unk4;
    int unk8;
    void Release();
};
}

struct ECMemory {
    static void Free(void* p);
};

// FUNCTION: 0x008527F0
void XMLParser3000::TextBuffer::Release()
{
    unk0 = 0;
    unk4 = 0;
    ECMemory::Free((void*)unk8);
    unk8 = 0;
}
