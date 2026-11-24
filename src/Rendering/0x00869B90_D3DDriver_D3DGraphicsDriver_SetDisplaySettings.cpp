
struct DisplaySettings {
    int v[0x12];
};

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x12C / 4];
    DisplaySettings* parameterCopy;
    bool SetDisplaySettings(const DisplaySettings* settings);
};
}

// FUNCTION: 0x00869B90
bool D3DDriver::D3DGraphicsDriver::SetDisplaySettings(const DisplaySettings* settings)
{
    ::operator delete(parameterCopy);
    DisplaySettings* p = (DisplaySettings*)::operator new(0x48);
    parameterCopy = p;
    *p = *settings;
    return true;
}
