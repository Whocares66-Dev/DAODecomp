#pragma once
#pragma push_macro("TypeWord")
#undef TypeWord
#include "Gff4/TypeWord.h"
#include <xmmintrin.h>
#include <vector>
#include "ECBase/ECString.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FlatFile.h"
namespace Gff4
{
class Field;
struct FlatListRef;
struct FieldRef
{
    unsigned int unk0;
    union {
        unsigned int flags;
        struct
        {
            unsigned short index, unk6;
        };
    };
    unsigned int offset;
    bool IsStructRef() const
    {
        return ((flags >> 29) & 1) != 0;
    }
    static bool Bit30(unsigned int w)
    {
        return ((w >> 30) & 1) != 0;
    }
};

class FlatRef
{
  public:
    FlatRef()
    {
    }
    FlatFile *file;
    union {
        int offset;
        unsigned int index;
    };
    union {
        unsigned int dataOffset;
        unsigned char *dataOffsetPtr;
    };
    void *GetFieldPtr(void *);
    void SetVector4Field(void *, const float *);
    void SetVector4Field(FieldRef *, const float *);
    void SetDwordField(Field *, const unsigned int *);
    void SetDwordField(Field *, const unsigned int &);
    void SetFloatField(Field *, const float *);
    TemplateView *GetTemplateView(TemplateView *);
    TemplateView GetTemplateView();
    void SetOffsetField(void *, unsigned int);
    void SetOffsetFieldById(int, unsigned int);
    void *Set(FlatFile *, unsigned int, unsigned int);
    void *GetStructListElement(void *, unsigned int);
    void SetVector4FieldById(unsigned int, const float *);
    void SetStringElement(unsigned int, void *);
    inline __declspec(noinline) void SetStringField(unsigned int fieldId, void *text)
    {
        Gff4::TemplateView buf;
        Field *field = GetTemplateView(&buf)->FindFieldById(fieldId);
        void *s;
        s = (void *)((ECBase::ECString *)text)->c_str();
        if (field)
        {
            unsigned int off = file->AddString(&s);
            SetOffsetField(field, off);
        }
    }
    void SetByteField(Field *, const unsigned char *);
    __forceinline void SetByteFieldById(unsigned int id, const unsigned char &value)
    {
        SetByteField((GetTemplateView)().FindFieldById(id), &value);
    }
    void *GetFieldRefById(void *, unsigned int);
    void *GetFieldRefById(FieldRef *, unsigned int);
    void SetStructRefField(void *);
    void SetStructRefFieldById(unsigned int, void *);
    void SetDword4Field(Field *, const unsigned int *);
    void SetFloat16Field(unsigned int, float *);
    void SetFloat4Field(Field *, const float *);
    void *GetFieldRef(void *, void *);
    void *GetDataPtr();
    void SetGenericRef(void *, unsigned int, unsigned int);
    void SetGenericRef(void *, TypeWord, unsigned int);
    void SetStructRefField(FieldRef *, FlatRef *);
};
} // namespace Gff4
#pragma pop_macro("TypeWord")
