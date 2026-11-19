// Candidate for 0x004E4E50 CTlkTable::HandleMessage_RimUnloadedMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CTlkTable {
public:
    bool UnloadFile(void* name);
    void HandleMessage_RimUnloadedMessage(void* msg);
};

// FUNCTION: 0x004E4E50
void CTlkTable::HandleMessage_RimUnloadedMessage(void* msg)
{
    UnloadFile((char*)msg + 4);
}
