// Candidate for 0x007A2260 CSSubActionHandler::HasData. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CSSubActionHandler {
public:
    static bool __stdcall HasData(int data, int creature);
};

// FUNCTION: 0x007A2260
bool __stdcall CSSubActionHandler::HasData(int data, int creature)
{
    return data ? true : false;
}
