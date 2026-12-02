#pragma once
#include "Gff4/TemplateView.h"
#include <stddef.h>

namespace Math
{
class Vector4f;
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
void *__cdecl ReadGFF4(void *out, const void *base, int offset);
}
double __cdecl GetDoubleAtOffset(char *base, int offset);

namespace Gff4
{
class Field;
class ListReader;
struct ImageHeader;

__declspec(noinline) void *ReadStringPtrAt(void *base, int offset);
unsigned int ReadDwordAt(void *base, unsigned int offset);
void *__cdecl ReadWString(void *out, void *base, int fieldOffset);
__declspec(noinline) float ReadFloat(void *base, int fieldOffset);
unsigned char ReadByte(void *base, int fieldOffset);
void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);
float *CopyFloatVector3(float *__restrict dst, const void *base, int offset);
void *__cdecl ReadFloatVector4At(void *out, void *data, int offset);
void *__cdecl ReadMatrix4At(void *out, unsigned char *base, int offset);
void *__cdecl ReadVector4At(void *out, unsigned char *base, int offset);

class StructReader
{
  public:
    ImageHeader *image;
    unsigned int imageSize;
    unsigned int typeIndex;
    char *dataPtr;

    StructReader()
    {
    }
    StructReader(int base, int size, int data) : image((ImageHeader *)base), imageSize(size), dataPtr((char *)data)
    {
    }
    StructReader(int base, int size, int type, int data)
        : image((ImageHeader *)base), imageSize(size), typeIndex(type), dataPtr((char *)data)
    {
    }
    StructReader(void *base, unsigned int size, unsigned int type, void *data); // 0x004D50E0
    StructReader(unsigned int size, unsigned int type, unsigned int base, unsigned int data)
    {
        imageSize = size;
        typeIndex = type;
        image = (ImageHeader *)base;
        dataPtr = (char *)data;
        if (data > base + size || data <= base)
        {
            image = 0;
            imageSize = 0;
            dataPtr = 0;
        }
    }

    unsigned int *GetQword_0x0(unsigned int *out);
    TemplateView GetTemplateView();
    TemplateView *GetTemplateView(void *out);
    unsigned int *GetFieldTypeWord(unsigned int *out, Field *field);
    unsigned int GetFieldRawDword(Field *field);
    StructReader GetStructField(Field *field);
    void GetStructField(void *out, void *field);
    void *GetValueRefById(void *out, unsigned int fieldId);
    void *ReadStringPtr(void *field, void *defaultValue);
    void *ReadStringById(unsigned int id, void *defaultString);
    ListReader ReadList(void *field);
    void *ReadList(void *out, void *field);
    void *ReadListById(void *out, unsigned int fieldId);
    bool HasField(unsigned int fieldId);
    unsigned int ReadDword(void *field, unsigned int *value);
    __declspec(noalias) unsigned int ReadDwordById(unsigned int fieldId, unsigned int *value);
    void *ReadWString(void *out, void *field, void *defaultText);
    float ReadFloat(void *field, float *defaultValue);
    unsigned char ReadByte(void *field, unsigned char *defaultValue);
    ECBase::ECString ReadWStringById(unsigned int fieldId, const ECBase::ECString &fallback); // 0x004EC010
    void *ReadWStringById(void *out, unsigned int fieldId, void *defaultText);
    __declspec(noalias) float ReadFloatById(unsigned int fieldId, float *defaultValue);
    unsigned char ReadByteById(unsigned int fieldId, unsigned char *defaultValue);
    void *ReadStructById(void *out, unsigned int id);
    StructReader ReadStructById(unsigned int id);
    __declspec(noalias) void *ReadFloatVector4(void *out, void *field, float *defaultValue);
    void *ReadFloatVector4(void *out, void *field, void *defaultValue);
    // MakeListReader writes the start of the image data and the list's byte offset.
    struct ListPointer
    {
        char *data;
        unsigned int offset;
    };
    __declspec(noalias) void *MakeListReader(void *out, void *valueRef);
    void *GetListReaderById(void *out, unsigned int id);
    __declspec(noalias) Quaternion ReadFloatVector4ById(unsigned int fieldId,
                                                        const Math::Vector4f &fallback); // 0x00589D70
    Math::Vector4f ReadFloatVector4ById(unsigned int id, float *defaultValue);           // 0x0057E790
    void *ReadFloatVector4ById(void *out, unsigned int id, float *defaultValue);
    void *ReadFloatVector4ById(void *out, unsigned int id, void *defaultValue);
    Quaternion ReadFloatVector4ById(unsigned int id, const Math::VectorUA4f &fallback); // 0x00589D70
    void *ReadFloatVector3(void *out, const void *field, const float *defaultValue);
    Math::Vector4f *ReadFloatVector3(Math::Vector4f *out, const void *field,
                                     const Math::Vector4f &fallback);                 // 0x00587F20
    Math::Vector4f ReadFloatVector3ById(int fieldId, const float *defaultValue);      // 0x00588290
    Math::Vector4f ReadFloatVector3ById(int fieldId, const Math::Vector4f &fallback); // 0x00588290
    void *ReadFloatVector3ById(void *out, int fieldId, const float *defaultValue);
    __declspec(noalias) void *GetListPtrById(void *__restrict out, unsigned int id);
    void *ReadMatrix4(void *out, void *field, void *defaultValue);
    void *ReadVector4(void *out, void *field, void *defaultValue);
    void *ReadVector4ById(void *out, unsigned int id, void *defaultValue);
    __declspec(noalias) Math::PointUA4f ReadVector4ById(unsigned int id, const Math::PointUA4f &fallback); // 0x0058D060
    void *ReadLocalisedString(void *out, const void *field, const void *defaultValue);
    LocString GetLocalisedString(unsigned int id, const LocString &defaultValue);
    void *GetLocalisedString(void *out, unsigned int id, const void *defaultValue);
    double ReadDouble(void *field, double *defaultValue);
    int HasGff4Header();
    int HasGff4Header() const;
};
} // namespace Gff4
