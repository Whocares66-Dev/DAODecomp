// Candidate for 0x00742140 SubAction::FreeData.

class CDataArrays {
public:
    virtual ~CDataArrays() {}
};

class SubAction {
public:
    SubAction();
    void FreeData();
    int type;
    unsigned char uninterruptible;
    int savedField415D;
    int elapsedMs;
    int savedField415F;
    int durationMs;
    int startDelayMs;
    CDataArrays* data;
};

// FUNCTION: 0x00742140
void SubAction::FreeData()
{
    if (data) {
        delete data;
        data = 0;
    }
}
