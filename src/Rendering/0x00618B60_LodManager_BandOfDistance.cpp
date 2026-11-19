// Candidate for 0x00618B60 LodManager::BandOfDistance.

class BandQuery {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int vf64();
};

class LodObject {
public:
    char pad0[0x70];
    BandQuery bq;
};

class CClientExoApp {
public:
    LodObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class LodManager {
public:
    int pad0[0x17];      // 0x00..0x5b
    float bandData[45];  // 0x5c: three bands of 15 floats each (stride 0x3c)
    void PutInBand(float* entry, int band, LodObject* obj);
    void BandOfDistance(float* obj);
};

// FUNCTION: 0x00618B60
void LodManager::BandOfDistance(float* obj)
{
    LodObject* o = g_clientExoApp->GetObjectById(*(unsigned int*)obj);
    if (o != 0) {
        int band = 3;
        int i = 0;
        float* p = &bandData[1];
        for (; i < 3; ++i, p += 15) {
            if (!(obj[1] < p[-1])) {
                if (obj[1] < *p) {
                    band = o->bq.vf64();
                    if (band != i && band != i + 1) {
                        band = i;
                    }
                    break;
                }
            } else {
                band = i;
                break;
            }
        }
        PutInBand(obj, band, o);
    }
}
