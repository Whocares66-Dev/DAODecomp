// Candidate for 0x004025B0 EclipseGame::DispatchInput. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputMapper {
public:
    static InputMapper* Get();
    void Dispatch();
};

class EclipseGame {
public:
    static void DispatchInput();
};

// FUNCTION: 0x004025B0
void EclipseGame::DispatchInput()
{
    InputMapper::Get()->Dispatch();
}
