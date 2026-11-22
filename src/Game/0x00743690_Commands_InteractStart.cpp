
namespace Math {
__declspec(align(16)) class Vector4f {
public:
    float x, y, z, w;
    static float Distance2D(const Vector4f* a, const Vector4f* b);
};
}

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    CDataArrays(const CDataArrays& other);
    int GetFlag(unsigned int index);
    int GetInteger(unsigned int index);
    int GetObject(unsigned int index);
    void SetFloat(unsigned int index, float value);
    void SetVector(unsigned int index, Math::Vector4f* value);
    void SetObject(unsigned int index, int value);
};

class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual float ReturnZeroFloat();
    char pad0[0x110 - 4];
    Math::Vector4f position;   // +0x120
    void AddSubAction(int action, CDataArrays* data, int front, unsigned char c, int d);
};

class GdaTables {
public:
    static bool ComputeSyncPlacement(int table, int row, float* partnerPos, float* partnerOrient, float* outPos, float* outFacing);
};

class CCPlaceable : public CCObject {
public:
    Math::Vector4f orientation;
};

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct CCommand {
    int unk0;
    CDataArrays* data;   // +4
};

class Commands {
public:
    static int __stdcall InteractStart(CCommand* command, CCObject* volatile ownerArg);
};

// FUNCTION: 0x00743690
int __stdcall Commands::InteractStart(CCommand* command, CCObject* volatile ownerArg)
{
    CDataArrays* data = 0;
    CCObject* object = ownerArg;

    if (object == 0 || command == 0) {
        return 0;
    }
    data = command->data;
    if (data == 0) {
        return 0;
    }
    if (!data->GetFlag(1)) {
        CClientExoApp* app = g_clientExoApp;
        unsigned int id = data->GetObject(0);
        CCPlaceable* pl = app->GetPlaceableById(id);
        Math::Vector4f position, facing;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        facing.x = 0.0f;
        facing.y = 0.0f;
        facing.z = 0.0f;
        bool placed = false;
        if (pl != 0) {
            int row = data->GetInteger(0);
            placed = GdaTables::ComputeSyncPlacement(0x7b, row, &pl->position.x, &pl->orientation.x, &position.x, &facing.x);
        }
        if (placed) {
            float distance = Math::Vector4f::Distance2D(&position, &object->position);
            if ((double)distance > (double)object->ReturnZeroFloat()) {
                CDataArrays* a = new CDataArrays();
                a->SetFloat(0, 0.1f);
                a->SetFloat(1, 0.0f);
                a->SetVector(0, &position);
                object->AddSubAction(0x0e, a, 0, 0, 0);
                CDataArrays* b = new CDataArrays();
                b->SetVector(0, &facing);
                object->AddSubAction(0x2a, b, 0, 0, 0);
            }
            goto copyAction;
        }
        {
            CDataArrays* c = new CDataArrays();
            c->SetFloat(0, 0.1f);
            c->SetFloat(1, 0.0f);
            c->SetObject(0, data->GetObject(0));
            object->AddSubAction(0x0f, c, 0, 0, 0);
            CDataArrays* dd = new CDataArrays();
            dd->SetObject(0, command->data->GetObject(0));
            object->AddSubAction(0x27, dd, 0, 0, 0);
        }
    }
copyAction:
    {
        CDataArrays* e = new CDataArrays(*data);
        object->AddSubAction(0x35, e, 0, 0, 0);
    }
    return 1;
}

