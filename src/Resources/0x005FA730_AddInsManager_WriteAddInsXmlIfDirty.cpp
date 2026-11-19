// Candidate for 0x005FA730 AddInsManager::WriteAddInsXmlIfDirty.

class AddInsManager {
public:
    int pad0[0xBD];
    char unk2F4;
    bool unk2F5;
    bool TryLock();
    void Unlock();
    void SaveAddInsXml();
    void WriteAddInsXmlIfDirty();
};

// FUNCTION: 0x005FA730
void AddInsManager::WriteAddInsXmlIfDirty()
{
    if (unk2F5) {
        if (TryLock()) {
            SaveAddInsXml();
            Unlock();
            unk2F5 = false;
        }
    }
}
