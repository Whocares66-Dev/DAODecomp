namespace Renderer {
class SSFBEffectsEnabled {
public:
    bool IsEnabled();
};
}
extern bool g_frameEffectsEnabled;
// FUNCTION: 0x0046F670
bool Renderer::SSFBEffectsEnabled::IsEnabled()
{
    return g_frameEffectsEnabled;
}
