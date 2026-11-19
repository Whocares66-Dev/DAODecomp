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
    static Entry* Copy(Entry* first, Entry* last, Entry* dest);
};

// FUNCTION: 0x004CC4A0
ResourceArray::Entry* ResourceArray::Copy(Entry* first, Entry* last, Entry* dest)
{
    while (first != last) {
        dest->name = first->name;
        dest->unk1C = first->unk1C;
        dest->unk20 = first->unk20;
        dest->unk24 = first->unk24;
        dest->unk28 = first->unk28;
        dest->unk2C = first->unk2C;
        dest->unk30 = first->unk30;
        dest->unk34 = first->unk34;
        dest->unk38 = first->unk38;
        dest->unk3A = first->unk3A;
        dest->unk3B = first->unk3B;
        dest->unk3C = first->unk3C;
        dest->unk3D = first->unk3D;
        first = first + 1;
        dest = dest + 1;
    }
    return dest;
}
