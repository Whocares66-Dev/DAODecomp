#include "GuiMovie.h"
namespace GUI {
    class ScaleformManager {
    public:
        void* FindMovie(void* movieName);
    };

    class DragonAgeGUISystem {
    public:
        int pad0[0x120 / 4];
        ScaleformManager* scaleform;
        void PrintMovieHierarchy(void* movieName);
    };
}



// FUNCTION: 0x00606C70
void GUI::DragonAgeGUISystem::PrintMovieHierarchy(void* movieName)
{
    GuiMovie* movie = (GuiMovie*)scaleform->FindMovie(movieName);
    if (movie != 0) {
        movie->Invoke("MovieUtils.PrintHierarchy", 0, 0, 0);
    }
}
