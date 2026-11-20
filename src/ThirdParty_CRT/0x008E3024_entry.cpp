// Candidate for 0x008E3024 entry. Check: python tools/daocheck.py <this file>

void __security_init_cookie();
void ___tmainCRTStartup();

// FUNCTION: 0x008E3024
void entry()
{
    __security_init_cookie();
    ___tmainCRTStartup();
}
