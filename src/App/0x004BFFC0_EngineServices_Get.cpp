class EngineServices {
public:
    int Get();
};
extern int g_services;
// FUNCTION: 0x004BFFC0
int EngineServices::Get()
{
    return g_services;
}
