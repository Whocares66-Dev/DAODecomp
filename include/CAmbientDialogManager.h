#pragma once

// The ambient dialog manager singleton (CAmbientDialogManager::s_instance 0x00C35CF8, created by Get 0x006FEFA0: push 0x44 before ctor 0x006FEF20).
// Layout from the constructor 0x006FEF20: byte at +0 (gateWasShut), an ECHashMap at +4 (constructed by 0x00749F20 with defaults
// stored at +0x2C and +0x30 through edi+0x28/+0x2C, so it spans +4..+0x34), a dynamic array at +0x34 (constructed by 0x005D27A0, 0x10 bytes).
class CAmbientDialogManager {
public:
    static CAmbientDialogManager* Get();       // 0x006FEFA0
    void Clear(unsigned int id, bool b, int c);  // 0x006FF8E0

    bool gateWasShut;           // +0x00
    unsigned char pad_0001[3];  // +0x01, unproven
    unsigned char entries[0x30];    // +0x04 ECHashMap<unsigned int, AmbientDialogEntry*> (extent proven by the ctor, type kept out)
    unsigned char savedBarks[0x10]; // +0x34 dynamic array of saved barks (0x005D27A0)
};
typedef char CAmbientDialogManager_size[sizeof(CAmbientDialogManager) == 0x44 ? 1 : -1];
