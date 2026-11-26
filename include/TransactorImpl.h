#pragma once
#include <stddef.h>

// Fesl/DirtySDK transactor implementation (member function 0x00430840, ret 20).
class TransactorImpl {
public:
    int Nonblock(void* a, int b, void* c, void* d, int e);  // 0x00430840

    int unk00;                                              // +0x00
    char pad04[0x1C];
    int unk20;                                              // +0x20
    char pad24[0x04];
    int unk28;                                              // +0x28
    char pad2C[0x3394];
    int unk33C0;                                            // +0x33C0
};

typedef char TransactorImpl_off_unk33C0[offsetof(TransactorImpl, unk33C0) == 0x33C0 ? 1 : -1];
