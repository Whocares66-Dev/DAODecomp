#include "Renderer/Renderer.h"
namespace Renderer {
class MoviePlayerInternal {
public:
    bool Update(bool noWait);
    void Draw();
};


}

// FUNCTION: 0x00459B90
void Renderer::Renderer::RenderMovieFrame()
{
    if (moviePlayer78 != 0) {
        moviePlayer78->Update(false);
        BeginRender(0);
        moviePlayer78->Draw();
        EndRender(0);
    }
}
