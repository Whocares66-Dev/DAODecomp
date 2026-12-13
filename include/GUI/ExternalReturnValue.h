#pragma once

#include "GuiMovie.h"

namespace GUI
{
// ExternalInterface returns a value through the view. FSCommand uses a movie variable instead.
__forceinline void SetExternalReturnValue(GuiMovie *movie, const GFxValue &value)
{
    movie->GetMovieView()->SetExternalInterfaceRetVal(value);
}
} // namespace GUI
