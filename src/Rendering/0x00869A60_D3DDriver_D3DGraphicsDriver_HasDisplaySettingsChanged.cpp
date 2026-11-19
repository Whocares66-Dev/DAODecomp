namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x12c / 4];
    int* parameterCopy;
    bool HasDisplaySettingsChanged(int* param_1);
};
}

// FUNCTION: 0x00869A60
bool D3DDriver::D3DGraphicsDriver::HasDisplaySettingsChanged(int* param_1)
{
    int* p = parameterCopy;
    if (*param_1 == *p && param_1[1] == p[1] && param_1[3] == p[3])
        return false;
    return true;
}
