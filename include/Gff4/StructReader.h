#pragma once
#include "Gff4/TemplateView.h"
#include <stddef.h>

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
class Field;
class ListReader;
class GenericRef;
struct ListPtr;
class ImageView;
struct FileHeader;

__declspec(noinline) const wchar_t *ReadStringPtrAt(unsigned int *base, int offset);
unsigned int ReadDwordAt(char *base, unsigned int offset);
ECBase::ECString __cdecl ReadWString(unsigned int *base, int fieldOffset);
__declspec(noinline) float ReadFloat(char *base, int fieldOffset);
unsigned char ReadByte(unsigned char *base, int fieldOffset);
void *__cdecl CopyFloatVector4At(float *out, char *data, int offset);
float *CopyFloatVector3(float *__restrict dst, const char *base, int offset);
float *__cdecl ReadFloatVector4At(float *out, char *data, int offset);
float *__cdecl ReadMatrix4At(float *out, unsigned char *base, int offset);
void *__cdecl ReadVector4At(unsigned int *out, unsigned char *base, int offset);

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
    StructReader(int base, int size, int data) : image((FileHeader *)base), imageSize(size), dataPtr((char *)data)
    {
    }
    StructReader(int base, int size, int type, int data)
        : image((FileHeader *)base), imageSize(size), typeIndex(type), dataPtr((char *)data)
    {
    }
    StructReader(void *base, unsigned int size, unsigned int type, void *data); // 0x004D50E0
    StructReader(unsigned int size, unsigned int type, unsigned int base, unsigned int data)
    {
        imageSize = size;
        typeIndex = type;
        image = (FileHeader *)base;
        dataPtr = (char *)data;
        if (data > base + size || data <= base)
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
    StructReader GetStructField(Field *field);
    void GetStructField(StructReader *out, Field *field);
    GenericRef *GetValueRefById(GenericRef *out, unsigned int fieldId);
    const wchar_t *ReadStringPtr(Field *field, void *defaultValue);
    const wchar_t *ReadStringById(unsigned int id, void *defaultString);
    ListReader ReadList(Field *field);
    ListReader *ReadList(ListReader *out, Field *field);
    void *ReadListById(void *out, unsigned int fieldId);
    bool HasField(unsigned int fieldId);
    unsigned int ReadDword(Field *field, unsigned int *value);
    __declspec(noalias) unsigned int ReadDwordById(unsigned int fieldId, unsigned int *value);
    ECBase::ECString ReadWString(Field *field, const ECBase::ECString &defaultText);
    float ReadFloat(Field *field, float *defaultValue);
    unsigned char ReadByte(Field *field, unsigned char *defaultValue);
    ECBase::ECString ReadWStringById(unsigned int fieldId, const ECBase::ECString &fallback); // 0x004EC010
    __declspec(noalias) float ReadFloatById(unsigned int fieldId, float *defaultValue);
    unsigned char ReadByteById(unsigned int fieldId, unsigned char *defaultValue);
    StructReader *ReadStructById(StructReader *out, unsigned int id);
    StructReader ReadStructById(unsigned int id);
    __declspec(noalias) Math::Vector4f *ReadFloatVector4(Math::Vector4f *out, Field *field, float *defaultValue);
    Math::Vector4f *ReadFloatVector4(Math::Vector4f *out, Field *field, void *defaultValue);
    // MakeListReader writes the start of the image data and the list's byte offset.
    struct ListPointer
    {
        char *data;
        unsigned int offset;

        // The list is a count word followed by its entries
        static const unsigned int *HeaderAt(const char *data, unsigned int offset)
        {
            return (const unsigned int *)(data + offset);
        }
        template <class T> static const T *EntriesAt(const char *data, unsigned int offset)
        {
            return (const T *)(HeaderAt(data, offset) + 1);
        }
    };
    __declspec(noalias) ListPointer *MakeListReader(ListPointer *out, Field *field);
    ListPointer *GetListReaderById(ListPointer *out, unsigned int id);
    Math::Vector4f *ReadFloatVector4ById(Math::Vector4f *out, unsigned int id, float *defaultValue);                    // 0x0057E790
    __declspec(noalias) Math::Vector4f *ReadFloatVector4ById(Math::Vector4f *out, unsigned int id, void *defaultValue); // 0x00589D70
    Math::Vector4f *ReadFloatVector3(Math::Vector4f *out, const Field *field, const float *defaultValue);
    Math::Vector4f *ReadFloatVector3(Math::Vector4f *out, const Field *field,
                                     const Math::Vector4f &fallback);              // 0x00587F20
    Math::Vector4f *ReadFloatVector3ById(Math::Vector4f *out, int fieldId, const float *defaultValue); // 0x00588290
    __declspec(noalias) ListPtr *GetListPtrById(ListPtr *__restrict out, unsigned int id);
    Math::Matrix4x4f *ReadMatrix4(Math::Matrix4x4f *out, Field *field, const Math::Matrix4x4f *defaultValue);
    void *ReadVector4(unsigned int *out, Field *field, void *defaultValue);
    __declspec(noalias) void *ReadVector4ById(unsigned int *out, unsigned int id, void *defaultValue); // 0x0058D060
    LocString ReadLocalisedString(const Field *field, const LocString &defaultValue);
    LocString GetLocalisedString(unsigned int id, const LocString &defaultValue);
    double ReadDouble(Field *field, double *defaultValue);
    int HasGff4Header();
    int HasGff4Header() const;
};
} // namespace Gff4
