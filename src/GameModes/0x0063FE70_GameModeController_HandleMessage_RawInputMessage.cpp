// Candidate for 0x0063FE70 GameModeController::HandleMessage_RawInputMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
};
}

class Messages {
public:
    static void Send(void* msg, Eclipse::GroupedInputMappings* mappings);
};

class GameModeController {
public:
    void HandleMessage_RawInputMessage(void* msg);
};

// FUNCTION: 0x0063FE70
void GameModeController::HandleMessage_RawInputMessage(void* msg) {
    Messages::Send(msg, Eclipse::GroupedInputMappings::Get());
}
