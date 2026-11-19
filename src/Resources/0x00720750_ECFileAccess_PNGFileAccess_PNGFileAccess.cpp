// Candidate for 0x00720750 ECFileAccess::PNGFileAccess::~PNGFileAccess. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
    void* handle;
};

class PNGFileAccess : public FileAccess {
public:
    virtual ~PNGFileAccess();
    int pad0[(0x448 - 0x4) / 4];
    unsigned char descriptionWritten;
};
}

// FUNCTION: 0x00720750
ECFileAccess::PNGFileAccess::~PNGFileAccess() {}
