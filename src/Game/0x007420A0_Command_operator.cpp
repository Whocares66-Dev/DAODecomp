class CDataArrays;

class CDataArrays {
public:
    virtual void unk0();
    virtual void unk4();
    virtual int NotEquals(CDataArrays* other);
};

class Command {
public:
    unsigned short sequence;
    unsigned char type;
    CDataArrays* data;
    int signalComplete;
    int isStatic;
    int playerIssued;

    int operator==(const Command& other) const;
};

// FUNCTION: 0x007420A0
int Command::operator==(const Command& other) const {
    if (type != other.type) {
        return 0;
    }
    if (sequence != other.sequence) {
        return 0;
    }
    if (isStatic != other.isStatic) {
        return 0;
    }
    CDataArrays* d = data;
    if (d != 0) {
        CDataArrays* o = other.data;
        if (o != 0) {
            if (d->NotEquals(o)) {
                return 0;
            }
        }
    }
    return 1;
}
