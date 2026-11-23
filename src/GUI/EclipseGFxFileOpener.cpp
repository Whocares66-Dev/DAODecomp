#include "../../include/EclipseGFxFileOpener.h"

// From src/GUI/0x005113A0_EclipseGFxFileOpener_OpenFile.cpp
// FUNCTION: 0x005113A0
GSysFile* EclipseGFxFileOpener::vfunction2(const char* file)
{
    return (GSysFile*)new GUI::ScaleformResourceFile((int)file);
}

void EclipseGFxFileOpener_EmitRTTI() { EclipseGFxFileOpener obj; }
