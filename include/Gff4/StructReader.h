#pragma once
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include <stddef.h>
#include <string.h>

namespace Math
{
class Vector4f;
class Matrix4x4f;
class VectorUA4f;
class PointUA4f;
} // namespace Math
namespace ECBase
{
class ECString;
}
class Quaternion;
class LocString;
namespace LocalisedString
{
LocString __cdecl ReadGFF4(const char *base, int offset);
}
double __cdecl GetDoubleAtOffset(char *base, int offset);

namespace Gff4
{
class ListReader;
class GenericRef;
struct ListPtr;

__declspec(noinline) const wchar_t *ReadStringPtrAt(const char *base, int offset);
unsigned int ReadDwordAt(const char *base, unsigned int offset);
ECBase::ECString __cdecl ReadStringAt(const char *base, unsigned int offset);
ECBase::ECString __cdecl ReadWString(const char *base, int fieldOffset);
__declspec(noinline) float ReadFloat(const char *base, int fieldOffset);
unsigned char ReadByte(const char *base, int fieldOffset);
template <class V> V *__cdecl CopyFloatVector4At(V *__restrict dst, const char *data, int offset);
float *CopyFloatVector3(float *__restrict dst, const char *base, int offset);
Quaternion *__cdecl ReadFloatVector4At(Quaternion *out, const char *data, int offset);
Math::Matrix4x4f *__cdecl ReadMatrix4At(Math::Matrix4x4f *out, const char *base, int offset);
Math::VectorUA4f *__cdecl ReadVector4At(Math::VectorUA4f *out, const char *base, int offset);

class StructReader
{
  public:
    FileHeader *image;
    unsigned int imageSize;
    unsigned int typeIndex;
    char *dataPtr;

    StructReader()
    {
    }
    StructReader(FileHeader *base, unsigned int size, char *data) : image(base), imageSize(size), dataPtr(data)
    {
    }
    StructReader(FileHeader *base, unsigned int size, unsigned int type, char *data); // 0x004D50E0
    StructReader(unsigned int size, unsigned int type, FileHeader *base, char *data)
    {
        imageSize = size;
        typeIndex = type;
        image = base;
        dataPtr = data;
        if (!ImageView::ContainsAddress(base, size, data))
        {
            image = 0;
            imageSize = 0;
            dataPtr = 0;
        }
    }

    ImageView *GetQword_0x0(ImageView *out);
    TemplateView GetTemplateView();
    TemplateView *GetTemplateView(TemplateView *out);
    unsigned int *GetFieldTypeWord(unsigned int *out, Field *field);
    unsigned int GetFieldRawDword(Field *field);
    GenericRef *GetGenericRef(GenericRef *out, Field *field); // 0x00815800
    StructReader GetStructField(Field *field);
    void GetStructField(StructReader *out, Field *field);
    GenericRef *GetValueRefById(GenericRef *out, unsigned int fieldId);
    // 0x00456370
    __declspec(noalias) inline __declspec(noinline) const wchar_t *ReadStringPtr(Field *field,
                                                                                 const wchar_t **defaultValue)
    {
        if (field != 0)
        {
            ImageView buf;
            FileHeader *header = GetQword_0x0(&buf)->data;
            char *base = header->Data();
            return ReadStringPtrAt(base, dataPtr + field->offset - base);
        }
        return *defaultValue;
    }
    const wchar_t *ReadStringById(unsigned int id, const wchar_t **defaultString);
    ListReader *ReadList(ListReader *out, Field *field);
    ListReader *ReadListById(ListReader *out, unsigned int fieldId);
    bool HasField(unsigned int fieldId);
    inline __declspec(noinline) unsigned int ReadDword(Field *field, unsigned int *value) // 0x004E4300
    {
        if (field)
        {
            ImageView buf;
            FileHeader *header = GetQword_0x0(&buf)->data;
            char *data = header->Data();
            return ReadDwordAt(data, field->offset + static_cast<unsigned int>(dataPtr - data));
        }
        return *value;
    }
    __declspec(noalias) unsigned int ReadDwordById(unsigned int fieldId, unsigned int *value);
    ECBase::ECString ReadWString(Field *field, const ECBase::ECString &defaultText);
    float ReadFloat(Field *field, float *defaultValue);
    unsigned char ReadByte(Field *field, unsigned char *defaultValue);
    ECBase::ECString ReadWStringById(unsigned int fieldId, const ECBase::ECString &fallback); // 0x004EC010
    __declspec(noalias) float ReadFloatById(unsigned int fieldId, float *defaultValue);
    unsigned char ReadByteById(unsigned int fieldId, unsigned char *defaultValue);
    StructReader *ReadStructById(StructReader *out, unsigned int id);
    StructReader ReadStructById(unsigned int id);
    __declspec(noalias) Math::Vector4f *ReadFloatVector4(Math::Vector4f *out, Field *field, const float *defaultValue);
    // The orientation overloads read an unaligned quaternion. All 13 calls to
    // 0x00589D70 supply rotations, including ReadNodeRotation at 0x0058CF60.
    Quaternion *ReadFloatVector4(Quaternion *out, Field *field, const Quaternion *defaultValue); // 0x00589D00
    // MakeListReader writes the start of the image data and the list's byte offset.
    struct ListPointer
    {
        char *data;
        unsigned int offset;

