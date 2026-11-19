// Candidate for 0x00A39A00 ECFileAccess::PNGFileAccess::PNGFileAccess. Check: python tools/daocheck.py <this file>

namespace ECFileAccess {
class FileAccess {
public:
    FileAccess(void* path, unsigned int access, unsigned int disposition, int accessHint);
    virtual ~FileAccess();
    void* handle;
};

class PNGFileAccess : public FileAccess {
public:
    PNGFileAccess(void* a1, void* a2, void* a3, void* a4);
    virtual ~PNGFileAccess();
    void BuildCrcTable();
    void ReadDescriptionChunk();
    int pad0[(0x448 - 0x4) / 4];
    unsigned char descriptionWritten;
};
}

// FUNCTION: 0x00A39A00
ECFileAccess::PNGFileAccess::PNGFileAccess(void* a1, void* a2, void* a3, void* a4)
    : FileAccess(a1, (unsigned int)a2, (unsigned int)a3, (int)a4) {
    BuildCrcTable();
    ReadDescriptionChunk();
}
