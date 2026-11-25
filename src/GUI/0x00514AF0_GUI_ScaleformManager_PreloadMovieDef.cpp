#include "GUI/ScaleformManager.h"
#include "GFxMovieView.h"

// FUNCTION: 0x00514AF0
void GUI::ScaleformManager::PreloadMovieDef(const ECBase::ECString& name) {
    GetMovieDef(name);
}