#pragma once

// The ambient dialog manager singleton (CAmbientDialogManager::s_instance, created by Get 0x006FEFA0, 0x44 bytes).
class CAmbientDialogManager {
public:
    static CAmbientDialogManager* Get();       // 0x006FEFA0
    void Clear(unsigned int id, bool b, int c);  // 0x006FF8E0
};
