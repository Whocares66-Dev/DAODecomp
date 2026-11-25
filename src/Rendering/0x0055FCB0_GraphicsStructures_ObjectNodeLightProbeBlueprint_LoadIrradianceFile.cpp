#include <windows.h>
#include "WideStringStream.h"

// Resources.h still carries legacy dependency declarations; keep them local
// to that header so the verified ECString and standard library remain canonical.
#include "Resources.h"



extern int DAT_00AF046C;


namespace GraphicsStructures {
class ObjectNodeLightProbeBlueprint {
public:
    int unk0[0x160 / 4];
    float irradianceRed[16];
    float irradianceGreen[16];
    float irradianceBlue[16];
    bool LoadIrradianceFile(void* fileName);
};
}

struct ProbeTextPlacement { char* address; };
inline void* operator new(size_t, ProbeTextPlacement where) { return where.address; }
class ProbeFileText {
    __declspec(align(4)) char storage[sizeof(ECBase::ECString)];
public:
    __forceinline ProbeFileText(const char* data, unsigned size) { ProbeTextPlacement where = {storage}; new (where) ECBase::ECString(data, size); }
    ECBase::ECString& text() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    ~ProbeFileText() { text().~ECString(); }
};
// FUNCTION: 0x0055FCB0
bool GraphicsStructures::ObjectNodeLightProbeBlueprint::LoadIrradianceFile(void* fileName)
{
    Resources res = Resources::Find(fileName, DAT_00AF046C);
    if (res.resource != 0) {
        void* data = res.Data();
        int size = res.Size();
        ProbeFileText str((const char*)data, size);
        WideStringStream ss;
        ss.ResetWideStringStream(str.text());
        float* p = irradianceRed;
        int n = 16;
        do {
            ss.stream >> *p;
            ++p;
        } while (--n != 0);
        p = irradianceGreen;
        n = 16;
        do {
            ss.stream >> *p;
            ++p;
        } while (--n != 0);
        p = irradianceBlue;
        n = 16;
        do {
            ss.stream >> *p;
            ++p;
        } while (--n != 0);
        return true;
    }
    return false;
}

#include <sstream>