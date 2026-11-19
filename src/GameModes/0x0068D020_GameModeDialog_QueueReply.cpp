struct UIntVec {
    unsigned int* first;
    unsigned int* last;
    __forceinline unsigned int size() const {
        if (first == 0) return 0;
        return (unsigned int)(last - first);
    }
};

class GameModeDialog {
public:
    int pad0[0x1a8 / 4];
    UIntVec offeredReplies;
    int pad1[(0x254 - 0x1b0) / 4];
    int queuedReply;
    bool QueueReply(unsigned int index);
};

// FUNCTION: 0x0068D020
bool GameModeDialog::QueueReply(unsigned int index)
{
    if (offeredReplies.size() > index) {
        queuedReply = index;
        return true;
    }
    return false;
}
