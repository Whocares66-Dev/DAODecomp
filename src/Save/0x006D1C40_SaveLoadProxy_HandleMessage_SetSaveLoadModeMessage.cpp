struct SaveLoadModeMessage {
    int pad0;
    int mode;
};

class SaveLoadProxy {
public:
    void SetMode(int);
    bool HandleMessage_SetSaveLoadModeMessage(SaveLoadModeMessage* message);
};

// FUNCTION: 0x006D1C40
bool SaveLoadProxy::HandleMessage_SetSaveLoadModeMessage(SaveLoadModeMessage* message)
{
    SetMode(message->mode);
    return true;
}
