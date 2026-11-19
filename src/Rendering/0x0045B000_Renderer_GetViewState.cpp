class Renderer {
public:
    int* GetViewState();
};
extern int g_viewState;
// FUNCTION: 0x0045B000
int* Renderer::GetViewState()
{
    return &g_viewState;
}
