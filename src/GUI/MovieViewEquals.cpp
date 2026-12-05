#include "PCH/GUIPCH.h"
#include "GUI/MovieViewEquals.h"
#include "GuiMovie.h"
#include "GFxMovieView.h"

// FUNCTION: 0x00511070
bool GUI::MovieViewEquals::operator()(GuiMovie *movie)
{
    return movie->GetMovieView() == view;
}
