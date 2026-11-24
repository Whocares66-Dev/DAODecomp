#pragma once
// CDataArrays: the typed value lists an effect, a script event or a command carries (CGameEffect at +0x54, CScriptEvent,
// Command::data, SubAction::data), 0x20 bytes (structs.csv). Each list is made when first written and is null until then;
// the save format has one list per member (DefineSaveStruct 0x00A5C6D0: 0x4101..0x4107).
//   +0x00 vftable   0x00B5951C: slot 0 the deleting destructor 0x00A5B480 (~CDataArrays 0x00A5B3B0), slot 1 Equals
//                   0x00A5A3A0, slot 2 NotEquals 0x00A59E30 (calls Equals)
//   +0x04 integers  int32 list      +0x08 floats  float list         +0x0C flags  byte list
//   +0x10 objects   uint32 list     +0x14 strings string list        +0x18 vectors  +0x1C quaternions (16-byte lists)
// Members are out of line at the addresses noted; the getters and setters are the signatures the exe's own units compile
// to the exe's bytes with (src/Game/0x00A5xxxx_CDataArrays_*.cpp).
// <windows.h> (wingdi.h) renames GetObject to GetObjectA; the exe's member is CDataArrays::GetObject, so the header (and every
// unit that includes <windows.h> after it) declares and calls it under its own name.
#ifdef GetObject
#undef GetObject
#endif
namespace Gff4 { class BlockRef; }
namespace Math { class Vector4f; }
namespace ECBase { class ECString; }
class CResGFF;

class CDataArrays {
public:
    CDataArrays();                                                                  // 0x00A59E10
    CDataArrays(const CDataArrays& other);                                          // 0x00A5B4A0
    virtual ~CDataArrays();                                                         // 0x00A5B3B0
    virtual int Equals(const CDataArrays* other);                                        // 0x00A5A3A0
    virtual int NotEquals(const CDataArrays* other);                                    // 0x00A59E30
    int GetInteger(unsigned int index);                                             // 0x00A5A220
    float GetFloat(unsigned int index);                                             // 0x00A5A250
    int GetFlag(unsigned int index);                                                // 0x00A5A280
    int GetObject(unsigned int index);                                              // 0x00A5A2B0
    void* GetString(unsigned int index);                                            // 0x00A5A2E0 (a std::wstring*)
    Math::Vector4f* GetVector(unsigned int index);                                         // 0x00A59F10
    void SetInteger(unsigned int index, int value);                                 // 0x00A5B710
    void SetFloat(unsigned int index, float value);                                 // 0x00A5B7D0
    void SetFlag(unsigned int index, int value);                                    // 0x00A5B890
    void SetObject(unsigned int index, int value);                                  // 0x00A5B950
    void SetString(unsigned int index, ECBase::ECString* value);                    // 0x00A5BA10
    void SetVector(unsigned int index, Math::Vector4f* value);                      // 0x00A5A9B0
    void ReadFromSave(CResGFF* resGff, unsigned int parentStruct, Gff4::BlockRef* blockRef);  // 0x00A5BAD0
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);      // 0x00A5AA60
    static unsigned int __cdecl DefineSaveStruct(void* templateSet);                // 0x00A5C6D0
    void* integers;     // +0x04
    void* floats;       // +0x08
    void* flags;        // +0x0C
    void* objects;      // +0x10
    void* strings;      // +0x14
    void* vectors;      // +0x18
    void* quaternions;  // +0x1C
};
