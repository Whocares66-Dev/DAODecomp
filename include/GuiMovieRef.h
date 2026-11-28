#pragma once
// Drafted by tools/gen_headers.py for GuiMovieRef: verify and fix; every line
// is from what matched files prove. sizeof 0x4 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>
class MovieRefPtr;

class GuiMovieRef
{
  public:
    GuiMovieRef(MovieRefPtr m); // 0x00528100

    int movie; // +0x0
};
typedef char GuiMovieRef_off_movie[offsetof(GuiMovieRef, movie) == 0x0 ? 1 : -1];
typedef char GuiMovieRef_size[sizeof(GuiMovieRef) == 0x4 ? 1 : -1];
