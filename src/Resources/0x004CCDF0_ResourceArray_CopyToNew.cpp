#include <new>
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);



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
        __forceinline Entry(const Entry& o) : name(o.name) {
            unk1C = o.unk1C;
            unk20 = o.unk20;
            unk24 = o.unk24;
            unk28 = o.unk28;
            unk2C = o.unk2C;
            unk30 = o.unk30;
            unk34 = o.unk34;
            unk38 = o.unk38;
            unk3A = o.unk3A;
            unk3B = o.unk3B;
            unk3C = o.unk3C;
            unk3D = o.unk3D;
        }
    };
    static Entry* CopyToNew(Entry* first, Entry* last, Entry* dest);
};

// FUNCTION: 0x004CCDF0
ResourceArray::Entry* ResourceArray::CopyToNew(Entry* first, Entry* last, Entry* dest)
{
    ResourceArray::Entry* start = dest;
    try {
        for (; first != last; ++first) {
            Entry* cur = dest;
            new (cur) Entry(*first);
            ++dest;
        }
    } catch (...) {
        while (start != dest) {
            start->~Entry();
            ++start;
        }
        throw;
    }
    return dest;
}
