#pragma once

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int spinCount);
    int pad[8];
};
}

namespace ECResMan {
class ReadRequest {
public:
    ReadRequest(void* resource);
    void* resource;  // +0x0 own, 2 files; also: ? unk0 (used, 1 files)
    int unk4;  // +0x4 own, 3 files
    Multithreading::Mutex mutex;  // +0x8 own, 4 files [width from tsv]
};
}

