#pragma once

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    int pad[8];
~Mutex();
};
}

namespace GraphicsStructures {
class VertexPool {
public:
    virtual ~VertexPool();  // slot 0, 0x005626C0
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
    VertexPool();
    Multithreading::Mutex mutex;  // +0x4 own, 3 files [width from tsv]
    int unk24;  // +0x24 own, 2 files; also: ? unk24 (base-of-matched, 1 files), ? vb24 (used, 1 files)
    int unk28;  // +0x28 own, 2 files; also: ? unk28 (base-of-matched, 1 files), ? vb28 (used, 1 files)
    int unk2C;  // +0x2C own, 2 files; also: ? unk2C (base-of-matched, 1 files)
    int unk30;  // +0x30 own, 2 files; also: unsigned int unk24, unk28, unk2C, unk30 (base-of-matched, 1 files)
};
}
