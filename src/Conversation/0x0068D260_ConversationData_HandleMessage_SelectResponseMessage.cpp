// Candidate for 0x0068D260 ConversationData::HandleMessage_SelectResponseMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeDialog
{
public:
    unsigned char HandleMessage_SelectResponseMessage(const void* msg);
};

class ConversationData
{
public:
    int pad0[0x39];          // +0x00 .. +0xE3
    GameModeDialog* owner;   // +0xE4
    unsigned char HandleMessage_SelectResponseMessage(const void* msg);
};

// FUNCTION: 0x0068D260
unsigned char ConversationData::HandleMessage_SelectResponseMessage(const void* msg)
{
    return owner->HandleMessage_SelectResponseMessage(msg);
}
