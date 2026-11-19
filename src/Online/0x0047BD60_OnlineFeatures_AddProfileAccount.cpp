namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& s);
};
}

namespace Gff4 {
class BlockRef {
public:
    int pad[3];
    void GetStructListField(void* out, unsigned int id);
    unsigned int GetListCount();
    void ResizeList(unsigned int n);
    void* GetStructListElement(void* out, unsigned int index);
    void SetStringById(unsigned int id, void* value);
};
}

class OnlineFeatures {
public:
    unsigned char AddProfileAccount(void* root, void* name);
private:
    char pad0[0x6C58];
    std::wstring unk6C58;
};

// FUNCTION: 0x0047BD60
unsigned char OnlineFeatures::AddProfileAccount(void* root, void* name)
{
    if (*(int*)root != 0) {
        Gff4::BlockRef* r = (Gff4::BlockRef*)root;
        Gff4::BlockRef list;
        Gff4::BlockRef elem;
        r->GetStructListField(&list, 0x6593);
        if (*(int*)&list != 0) {
            unsigned int n = list.GetListCount();
            list.ResizeList(n + 1);
            list.GetStructListElement(&elem, list.GetListCount() - 1);
            if (*(int*)&elem != 0) {
                elem.SetStringById(0x6594, name);
                unk6C58.operator=(*(std::wstring*)name);
                return 1;
            }
        }
    }
    return 0;
}
