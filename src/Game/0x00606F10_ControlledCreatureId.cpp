class CClientExoApp {
public:
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00606F10
int ControlledCreatureId()
{
    if (g_clientExoApp == 0)
        return -1;
    return g_clientExoApp->GetControlledCreatureId();
}
