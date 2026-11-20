// Candidate for 0x008985D0 FUN_008985D0 (LogitechLCD). Check: python tools/daocheck.py <this file>

class LogitechLCDState {
public:
    void Reset();

    char pad0[0x70];
    unsigned int field70;
    char pad1[0x90 - 0x74];
    unsigned int field90;
};

// FUNCTION: 0x008985D0
void LogitechLCDState::Reset()
{
    field90 = 0;
    field70 = 0;
}
