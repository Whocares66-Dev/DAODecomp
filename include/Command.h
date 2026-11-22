#pragma once
#include "CRules.h"
#include "Gff4/TypeWord.h"
namespace std {
class wstring {
public:
    int unk0;
    wchar_t small[8];
    int unk14;
    unsigned int capacity;
    wstring();
    wstring(const wchar_t*);
    wstring(const char*);
    wstring(const wstring&);
    wstring& operator=(const wstring&);
    ~wstring();
    wstring operator+(const wchar_t* rhs) const;
    wstring operator+(const wstring& rhs) const;
    const wchar_t* c_str() const { return capacity >= 8 ? *(const wchar_t**)small : small; }
};
}
class LocString {
public:
    int unk0, stringId;
    std::wstring text;
    int unk24;
    LocString();
    LocString(unsigned int stringId);
    LocString(const wchar_t* s);
};
#include <string.h>

class CResGFF;
namespace Gff4 {
class Block;
class BlockRef {
public:
    union { Block* block; int unk0; };
    unsigned int unk4, offset;
    void SetUInt8(unsigned int fieldId, void* value);
    void SetUInt16(unsigned int fieldId, unsigned short* value);
    __declspec(noalias) unsigned char GetUInt8(unsigned int fieldId, unsigned char* defaultValue);
    bool HasField(unsigned int id);
    BlockRef GetStructField(unsigned int id);
};
}
class CDataArrays {
public:
    virtual ~CDataArrays() {}
    virtual void unk4();
    virtual int NotEquals(CDataArrays* other);
    int pad0[7];
    CDataArrays();
    CDataArrays(const CDataArrays& other);
    void ReadFromSave(CResGFF* resGff, unsigned int parentStruct, Gff4::BlockRef* blockRef);
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
    int GetObject(unsigned int);
    int GetInteger(unsigned int);
    static unsigned int __cdecl DefineSaveStruct(void* templateSet);
};
class CResGFF {
public:
    int AddStructField(int* outStructIndex, void* structRef, char* label, unsigned int structType);
    int WriteFieldBYTE(void* structRef, unsigned char value, char* label);
    int WriteFieldWORD(void* structRef, unsigned short value, char* label);
    int GetStruct(int* outStruct, unsigned int* structHandle, char* label);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
    unsigned short ReadFieldWORD(unsigned int* structHandle, char* label, int* success, unsigned short defaultValue);
};
namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
wstring operator+(const wchar_t* lhs, const wstring& rhs);
}
namespace Gff4 {
struct Hdr {
    unsigned int id;
    int a, b, c;
    Hdr() { memset(this, 0, 16); }
};
class Template {
public:
    Hdr h;
    std::vector<void*> fields;
    Template(unsigned int i) : fields(0) { h.id = i; }
    void AddField(unsigned int id, TypeWord typeWord);
    void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); }
};
class RootedFile { public: int AddTemplate(void* templateByValue); };
}
class Command {
public:
    Command();
    Command(const Command& source);
    Command* CopyFrom(const Command* source);
    void FreeData();
    void SetSequence(unsigned short sequence);
    void SetType(unsigned char t);
    int operator==(const Command& other) const;
    int RespectsHoldPosition();
    int Write(CResGFF* gff, void* a2, Gff4::BlockRef& a3);
    std::wstring GetIconName();
    LocString GetDisplayName();
    int Read(CResGFF* dataNode, int key, Gff4::BlockRef& gffStruct);
    static int __cdecl BuildSaveTemplate(void* builder);
    unsigned short sequence;
    unsigned char type;  // +0x2 own, 12 files; also: ? type (own, 1 files), uint8_t type (structs.csv, 1 files)
    unsigned char unk3;  // +0x3 used, 2 files
    CDataArrays* data;  // +0x4 own, 24 files; also: ? data (own, 2 files), ? unk4 (own-unnamed, 1 files), int unk4 (base-of-matched, 2 files)
    int signalComplete;  // +0x8 own, 8 files; also: ? signalComplete (own, 1 files), ? unk8 (own-unnamed, 2 files), ? sequence (base-of-matched, 1 files)
    int isStatic;  // +0xC own, 13 files; also: ? isStatic (own, 2 files), ? paperdoll (base-of-matched, 1 files), int unkC (used, 2 files)
    int playerIssued;  // +0x10 own, 10 files; also: int signalComplete, isStatic, playerIssued (own, 1 files), int unk10 (used, 2 files)
};
