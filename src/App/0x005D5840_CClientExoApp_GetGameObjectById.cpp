// Candidate for 0x005D5840 CClientExoApp::GetGameObjectById.

extern char DAT_00B59409;

class CGameObjectArray {
public:
    char GetGameObject(int id, unsigned int* out);
};

class CClientExoApp {
public:
    int pad0[0xcc / 4];
    CGameObjectArray* stubObject;

    unsigned int GetGameObjectById(int id);
};

// FUNCTION: 0x005D5840
unsigned int CClientExoApp::GetGameObjectById(int id)
{
    unsigned int obj = 0;
    unsigned char r = stubObject->GetGameObject(id, &obj);
    unsigned char d = r - DAT_00B59409;
    return d ? 0 : obj;
}
