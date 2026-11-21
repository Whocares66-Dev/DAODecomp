#pragma once

class ScriptArrayRef {
public:
    ScriptArrayRef(void* vector);
    void* elements;  // +0x0 own, 4 files [type?]; also: void* elements (used, 10 files)
    int* refCount;  // +0x4 own, 3 files; also: int unk4 (used, 3 files)
};
