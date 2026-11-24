#include "../../include/EclipseGFxFileOpener.h"

// From src/GUI/0x005113A0_EclipseGFxFileOpener_OpenFile.cpp
// FUNCTION: 0x005113A0
GFile* EclipseGFxFileOpener::OpenFile(const char* file)
{
    return (GFile*)new GUI::ScaleformResourceFile((int)file);
}

void EclipseGFxFileOpener_EmitRTTI() { EclipseGFxFileOpener obj; }
