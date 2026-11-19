// Candidate for 0x00742060 Command::FreeData. Check: python tools/daocheck.py <this file>

class CDataArrays {
public:
    virtual ~CDataArrays() {}
};

class Command {
public:
    unsigned short sequence;
    unsigned char type;
    CDataArrays* data;
    int signalComplete;
    int isStatic;
    int playerIssued;

    void FreeData();
};

// FUNCTION: 0x00742060
void Command::FreeData() {
    if (data) {
        delete data;
        data = 0;
    }
}
