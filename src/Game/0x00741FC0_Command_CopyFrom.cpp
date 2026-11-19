class CDataArrays;

void* operator_new(unsigned int size);

class CDataArrays {
public:
    virtual ~CDataArrays() {}
    int pad0[7];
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

    Command* CopyFrom(const Command* source);
};

// FUNCTION: 0x00741FC0
Command* Command::CopyFrom(const Command* source) {
    sequence = source->sequence;
    type = source->type;
    if (source->data != 0) {
        if (data != 0) {
            delete data;
        }
        data = new CDataArrays(*source->data);
    }
    signalComplete = source->signalComplete;
    isStatic = source->isStatic;
    playerIssued = source->playerIssued;
    return this;
}
