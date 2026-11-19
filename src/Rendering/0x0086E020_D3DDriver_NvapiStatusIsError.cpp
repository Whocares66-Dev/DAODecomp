// Candidate for 0x0086E020 D3DDriver::NvapiStatusIsError.

void FUN_00A1E7A4(int status, char* buf);

class D3DDriver {
public:
    static bool NvapiStatusIsError(int status);
};

// FUNCTION: 0x0086E020
bool D3DDriver::NvapiStatusIsError(int status)
{
    char buf[0x40];
    if (status == 0) {
        return false;
    }
    FUN_00A1E7A4(status, buf);
    return true;
}
