// Candidate for 0x006CB370 SaveLoadProxy::HandleMessage_SaveKeyFrameMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class SaveLoadProxy {
public:
    char pad0[0x16c];
    float keyFrameSeconds;
    bool HandleMessage_SaveKeyFrameMessage(int);
};

// FUNCTION: 0x006CB370
bool SaveLoadProxy::HandleMessage_SaveKeyFrameMessage(int)
{
    keyFrameSeconds = 0;
    return true;
}
