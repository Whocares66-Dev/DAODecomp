#pragma once
#pragma push_macro("TypeWord")
#undef TypeWord
#include "Gff4/TypeWord.h"
#include <xmmintrin.h>
#include <vector>
#include "ECBase/ECString.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FlatFile.h"
namespace Math
{
class Vector4f;
}
namespace Gff4
{
class Field;
struct FlatListRef;
// GetBlockRef (0x00A2A5E0) returns the file and the byte offset of a block.
struct FlatBlockRef
{
    FlatFile *file;      // +0x00
    unsigned int offset; // +0x04

    FlatBlockRef(FlatFile *file, unsigned int offset) : file(file), offset(offset)
    {
    }
};

class FlatRef
{
  public:
    FlatRef()
    {
    }
    FlatFile *file;
    unsigned int index;
    unsigned int dataOffset;
    void *GetFieldPtr(Field *field) const; // 0x00A2AA10
    // Two setters the exe keeps apart by the value's type: 0x00569170 copies an aligned 16-byte vector with movaps (and
    // aligns its frame), 0x0057F720 assigns a Math::Vector4f (its operator=: a copy behind a self check).
    void SetVector4Field(Field *field, const float *value);          // 0x00569170
    void SetVector4Field(Field *field, const Math::Vector4f &value); // 0x0057F720
    // Both signed and unsigned 32-bit fields use the same store.
    template <class T> void SetDwordField(Field *field, const T *value) const; // 0x005691A0
    template <class T> void SetFloatField(Field *field, const T *value);       // 0x005691C0
    TemplateView *GetTemplateView(TemplateView *) const;                       // 0x00A2AE90
    TemplateView GetTemplateView() const;
    void SetOffsetField(Field *field, unsigned int value);
    void SetOffsetFieldById(int, unsigned int);
    FlatRef *Set(FlatFile *file, unsigned int index, unsigned int offset);
    void SetVector4FieldById(unsigned int, const float *);
    void SetStringField(unsigned int fieldId, const ECBase::ECString *text); // 0x0056CC70
    template <class T> void SetByteField(Field *field, const T *value);      // 0x0057F700
    void SetByteFieldById(unsigned int id, const unsigned char &value)
    {
        SetByteField((GetTemplateView)().FindFieldById(id), &value);
    }
    FlatRef *GetFieldRefById(FlatRef *out, unsigned int id); // 0x007B1910 (through GetFieldRef)
    FlatRef GetFieldRefById(unsigned int id);                // 0x0057F9B0 (a missing field gives (file, 0, 0))
    void SetStructRefFieldById(unsigned int id, FlatRef *target);
    void SetDword4Field(Field *, const float *);
    void SetFloat16Field(Field *field, float *matrix);
    void SetFloat4Field(Field *, const float *);
    FlatRef *GetFieldRef(FlatRef *out, Field *field);
    unsigned char *GetDataPtr() const; // 0x00A2A9C0
    void SetGenericRef(Field *field, TypeWord type, unsigned int offset);
    void SetStructRefField(Field *field, FlatRef *target);
};
template <class T> void FlatRef::SetDwordField(Field *field, const T *value) const
{
    if (field)
    {
        T *p = static_cast<T *>(GetFieldPtr(field));
        *p = *value;
    }
}
template <class T> void FlatRef::SetFloatField(Field *field, const T *value)
{
    if (field)
    {
        T *p = static_cast<T *>(GetFieldPtr(field));
        *p = *value;
    }
}
template <class T> void FlatRef::SetByteField(Field *field, const T *value)
{
    if (field)
    {
        T *p = static_cast<T *>(GetFieldPtr(field));
        *p = *value;
    }
}
} // namespace Gff4

// The field with an id in the reference's template.
inline Gff4::Field *FindField(Gff4::FlatRef &ref, unsigned id)
{
    return ref.GetTemplateView().FindFieldById(id);
}
#pragma pop_macro("TypeWord")
