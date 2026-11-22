extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
    int pad[7];
};
}

struct AddInRecord {
    char pad0[0x1c];
    std::wstring uid;
    char pad38[0x15d - 0x38];
    char enabled;
    char unk15E;
    char unk15F;
    char pad160[0x1c];
    std::wstring localizedText[10];
    char pad294[0x10];
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    static T s_default;

    unsigned GetCount();
    T* At(unsigned index);

    __forceinline unsigned size() const {
        return begin == 0 ? 0 : static_cast<unsigned>(end - begin);
    }
    __forceinline T& checked(unsigned index) {
        if (!(index < size())) {
            _invalid_parameter_noinfo();
        }
        return begin[index];
    }
    __forceinline T& operator[](unsigned index) {
        if (begin != 0) {
            if (index < size()) {
                return checked(index);
            }
        }
        return s_default;
    }
};
}

namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
    ~TypeWord() {}
};

struct TypeWordBits {
    unsigned int code : 16;
    unsigned int mid : 13;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

struct Field {
    unsigned int unk0;
    TypeWord typeWord;   // +4
    unsigned int offset; // +8
};

struct TemplateView {
    int pad0[4];
    Field* FindFieldById(unsigned int fieldId);
};

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    void SetString(unsigned int field, void* text);
};


class BlockRef {
public:
    Block* block;
    unsigned offset;
    unsigned typeWord;

    __forceinline BlockRef& operator=(const BlockRef& other) {
        Block* newBlock = other.block;
        unsigned newOffset = other.offset;
        unsigned newType = other.typeWord;
        block = newBlock;
        offset = newOffset;
        typeWord = newType;
        return *this;
    }

    BlockRef* GetStructListField(BlockRef* result, unsigned id);
    BlockRef* GetStructListElement(BlockRef* result, unsigned index);
    void ResizeList(unsigned count);
    void SetStringById(unsigned id, const std::wstring& value);
};
}

void Gff4::BlockRef::SetStringById(unsigned int id, const std::wstring& value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, typeWord);
    Gff4::Field* field = view.FindFieldById(id);
    if (field != 0) {
        unsigned int tw = field->typeWord.v;
        bool neg = ((tw >> 31) & 1) != 0;
        if (!neg) {
            bool f29 = ((tw >> 29) & 1) != 0;
            if (!f29) {
                bool f30 = ((tw >> 30) & 1) != 0;
                if (!f30) {
                    if ((tw & 0xffff) == 0xe) {
                        block->SetString(field->offset + offset, const_cast<std::wstring*>(&value));
                    }
                }
            }
        }
    }
}

class SaveGame {
public:
    Gff4::BlockRef* GetRootStruct(Gff4::BlockRef* result);
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
};

extern CClientExoApp* g_clientExoApp;

class AddInList : public ECBase::ECDynArray<AddInRecord> {
public:
    int WriteToSave();
};

// FUNCTION: 0x005F03D0
int AddInList::WriteToSave() {
    Gff4::BlockRef root, list, element, temp;
    g_clientExoApp->saveGame->GetRootStruct(&root);
    if (root.block) {
        root.GetStructListField(&list, 0x3e86);
        if (list.block) {
            unsigned count = 0;
            for (unsigned i = 0; i < GetCount(); ++i) {
                if ((*this)[i].enabled && (!(*this)[i].unk15E ||
                    (At(i)->unk15E && At(i)->unk15F))) {
                    ++count;
                }
            }
            list.ResizeList(count);

            unsigned out = 0;
            for (unsigned i = 0; i < GetCount(); ++i) {
                if ((*this)[i].enabled && (!(*this)[i].unk15E ||
                    ((*this)[i].unk15E && (*this)[i].unk15F))) {
                    element = *list.GetStructListElement(&temp, out++);
                    element.SetStringById(0x4024, (*this)[i].uid);
                    element.SetStringById(0x4025, (*this)[i].localizedText[0]);
                    element.SetStringById(0x4026, (*this)[i].localizedText[1]);
                    element.SetStringById(0x4027, (*this)[i].localizedText[2]);
                    element.SetStringById(0x4028, (*this)[i].localizedText[3]);
                    element.SetStringById(0x4029, (*this)[i].localizedText[4]);
                    element.SetStringById(0x402a, (*this)[i].localizedText[5]);
                    element.SetStringById(0x402b, (*this)[i].localizedText[6]);
                    element.SetStringById(0x402c, (*this)[i].localizedText[7]);
                    element.SetStringById(0x402d, (*this)[i].localizedText[8]);
                    element.SetStringById(0x402e, (*this)[i].localizedText[9]);
                }
            }
        }
    }
    return 1;
}