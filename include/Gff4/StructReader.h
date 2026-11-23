#pragma once
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other) throw();
    ~wstring();
};
}
namespace LocalisedString { void* __cdecl ReadGFF4(void* out, const void* base, int offset); }
double __cdecl GetDoubleAtOffset(char* base, int offset);

namespace Gff4 {
struct Field {
    unsigned int unk0;
    union { unsigned int typeWord; struct { unsigned short type, unk6; }; };
    unsigned int offset;
};
struct TemplateView { Field* FindFieldById(unsigned int fieldId); };
struct ImageView {
    int pad0[6];
    int dataBase;
    void GetTemplateView(void* out, unsigned int id);
};
struct ListReader { void* data; unsigned int offset; };

__declspec(noinline) void* ReadStringPtrAt(void* base, int offset);
unsigned int ReadDwordAt(void* base, unsigned int offset);
void* __cdecl ReadWString(void* out, void* base, int fieldOffset);
__declspec(noinline) float ReadFloat(void* base, int fieldOffset);
unsigned char ReadByte(void* base, int fieldOffset);
void* __cdecl CopyFloatVector4At(void* out, void* data, int offset);
void CopyFloatVector3(float* dst, const void* base, int offset);
void* __cdecl ReadFloatVector4At(void* out, void* data, int offset);
void* __cdecl ReadMatrix4At(void* out, unsigned char* base, int offset);
void* __cdecl ReadVector4At(void* out, unsigned char* base, int offset);

class StructReader {
public:
    ImageView* image;
    unsigned int imageSize;
    unsigned int typeIndex;
    char* dataPtr;

    StructReader() {}
    StructReader(int base, int size, int type, int data)
        : image((ImageHeader*)base), imageSize(size), typeIndex(type), dataPtr((char*)data) {}
    StructReader(unsigned int size, unsigned int type, unsigned int base, unsigned int data) {
        imageSize = size;
        typeIndex = type;
        image = (ImageHeader*)base;
        dataPtr = (char*)data;
        if (data > base + size || data <= base) {
            image = 0;
            imageSize = 0;
            dataPtr = 0;
        }
    }

    unsigned int* GetQword_0x0(unsigned int* out);
    TemplateView* GetTemplateView(void* out);
    unsigned int* GetFieldTypeWord(unsigned int* out, Field* field);
    unsigned int GetFieldRawDword(Field* field);
    StructReader GetStructField(Field* field);
    void GetStructField(void* out, void* field);
    void* GetValueRefById(void* out, unsigned int fieldId);
    void* ReadStringPtr(void* field, void* defaultValue);
    void* ReadStringById(unsigned int id, void* defaultString);
    void* ReadList(void* field, void* valueRef);
    void* ReadListById(void* out, unsigned int fieldId);
    bool HasField(unsigned int fieldId);
    unsigned int ReadDword(unsigned int* field, unsigned int* value);
    void ReadDwordById(unsigned int fieldId, unsigned int* value);
    void* ReadWString(void* out, void* field, void* defaultText);
    float ReadFloat(void* field, float* defaultValue);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
    void* ReadWStringById(void* out, unsigned int fieldId, void* defaultText);
    float ReadFloatById(unsigned int fieldId, float* defaultValue);
    unsigned char ReadByteById(unsigned int fieldId, unsigned char* defaultValue);
    StructReader ReadStructById(unsigned int id);
    void* ReadFloatVector4(void* out, void* field, float* defaultValue);
    void* ReadFloatVector4(void* out, void* field, void* defaultValue);
    void* MakeListReader(void* out, void* valueRef);
    void* GetListReaderById(void* out, unsigned int id);
    void* ReadFloatVector4ById(void* out, unsigned int id, float* defaultValue);
    void* ReadFloatVector4ById(void* out, unsigned int id, void* defaultValue);
    void* ReadFloatVector3(void* out, const void* field, const float* defaultValue);
    void* ReadFloatVector3ById(void* out, int fieldId, const float* defaultValue);
    void* GetListPtrById(void* __restrict out, unsigned int id);
    void* ReadMatrix4(void* out, void* field, void* defaultValue);
    void* ReadVector4(void* out, void* field, void* defaultValue);
    void* ReadVector4ById(void* out, unsigned int id, void* defaultValue);
    void* ReadLocalisedString(void* out, const void* field, const void* defaultValue);
    void* GetLocalisedString(void* out, unsigned int id, const void* defaultValue);
    double ReadDouble(void* field, double* defaultValue);
    int HasGff4Header();
};
}
