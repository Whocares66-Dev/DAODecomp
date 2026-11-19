// Candidate for 0x006FEFA0 CAmbientDialogManager::Get. Check: python tools/daocheck.py <this file>

class CAmbientDialogManager {
public:
    CAmbientDialogManager();
    int pad0[0x44 / 4];
    static CAmbientDialogManager* s_instance;
    static CAmbientDialogManager* Get();
};

// FUNCTION: 0x006FEFA0
CAmbientDialogManager* CAmbientDialogManager::Get()
{
    if (s_instance == 0)
    {
        s_instance = new CAmbientDialogManager();
    }
    return s_instance;
}