        bool IsValid() const;                                  // 0x00587D30
        ECBase::ECString GetElement(unsigned int index) const; // 0x0058C970

        // The list is a count word followed by its entries
        static unsigned int ReadCount(const char *data, unsigned int offset)
        {
            unsigned int count;
            memcpy(&count, data + offset, sizeof(count));
            return count;
        }
        static const unsigned int *HeaderAt(const char *data, unsigned int offset)
        {
            return reinterpret_cast<const unsigned int *>(data + offset);
        }
        unsigned int Count() const
        {
            return data && offset != ~0u ? ReadCount(data, offset) : 0;
        }
        template <class T> static T *EntriesAt(char *data, unsigned int offset)
        {
            return reinterpret_cast<T *>(data + offset + sizeof(unsigned int));
        }
        template <class T> static const T *EntriesAt(const char *data, unsigned int offset)
        {
            return reinterpret_cast<const T *>(data + offset + sizeof(unsigned int));
        }
    };
    __declspec(noalias) ListPointer *MakeListReader(ListPointer *out, Field *field);
    __declspec(noalias) ListPointer *GetListReaderById(ListPointer *out, unsigned int id);
    Math::Vector4f *ReadFloatVector4ById(Math::Vector4f *out, unsigned int id, const float *defaultValue); // 0x0057E790
    __declspec(noalias) Quaternion *ReadFloatVector4ById(Quaternion *out, unsigned int id,
                                                         const Quaternion *defaultValue);                 // 0x00589D70
    Math::Vector4f *ReadFloatVector3(Math::Vector4f *out, const Field *field, const float *defaultValue); // 0x00587F20
    __declspec(noalias) Math::Vector4f *ReadFloatVector3ById(Math::Vector4f *out, int fieldId,
                                                             const float *defaultValue); // 0x00588290
    __declspec(noalias) ListPtr *GetListPtrById(ListPtr *__restrict out, unsigned int id);
    Math::Matrix4x4f *ReadMatrix4(Math::Matrix4x4f *out, Field *field, const Math::Matrix4x4f *defaultValue);
    Math::VectorUA4f *ReadVector4(Math::VectorUA4f *out, Field *field, const float *defaultValue);
    __declspec(noalias) Math::VectorUA4f *ReadVector4ById(Math::VectorUA4f *out, unsigned int id,
                                                          const float *defaultValue); // 0x0058D060
    LocString ReadLocalisedString(const Field *field, const LocString &defaultValue);
    LocString GetLocalisedString(unsigned int id, const LocString &defaultValue);
    double ReadDouble(Field *field, double *defaultValue);
};
} // namespace Gff4

// The field with an id in the reader's template.
__forceinline Gff4::Field *FindField(Gff4::StructReader &reader, unsigned int id)
{
    Gff4::TemplateView view;
    return reader.GetTemplateView(&view)->FindFieldById(id);
}
