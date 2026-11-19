class CCArea;

class CCObject {
public:
    CCArea* Area();
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ObjVector {
public:
    int* first;
    int* last;
    __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; }
    __forceinline bool empty() const { return size() == 0; }
};

class ScriptBackend {
public:
    int pad0[0x238 / 4];
    ObjVector vec238;
    CCArea* GetControlledArea();
};

// FUNCTION: 0x0062FD10
CCArea* ScriptBackend::GetControlledArea()
{
    if (!vec238.empty()) {
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        int creature = g_clientExoApp->GetCreatureById(id);
        if (creature != 0)
            return ((CCObject*)creature)->Area();
    }
    return 0;
}
