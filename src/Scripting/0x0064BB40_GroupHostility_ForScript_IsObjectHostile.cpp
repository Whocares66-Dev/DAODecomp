class CGameObject;

class CClientExoApp {
public:
    CGameObject* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GroupHostility {
public:
    int IsCreatureHostile(void* first, void* second);
    void ForScript_IsObjectHostile(unsigned int a, unsigned int b);
};

// FUNCTION: 0x0064BB40
void GroupHostility::ForScript_IsObjectHostile(unsigned int a, unsigned int b)
{
    CGameObject* first = g_clientExoApp->GetCreatureById(a);
    CGameObject* second = g_clientExoApp->GetCreatureById(b);
    IsCreatureHostile(first, second);
}
