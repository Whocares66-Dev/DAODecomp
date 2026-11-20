namespace DirtySDK {
    void TelemApiControl(int a, unsigned int b, int c, int d);
}

// Performs a telemetry API control and sets the object's state to 2.
// FUNCTION: 0x0041E670
void __fastcall FUN_0041E670(int param_1)
{
    DirtySDK::TelemApiControl(*reinterpret_cast<int*>(param_1 + 4), 0x68616c74, 0, 0);
    *reinterpret_cast<int*>(param_1 + 8) = 2;
}
