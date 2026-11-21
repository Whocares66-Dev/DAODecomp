#pragma once

namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(void* obj, unsigned int bytes);
};
}

namespace Graphics {
struct ShaderTokenVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void* slot4;
};
}

namespace Graphics {
class ShaderHolder {
public:
    ShaderTokenVtable* vftablePtr;
};
}

namespace D3DDriver {
class ShaderConstantTable {
public:
    void* FindParameterByName(const char* name);
};
}

namespace Graphics {
class Shader {
public:
    void GetMemoryFootprint(MemoryFootprintTally* tally);
    void* GetParameterByName(const char* name);
    bool IsValid() const;
    char pad_0000[0x10];  // +0x0 unproven
    bool unk10;  // +0x10 own, 1 files
    char pad_0011[0x3];  // +0x11 unproven
    void* unk14;  // +0x14 own, 1 files; also: int unk14 (own, 1 files)
    ShaderHolder* unk18;  // +0x18 own, 1 files; also: int unk18 (own, 1 files)
    char pad_001C[0xC];  // +0x1C unproven
    D3DDriver::ShaderConstantTable constants;  // +0x28 own, 1 files [width from tsv]
};
}
