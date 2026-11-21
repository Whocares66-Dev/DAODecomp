#pragma once

namespace General {
class Token {
public:
    virtual ~Token() {}
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class BatchMember {
public:
    BatchMember();
    ~BatchMember();
    int unk0[3];
};
}

namespace Graphics {
class Batch : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~Batch();  // slot 0, 0x00870980
    virtual void vf04();  /* new slot 1, not yet matched */
    virtual void SetElementCount(unsigned count);  /* new slot 2, not yet matched, named after D3DDriver::D3DBatch::SetElementCount */
    virtual void vf0C();  /* new slot 3, not yet matched */
    virtual void SetFirstVertex(unsigned v);  /* new slot 4, not yet matched, named after D3DDriver::D3DBatch::SetFirstVertex */
    virtual int GetParam();  /* new slot 5, not yet matched, named after Graphics::MaterialInternalParamTemp::GetParam */
    virtual void vf18();  /* new slot 6, not yet matched */
    virtual void vf1C();  /* new slot 7, not yet matched */
    virtual void SetFont(void* font);  /* new slot 8, not yet matched, named after Console::Console::SetFont */
    virtual int GetVertexCount();  /* new slot 9, not yet matched, named after D3DDriver::D3DBatchIndex::GetVertexCount */
    virtual void vf28();  /* new slot 10, not yet matched */
    virtual int GetResourceContext();  /* new slot 11, not yet matched, named after Graphics::MaterialObject::GetResourceContext */
    virtual void AddVertexStream(void* stream, unsigned number, unsigned offset, unsigned stride, bool clear);  /* new slot 12, not yet matched, named after D3DDriver::D3DBatch::AddVertexStream */
    virtual void vf34();  /* new slot 13, not yet matched */
    virtual /*?*/ void _purecall(/* signature not read: see the disassembly */) = 0;  /* new slot 14, not yet matched, pure */
    Batch(int a, bool b);
    int unk8;  // +0x8 own, 7 files; also: int typeTag (structs.csv, 1 files)
    Graphics::BatchMember member0C;  // +0xC own, 2 files [width from tsv]
    bool indexed;  // +0x18 own, 2 files
};
}

