class CDataArrays;

void* operator_new(unsigned int size);

class CDataArrays {
public:
    int pad0[8];
    CDataArrays(const CDataArrays& other);
};

class Command {
public:
    unsigned short sequence;
    unsigned char type;
    CDataArrays* data;
    int signalComplete;
    int isStatic;
    int playerIssued;

    Command(const Command& source);
};

// FUNCTION: 0x00741F30
Command::Command(const Command& source) {
    sequence = source.sequence;
    type = source.type;
    data = new CDataArrays(*source.data);
    signalComplete = source.signalComplete;
    isStatic = source.isStatic;
    playerIssued = source.playerIssued;
}
