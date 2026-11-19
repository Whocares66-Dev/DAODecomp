// Candidate for 0x00479610 OnlineFeatures::HandleMessage_ReConnectMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class OnlineFeatures {
public:
    void BeginReconnect();
    bool HandleMessage_ReConnectMessage(void* message);
};

// FUNCTION: 0x00479610
bool OnlineFeatures::HandleMessage_ReConnectMessage(void* message)
{
    BeginReconnect();
    return true;
}
