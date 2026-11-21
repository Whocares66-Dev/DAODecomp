#include "../../include/EclipseGFxFileOpener.h"

// From src/GUI/0x005113A0_EclipseGFxFileOpener_OpenFile.cpp
// FUNCTION: 0x005113A0
void* EclipseGFxFileOpener::OpenFile(int file)
{
    return new GUI::ScaleformResourceFile(file);
}

void EclipseGFxFileOpener_EmitRTTI() { EclipseGFxFileOpener obj; }
