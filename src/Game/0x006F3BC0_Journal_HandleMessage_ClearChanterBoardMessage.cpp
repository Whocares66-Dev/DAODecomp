// Candidate for 0x006F3BC0 Journal::HandleMessage_ClearChanterBoardMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Journal {
public:
    void ClearChanterBoard();
    bool HandleMessage_ClearChanterBoardMessage(int message);
};

// FUNCTION: 0x006F3BC0
bool Journal::HandleMessage_ClearChanterBoardMessage(int message) {
    ClearChanterBoard();
    return true;
}
