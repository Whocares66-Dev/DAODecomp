class CCModule {};
class CClientExoApp { public: CCModule* GetModule(); };
extern CClientExoApp* g_clientExoApp;
namespace SmartData { class Attribute { public: int Get(); }; }
class VfxManager {
public:
    static VfxManager* Get();
    int Place(void* request, int a, int b, int c, int d, int e);
};
class CCArea {
public:
    int pad0;
    SmartData::Attribute attr4;
    int CreateVisual(void* request, int a, int b, int c, int d);
};

// FUNCTION: 0x0067C070
int CCArea::CreateVisual(void* request, int a, int b, int c, int d)
{
    if (!g_clientExoApp->GetModule())
        return -1;

    request = (void*)request;
    ((int*)request)[1] = ((SmartData::Attribute*)((char*)this - 0xc8))->Get();
    return VfxManager::Get()->Place(request, a, b, c, d, 0);
}


