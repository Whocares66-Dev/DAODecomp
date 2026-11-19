// Candidate for 0x00741F10 Command::Command. Check: python tools/daocheck.py <this file>

class CDataArrays;

class Command {
public:
    unsigned short sequence;
    unsigned char type;
    CDataArrays* data;
    int signalComplete;
    int isStatic;
    int playerIssued;

    Command();
};

// FUNCTION: 0x00741F10
Command::Command() {
    sequence = 0;
    type = 0;
    data = 0;
    signalComplete = 1;
    isStatic = 0;
    playerIssued = 0;
}
