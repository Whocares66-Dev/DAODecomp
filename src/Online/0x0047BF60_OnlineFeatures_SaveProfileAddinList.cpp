namespace std {
class wstring {
public:
    wstring(const wchar_t*);
    ~wstring() throw();
    int pad[7];
};
}

namespace Gff4 {
class Block;
class BlockRef {
public:
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    void ResizeList(unsigned int count);
    BlockRef* GetStructListElement(BlockRef* out, unsigned int index);
    void SetStringById(unsigned int id, const std::wstring& value);
    void SetUInt8(unsigned int id, const unsigned char& value);
    Block* block;
    unsigned int unk4;
    unsigned int offset;
};
}

namespace {
// These local helpers give the two empty strings one stack slot and separate unwind states.
class WriteStringField {
public:
    std::wstring text;
    __forceinline WriteStringField(Gff4::BlockRef& block, unsigned int id)
        : text(L"") {
        block.SetStringById(id, text);
    }
};

class WriteEmptyFields {
public:
    __forceinline WriteEmptyFields(Gff4::BlockRef& rec)
        : field(WriteFirst(rec), 0x65fa) {}

private:
    WriteStringField field;

    __forceinline Gff4::BlockRef& WriteFirst(Gff4::BlockRef& rec) {
        // Finish the first write before the member initializer constructs the second string.
        field.WriteStringField::WriteStringField(rec, 0x65f9);
        field.~WriteStringField();
        return rec;
    }
};

} // namespace

struct AddInRecord {
    int pad0[7];
    std::wstring uid;
    char pad38[0x15d - 0x38];
    unsigned char enabled;
    char pad15E[0x174 - 0x15e];
    unsigned char unk174;
    char pad175[0x2a4 - 0x175];
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;

    __forceinline unsigned int size() {
        if (!first) return 0;
        return last - first;
    }

    __forceinline T& At(unsigned int i) {
        if (!first || i >= size()) return s_default;
        T* volatile* p = &first;
        return (*p)[i];
    }
};
}

class AddInsManager {
public:
    ECBase::ECDynArray<AddInRecord> records0;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    AddInsManager* GetAddInManager();
};

class OnlineFeatures {
public:
    void SaveProfileAddinList(Gff4::BlockRef* root);
};

// FUNCTION: 0x0047BF60
void OnlineFeatures::SaveProfileAddinList(Gff4::BlockRef* root) {
    if (EclipseGame::Get()) {
        AddInsManager* mgr = EclipseGame::Get()->GetAddInManager();
        Gff4::BlockRef list;
        root->GetStructListField(&list, 0x65f4);
        if (list.block) {
            int count = mgr->records0.size();
            list.ResizeList(count);
            for (int i = 0; i < count; ++i) {
                Gff4::BlockRef rec;
                list.GetStructListElement(&rec, i);
                if (rec.block) {
                    rec.SetStringById(0x65f6, mgr->records0.At(i).uid);
                    {
                        WriteEmptyFields fields(rec);
                    }
                    unsigned char a = mgr->records0.At(i).enabled;
                    rec.SetUInt8(0x65f8, a);
                    a = mgr->records0.At(i).unk174;
                    rec.SetUInt8(0x65f7, a);
                }
            }
        }
    }
}
