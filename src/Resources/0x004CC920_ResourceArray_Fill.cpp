namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class ResourceArray {
public:
    struct Entry {
        std::wstring name;
        int unk1C;
        int unk20;
        int unk24;
        int unk28;
        int unk2C;
        int unk30;
        int unk34;
        unsigned short unk38;
        unsigned char unk3A;
        unsigned char unk3B;
        unsigned char unk3C;
        unsigned char unk3D;
        char pad3E[2];
    };
    static void Fill(Entry* first, Entry* last, Entry* src);
};

// FUNCTION: 0x004CC920
void ResourceArray::Fill(Entry* first, Entry* last, Entry* src)
{
    for (; first != last; first = first + 1) {
        first->name = src->name;
        first->unk1C = src->unk1C;
        first->unk20 = src->unk20;
        first->unk24 = src->unk24;
        first->unk28 = src->unk28;
        first->unk2C = src->unk2C;
        first->unk30 = src->unk30;
        first->unk34 = src->unk34;
        first->unk38 = src->unk38;
        first->unk3A = src->unk3A;
        first->unk3B = src->unk3B;
        first->unk3C = src->unk3C;
        first->unk3D = src->unk3D;
    }
}
