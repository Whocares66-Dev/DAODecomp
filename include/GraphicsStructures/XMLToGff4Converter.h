#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::XMLToGff4Converter: verify and fix; every line is from what matched files prove.
// sizeof 0x2DC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/File.h"
#include <string>
#include <vector>
#include <stddef.h>
class RawBuf;
namespace Stub { class ListAndString; }

namespace GraphicsStructures {
class StreamData;
class XMLToGff4Converter {
public:
    bool BuildMMH(unsigned char** outData, int* outSize, unsigned int platform);  // 0x005AB820
    bool BuildPHY(unsigned char** outData, int* outSize, unsigned char* hasPhysics, unsigned int platform);  // 0x005AB880
    int GetCurrentNodeType();  // 0x00599E80
    void PopNodeType();  // 0x00599F00
    void PushNodeType(const ECBase::ECString& name);  // 0x0059D380
    void ReadXMLData(void* node, void* out);  // 0x0059DD60
    StreamData* ReadXMLStreamData(void* xmlNode);  // 0x005B48A0
    void StoreSpawnVolumeData(StreamData* stream, void* dstRef);  // 0x0059D560
    XMLToGff4Converter(const char* xml, int size);  // 0x005A60D0
    ~XMLToGff4Converter();  // 0x0057A550
    void DefineMMHTemplates(void* xmlNode, void* flatFile);  // 0x005A7900
    void DefinePHYTemplates(void* flatFile);  // 0x005AA420

    void* root;  // +0x0
    char pad_0004[0x4];  // +0x4 nothing proves a field here
    std::wstring s08;  // +0x8
    std::wstring s24;  // +0x24
    std::wstring s40;  // +0x40
    char pad_005C[0x4];  // +0x5C nothing proves a field here
    char b60[16];  // +0x60, type RawBuf has no real header yet: bytes
    char b70[16];  // +0x70, type RawBuf has no real header yet: bytes
    char b80[16];  // +0x80, type RawBuf has no real header yet: bytes
    char pad_0090[0xC];  // +0x90 nothing proves a field here
    bool f9c;  // +0x9C structs.csv
    bool f9d;  // +0x9D structs.csv
    char pad_009E[0x6];  // +0x9E nothing proves a field here
    bool fA4;  // +0xA4 structs.csv
    char pad_00A5[0x3];  // +0xA5 nothing proves a field here
    ECBase::ECDynArray<StreamData*> v0a8;  // +0xA8
    char pad_00B8[0x8];  // +0xB8 nothing proves a field here
    std::vector<int> nodeStack;  // +0xC0
    char pad_00D0[0x4];  // +0xD0 nothing proves a field here
    char l0d4[52];  // +0xD4, type Stub::ListAndString has no real header yet: bytes
    Gff4::File f108;  // +0x108 structs.csv
    char pad_0134[0x80];  // +0x134 nothing proves a field here
    Gff4::File f1b4;  // +0x1B4 structs.csv
    char pad_01E0[0xFC];  // +0x1E0 to the end, nothing proves a field (DefineMMHTemplates 0x005A7900 writes a dword at +0x2D8: extent at least 0x2DC)
};
}
typedef char GraphicsStructures__XMLToGff4Converter_off_root[offsetof(GraphicsStructures::XMLToGff4Converter, root) == 0x0 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_s08[offsetof(GraphicsStructures::XMLToGff4Converter, s08) == 0x8 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_s24[offsetof(GraphicsStructures::XMLToGff4Converter, s24) == 0x24 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_s40[offsetof(GraphicsStructures::XMLToGff4Converter, s40) == 0x40 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_b60[offsetof(GraphicsStructures::XMLToGff4Converter, b60) == 0x60 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_b70[offsetof(GraphicsStructures::XMLToGff4Converter, b70) == 0x70 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_b80[offsetof(GraphicsStructures::XMLToGff4Converter, b80) == 0x80 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_f9c[offsetof(GraphicsStructures::XMLToGff4Converter, f9c) == 0x9C ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_f9d[offsetof(GraphicsStructures::XMLToGff4Converter, f9d) == 0x9D ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_fA4[offsetof(GraphicsStructures::XMLToGff4Converter, fA4) == 0xA4 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_v0a8[offsetof(GraphicsStructures::XMLToGff4Converter, v0a8) == 0xA8 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_nodeStack[offsetof(GraphicsStructures::XMLToGff4Converter, nodeStack) == 0xC0 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_l0d4[offsetof(GraphicsStructures::XMLToGff4Converter, l0d4) == 0xD4 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_f108[offsetof(GraphicsStructures::XMLToGff4Converter, f108) == 0x108 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_f1b4[offsetof(GraphicsStructures::XMLToGff4Converter, f1b4) == 0x1B4 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_size[sizeof(GraphicsStructures::XMLToGff4Converter) == 0x2DC ? 1 : -1];
