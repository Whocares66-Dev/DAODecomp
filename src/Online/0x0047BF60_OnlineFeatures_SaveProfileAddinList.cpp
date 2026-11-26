#include "OnlineFeatures.h"
#include "AddInsManager.h"
#include "EclipseGame.h"
#include "Gff4/BlockRef.h"

static __forceinline AddInRecord& UncheckedRecord(ECBase::ECDynArray<AddInRecord>& arr, unsigned int i)
{
    if (!arr.RawFirst() || i >= arr.InlineSize())
        return ECBase::ECDynArray<AddInRecord>::s_default;
    AddInRecord* volatile* p = &arr.RawFirstRef();
    return (*p)[i];
}

namespace {
class ProfileFieldText {
public:
    __forceinline ProfileFieldText(const wchar_t* value) {
        get().ECString::ECString(value);
    }
    __forceinline ~ProfileFieldText() throw() {
        get().~ECString();
    }
    __forceinline ECBase::ECString& get() {
        return *reinterpret_cast<ECBase::ECString*>(storage);
    }
private:
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
};

class WriteStringField {
public:
    ProfileFieldText text;
    __forceinline WriteStringField(Gff4::BlockRef& block, unsigned int id)
        : text(L"") {
        block.SetStringById(id, &text.get());
    }
};

class WriteEmptyFields {
public:
    __forceinline WriteEmptyFields(Gff4::BlockRef& rec)
        : field(WriteFirst(rec), 0x65fa) {}
private:
    WriteStringField field;
    __forceinline Gff4::BlockRef& WriteFirst(Gff4::BlockRef& rec) {
        field.WriteStringField::WriteStringField(rec, 0x65f9);
        field.~WriteStringField();
        return rec;
    }
};
}

// FUNCTION: 0x0047BF60
void OnlineFeatures::SaveProfileAddinList(Gff4::BlockRef* root)
{
    if (EclipseGame::Get()) {
        AddInsManager* mgr = EclipseGame::Get()->GetAddInManager();
        Gff4::BlockRef list;
        root->GetStructListField(&list, 0x65f4);
        if (list.block) {
            int count = (int)mgr->InlineSize();
            list.ResizeList(count);
            for (int i = 0; i < count; ++i) {
                Gff4::BlockRef rec;
                list.GetStructListElement(&rec, i);
                if (rec.block) {
                    rec.SetStringById(0x65f6, &UncheckedRecord(*mgr, i).w1c);
                    {
                        WriteEmptyFields fields(rec);
                    }
                    unsigned char a = static_cast<unsigned char>(UncheckedRecord(*mgr, i).field15d);
                    rec.SetUInt8(0x65f8, &a);
                    a = UncheckedRecord(*mgr, i).b174;
                    rec.SetUInt8(0x65f7, &a);
                }
            }
        }
    }
}
