#pragma once

#include <string.h>

struct FeslCallback {
    struct {
        int unk0, unk4, unk8, unkC, unk10;
    } prefix;
    int unk14;
};

struct ErrorCase {
    int code;
    int unk4;
    char payload[16];
    FeslCallback unk18;
    FeslCallback callback;
    unsigned size;
};

class ErrorQueue {
public:
    bool AddNewErrorCase(int code, FeslCallback callback, const void* payload, volatile unsigned size);
    int count;  // +0x0 own, 1 files
    ErrorCase cases[10];  // +0x4 own, 1 files [width from tsv]
};
