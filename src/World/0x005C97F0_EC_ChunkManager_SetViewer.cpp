namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    static float DistanceSquared(const Vector4f* a, const Vector4f* b);
};
}

namespace std {
template<class T> class vector {
public:
    bool empty() const;
    void push_back(const T& v);
    int pad[4];
};
}

namespace EC {
class ChunkViewer;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    void Clear(bool all);
};
}

class CClientExoApp {
public:
    int GetGameMode();
    void SetPaused(int paused, int force);
    char pad[0xd8];
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

extern CClientExoApp* g_clientExoApp;
extern int DAT_00C33C80;

namespace EC {
class ChunkManager {
public:
    static const double s_viewerJumpDistanceSquared;
    char pad0[0x4E8];
    std::vector<void*> viewers4E8;
    std::vector<void*> field4F8;
    int f508;
    int f50C;
    bool flag510;
    char pad3[0x580 - 0x511];
    bool f580;
    bool f581;
    unsigned char f582;
    bool f583;
    bool f584;
    void SetViewer(void* viewer);
};
}

// FUNCTION: 0x005C97F0
void EC::ChunkManager::SetViewer(void* viewer)
{
    if (f581 == 0) {
        if (g_clientExoApp->GetGameMode() == 0) {
            if (!viewers4E8.empty()) {
                Math::Vector4f a;
                Math::Vector4f b;
                float* vf = (float*)viewer;
                a.x = vf[4];
                a.y = vf[5];
                a.z = vf[6];
                void* p = ((ECBase::ECDynArray<EC::ChunkViewer*>*)&viewers4E8)->At(0);
                char* pc = (char*)*(void**)p;
                float* q = (float*)(pc + 0x10);
                b.x = q[0];
                q = (float*)((char*)q + 0x10 - 0x10);
                b.y = q[1];
                b.z = q[2];
                float d = Math::Vector4f::DistanceSquared(&a, &b);
                if (900.0 < d) {
                    f583 = 0;
                    f581 = 1;
                    DAT_00C33C80 = 1;
                    f584 = 0;
                    f582 = ((Stub*)((char*)g_clientExoApp + 0xd8))->GetByte_0xC();
                    g_clientExoApp->SetPaused(1, 0);
                }
            }
        }
    }
    ((ECBase::ECDynArray<unsigned int>*)&viewers4E8)->Clear(false);
    viewers4E8.push_back(viewer);
}
