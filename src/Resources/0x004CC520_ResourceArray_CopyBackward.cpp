// Candidate for 0x004CC520 ResourceArray::CopyBackward.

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
    static Entry* CopyBackward(Entry* first, Entry* last, Entry* dest);
};

// FUNCTION: 0x004CC520
ResourceArray::Entry* ResourceArray::CopyBackward(Entry* first, Entry* last, Entry* dest)
{
    if (first != last) {
    do {
        last = last - 1;
        dest = dest - 1;
        dest->name = last->name;
        dest->unk1C = last->unk1C;
        dest->unk20 = last->unk20;
        dest->unk24 = last->unk24;
        dest->unk28 = last->unk28;
        dest->unk2C = last->unk2C;
        dest->unk30 = last->unk30;
        dest->unk34 = last->unk34;
        dest->unk38 = last->unk38;
        dest->unk3A = last->unk3A;
        dest->unk3B = last->unk3B;
        dest->unk3C = last->unk3C;
        dest->unk3D = last->unk3D;
    } while (last != first);
    }
    return dest;
}
