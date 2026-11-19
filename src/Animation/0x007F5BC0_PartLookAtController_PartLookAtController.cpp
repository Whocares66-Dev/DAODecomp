class AnimBase;

struct PartConfig {
    char pad0[0x24];
    float minSpeed;
    float maxSpeed;
};

struct Quaternion {
    float x, y, z, w;
    Quaternion(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

struct PartLookAtControllerData {
    PartConfig* settings;
    float speedMultiplier;
    float minSpeed;
    float maxSpeed;
    float speed;
    AnimBase* host;
    PartLookAtControllerData(void* s, void* o) {
        minSpeed = 0.0f;
        maxSpeed = 0.0f;
        settings = (PartConfig*)s;
        host = (AnimBase*)o;
        speed = -1.0f;
    }
};

class PartLookAtController : public PartLookAtControllerData {
public:
    virtual ~PartLookAtController();
    bool hasClips;
    float sweepLength;
    Quaternion rotation;
    float lastCentre;
    float lastUp;
    float lastDown;
    float lastTime;

    PartLookAtController(void* settings, void* owner);
    void StartClips();
};

// FUNCTION: 0x007F5BC0
PartLookAtController::PartLookAtController(void* s, void* owner)
    : PartLookAtControllerData(s, owner), hasClips(false), sweepLength(0.0f), rotation(0.0f, 0.0f, 0.0f, 1.0f)
{
    speedMultiplier = 1.0f;
    lastCentre = 0.0f;
    lastUp = 0.0f;
    lastDown = 0.0f;
    lastTime = 0.0f;
    minSpeed = settings->minSpeed;
    maxSpeed = settings->maxSpeed;
    speed = -1.0f;
    if (host) {
        StartClips();
    }
}
