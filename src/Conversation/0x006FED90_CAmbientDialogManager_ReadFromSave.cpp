namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
};

template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    int allocator;
    void push_back(const T& v);
};
}

namespace Gff4 {
class Block;
class BlockRef {
public:
    Block* block;
    int unk4;
    unsigned int offset;
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    unsigned int GetListCount();
    BlockRef* GetStructListElement(BlockRef* out, unsigned int index);
    unsigned int GetRawDword(unsigned int id, unsigned int* value);
    std::wstring GetStringById(unsigned int id, unsigned int* defaultValue);
};
}

struct SavedBark {
    __forceinline SavedBark() {}
    int unk0;
    int unk4;
    std::wstring text;
    int unk24;
    __forceinline void ReadFields(Gff4::BlockRef& element) {
        unsigned int defaultValue;
        defaultValue = 0;
        unk0 = element.GetRawDword(0x4093, &defaultValue);
        defaultValue = 0;
        unk4 = element.GetRawDword(0x4094, &defaultValue);
        defaultValue = 0;
        text = element.GetStringById(0x4095, &defaultValue);
        defaultValue = 0;
        unk24 = element.GetRawDword(0x4096, &defaultValue);
    }
};

class CAmbientDialogManager {
public:
    __forceinline void ReadBark(SavedBark* bark, Gff4::BlockRef& element) {
        bark->ReadFields(element);
        savedBarks.push_back(bark);
    }
    void ReadFromSave(Gff4::BlockRef* saveStruct);

    int pad0[0x34 / 4];
    std::vector<SavedBark*> savedBarks;
};

// FUNCTION: 0x006FED90
void CAmbientDialogManager::ReadFromSave(Gff4::BlockRef* saveStruct)
{
    Gff4::BlockRef element;
    Gff4::BlockRef list;
    Gff4::BlockRef temporary;

    if (!saveStruct->block)
        return;
    saveStruct->GetStructListField(&list, 0x4092);
    if (!list.block)
        return;

    const unsigned int count = list.GetListCount();
    // The original reuses the incoming save pointer slot for the loop index.
    unsigned int& index = reinterpret_cast<unsigned int&>(saveStruct);
    for (index = 0; index < count; ++index) {
        const Gff4::BlockRef* __restrict source = list.GetStructListElement(&temporary, index);
        element = *source;
        if (element.block)
            ReadBark(new SavedBark(), element);
    }
}
