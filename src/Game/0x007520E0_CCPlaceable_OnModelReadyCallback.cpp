class CCPlaceable;

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCPlaceable {
public:
    void OnModelReady(int failed);
    static void OnModelReadyCallback(unsigned int objectId, int failed);
};

// FUNCTION: 0x007520E0
void CCPlaceable::OnModelReadyCallback(unsigned int objectId, int failed)
{
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(objectId);
    if (p != 0) {
        p->OnModelReady(failed);
    }
}
