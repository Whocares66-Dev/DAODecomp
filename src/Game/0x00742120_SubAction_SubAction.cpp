// Candidate for 0x00742120 SubAction::SubAction.

class CDataArrays;

class SubAction {
public:
    SubAction();
    int type;
    unsigned char uninterruptible;
    int savedField415D;
    int elapsedMs;
    int savedField415F;
    int durationMs;
    int startDelayMs;
    CDataArrays* data;
};

// FUNCTION: 0x00742120
SubAction::SubAction()
{
    type = 0;
    uninterruptible = 0;
    savedField415D = 0;
    elapsedMs = 0;
    savedField415F = 0;
    durationMs = 0;
    startDelayMs = 0;
    data = 0;
}
