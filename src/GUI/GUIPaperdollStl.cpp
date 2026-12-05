#include "PCH/GUIPCH.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/HeadPreset.h"

// Out-of-line vector cleanup of the head preset weights and the tattoo list,
// called (not inlined) from GUIPaperdoll.cpp.
template void std::vector<GUI::HeadPreset::ModelWeight>::_Tidy();
template void std::vector<GUI::GUIPaperdoll::TattooEntry>::_Tidy();
