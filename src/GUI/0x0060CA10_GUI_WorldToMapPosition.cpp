struct Stub {
    float GetFloat_0xC();
};

struct CreatureArea {
    char pad[0x578];
    float f578;
    float f57c;
};

class CClientExoApp {
public:
    CreatureArea* GetControlledCreatureArea();
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {

// FUNCTION: 0x0060CA10
float* __stdcall WorldToMapPosition(float* out, float x, float y)
{
    CreatureArea* area = g_clientExoApp->GetControlledCreatureArea();
    float a = reinterpret_cast<Stub*>((char*)area + 0x51c)->GetFloat_0xC();
    area = g_clientExoApp->GetControlledCreatureArea();
    float b = reinterpret_cast<Stub*>((char*)area + 0x52c)->GetFloat_0xC();
    area = g_clientExoApp->GetControlledCreatureArea();
    float c = reinterpret_cast<Stub*>((char*)area + 0x53c)->GetFloat_0xC();
    area = g_clientExoApp->GetControlledCreatureArea();
    float d = reinterpret_cast<Stub*>((char*)area + 0x50c)->GetFloat_0xC();
    area = g_clientExoApp->GetControlledCreatureArea();
    float e = area->f578;
    area = g_clientExoApp->GetControlledCreatureArea();
    float t = (x - a) / (c - a);
    float* o = out;
    o[0] = t * e;
    float t2 = (y - b) / (d - b);
    o[1] = t2 * area->f57c;
    o[2] = 0.0f;
    return o;
}

}
