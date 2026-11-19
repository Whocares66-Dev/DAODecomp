namespace Renderer {
class MoviePlayerInternal {
public:
    bool Update(bool noWait);
    void Draw();
};

class Renderer {
public:
    int pad0[0x78 / 4];
    MoviePlayerInternal* moviePlayer78;
    void BeginRender(void* camera);
    void EndRender(void* camera);
    void RenderMovieFrame();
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
