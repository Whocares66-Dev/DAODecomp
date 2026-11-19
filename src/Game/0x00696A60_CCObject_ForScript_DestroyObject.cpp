namespace SmartData {
class Attribute {
public:
    int unk0;
    int Get();
};
}

class AIMaster {
public:
    void AddEventDeltaTime(int a, int b, int c, int d, int e, int f);
};

class CClientExoApp {
public:
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    int pad0;
    SmartData::Attribute attr;
    int pad1[0xAC];
    unsigned char unk2B8;
    unsigned char unk2B9;
    unsigned char unk2BA;
    unsigned char unk2BB;
    unsigned char unk2BC;
    unsigned char destroyRequested;
    void ForScript_DestroyObject(int param_1);
};

// FUNCTION: 0x00696A60
void CCObject::ForScript_DestroyObject(int param_1)
{
    if (destroyRequested == 0) {
        destroyRequested = 1;
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, param_1, attr.Get(), attr.Get(), 0xb, 0);
    }
}
