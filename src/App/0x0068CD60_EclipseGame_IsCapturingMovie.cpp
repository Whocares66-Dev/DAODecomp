class EclipseGame {
public:
    int IsCapturingMovie();

private:
    int pad0[149];
    float movieCapture254;
};

// FUNCTION: 0x0068CD60
int EclipseGame::IsCapturingMovie()
{
    if (movieCapture254 != 0.0f) {
        return 1;
    }
    return 0;
}
