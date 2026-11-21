#pragma once
#include <xmmintrin.h>
#include <vector>
namespace Gff4 {
struct FieldInfo { unsigned int unk0; unsigned short word4, unk6; int dword8; };
struct TemplateView { FieldInfo* FindFieldById(unsigned int); void* FindFieldById(); unsigned int GetStructSize(); };
struct File { TemplateView* GetTemplateView(void*, unsigned int); };
struct Buf : std::vector<unsigned char> { unsigned int Ptr() { if (!empty()) return (unsigned int)&*begin(); return 0; } };
struct FlatFile : File { char pad0[0x2c]; Buf data; int AddString(void*); };
struct FieldRef {
 unsigned int unk0;
 union { unsigned int flags; struct { unsigned short index, unk6; }; };
 unsigned int offset;
 bool IsStructRef() const { return ((flags >> 29) & 1) != 0; }
 static bool Bit30(unsigned int w) { return ((w >> 30) & 1) != 0; }
};
struct TypeWord { unsigned int v; TypeWord(unsigned int x) { v=x; } TypeWord(const TypeWord& o) { v=o.v; } };
class FlatRef {
public:
 FlatFile* file;
 union { int offset; unsigned int index; };
 union { unsigned int field8; unsigned char* field8ptr; };
 void* GetFieldPtr(void*);
 void SetVector4Field(void*, const float*);
 void SetVector4Field(FieldRef*, const float*);
 void SetDwordField(void*, const unsigned int*);
 void SetFloatField(void*, const float*);
 void* GetTemplateView(void*);
 TemplateView* GetTemplateView(void*, unsigned int, void*);
 void SetOffsetField(void*, unsigned int);
 void SetOffsetFieldById(int, unsigned int);
 void* Set(FlatFile*, unsigned int, unsigned int);
 void* GetStructListElement(void*, unsigned int);
 void SetVector4FieldById(unsigned int, const float*);
 void SetStringElement(unsigned int, void*);
 void SetStringField(unsigned int, void*);
 void SetByteField(void*, const unsigned char*);
 void* GetFieldRefById(void*, unsigned int);
 void* GetFieldRefById(FieldRef*, unsigned int);
 void SetStructRefField(void*);
 void SetStructRefFieldById(unsigned int, void*);
 void SetDword4Field(void*, const unsigned int*);
 void SetFloat16Field(unsigned int, float*);
 void SetFloat4Field(void*, const float*);
 void* GetFieldRef(void*, void*);
 void* GetDataPtr();
 void SetGenericRef(void*, unsigned int, unsigned int);
 void SetGenericRef(void*, TypeWord, unsigned int);
 void SetStructRefField(FieldRef*, FlatRef*);
};
}
