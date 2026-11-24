#include "Legacy/AddInRecordStandIns.h"  // verified class header (tools/adopt.py)
class FUN_004C2480 : public std::wstring {
public:
    FUN_004C2480(const wchar_t* text);
};
#pragma comment(linker, "/alternatename:??0FUN_004C2480@@QAE@PB_W@Z=??0wstring@std@@QAE@PB_W@Z")

// Keep the string in aligned storage for the two consecutive field writes.
class ProfileFieldText {
public:
    __forceinline ProfileFieldText(const wchar_t* value) {
        reinterpret_cast<FUN_004C2480*>(storage)->FUN_004C2480::FUN_004C2480(value);
    }
    __forceinline ~ProfileFieldText() throw() {
        get().~wstring();
    }
    __forceinline std::wstring& get() {
        return *reinterpret_cast<std::wstring*>(storage);
    }
private:
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];
};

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
    ProfileFieldText text;
    __forceinline WriteStringField(Gff4::BlockRef& block, unsigned int id)
        : text(L"") {
        block.SetStringById(id, text.get());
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

namespace ECBase {
template<> class ECDynArray<AddInRecord> {
    typedef AddInRecord T;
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

class AddInManagerAccess : public EclipseGame {
public:
    AddInsManager* GetAddInManager();
};
#pragma comment(linker, "/alternatename:?GetAddInManager@AddInManagerAccess@@QAEPAVAddInsManager@@XZ=?GetAddInManager@EclipseGame@@QAEPAHXZ")

class OnlineFeatures {
public:
    void SaveProfileAddinList(Gff4::BlockRef* root);
};

// FUNCTION: 0x0047BF60
void OnlineFeatures::SaveProfileAddinList(Gff4::BlockRef* root) {
    if (EclipseGame::Get()) {
        AddInsManager* mgr = static_cast<AddInManagerAccess*>(EclipseGame::Get())->GetAddInManager();
        Gff4::BlockRef list;
        root->GetStructListField(&list, 0x65f4);
        if (list.block) {
            int count = mgr->records0.size();
            list.ResizeList(count);
            for (int i = 0; i < count; ++i) {
                Gff4::BlockRef rec;
                list.GetStructListElement(&rec, i);
                if (rec.block) {
                    rec.SetStringById(0x65f6, mgr->records0.At(i).w1c);
                    {
                        WriteEmptyFields fields(rec);
                    }
                    unsigned char a = reinterpret_cast<const unsigned char&>(mgr->records0.At(i).field15d);
                    rec.SetUInt8(0x65f8, a);
                    a = mgr->records0.At(i).b174;
                    rec.SetUInt8(0x65f7, a);
                }
            }
        }
    }
}
