// Candidate for 0x005117C0 GUI::ScaleformManager::HasMovie. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x005117C0
bool GUI::ScaleformManager::HasMovie(const ECBase::ECString& name) {
    return FindMovie(name) != 0;
}