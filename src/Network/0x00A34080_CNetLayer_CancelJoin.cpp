extern int DAT_00B58DF4;

class CNetLayer {
public:
    int CancelJoin();
private:
    int pad0[0x431b4 / 4];
    int hostConnected;
    int joinInProgress;
    int pad1[(0x431dc - 0x431bc) / 4];
    int joinResultReady;
    int joinResult;
    int pad2[(0x431e8 - 0x431e4) / 4];
    int unk431E8;
    int unk431EC;
    unsigned int joinDeadlineTick;
};

// FUNCTION: 0x00A34080
int CNetLayer::CancelJoin()
{
    if (joinInProgress == 0)
        return 0;
    hostConnected = 0;
    joinInProgress = 0;
    joinResultReady = 0;
    joinResult = 0;
    unk431E8 = DAT_00B58DF4;
    unk431EC = DAT_00B58DF4;
    joinDeadlineTick = 0;
    return 1;
}
