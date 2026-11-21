// Candidate for 0x00458720 Renderer::FrameBufferEffects::Shutdown.

namespace Graphics {
class Driver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C(void* p);
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C(void* p);
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(void* p);
};
Driver* __cdecl GetSubmitDriver();
}

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
template<class K, class V> class _Tree {
public:
    void _Erase(void* node);
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace Renderer {

class FBRenderTargetResource {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C(int a);
};

struct TreeNode {
    TreeNode* f0;
    TreeNode* f4;
    TreeNode* f8;
};

class FrameBufferEffects {
public:
    static FBRenderTargetResource** s_preallocatedResources;
    static void* s_fullScreenQuad;
    static void* s_fullScreenQuadVertexBuffer;
    static unsigned char s_started;
    void DeleteAll();
    static void Shutdown();
};

extern std::vector<void*>* s_pendingFBEffectRequests;
extern std::_Tree<int, int> s_sharedTargets;
extern General::SafePointer g_areaColorCurveTexture;
extern General::SafePointer g_defaultColorCurveTexture;

}

extern unsigned char g_frameEffectsEnabled;

extern void* g_mainRenderTarget;
extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects;
extern Renderer::FrameBufferEffects g_screenFrameBufferEffects;
extern Renderer::TreeNode* DAT_00C1EA84;
extern int DAT_00C1EA88;

// FUNCTION: 0x00458720
void Renderer::FrameBufferEffects::Shutdown()
{
    if (g_mainRenderTarget != 0) {
        Graphics::Driver* drv = Graphics::GetSubmitDriver();
        drv->vfD8(g_mainRenderTarget);
        g_mainRenderTarget = 0;
    }
    if (s_preallocatedResources != 0) {
        if (s_preallocatedResources[0] != 0) {
            FBRenderTargetResource* e = s_preallocatedResources[0];
            if (e != 0) {
                e->vf0C(1);
            }
        }
        ECMemory::operator_delete(s_preallocatedResources);
        s_preallocatedResources = 0;
    }
    if (s_fullScreenQuad != 0) {
        Graphics::Driver* drv = Graphics::GetSubmitDriver();
        drv->vf6C(s_fullScreenQuad);
        s_fullScreenQuad = 0;
    }
    if (s_fullScreenQuadVertexBuffer != 0) {
        Graphics::Driver* drv = Graphics::GetSubmitDriver();
        drv->vf5C(s_fullScreenQuadVertexBuffer);
        s_fullScreenQuadVertexBuffer = 0;
    }
    g_loadedFrameBufferEffects.DeleteAll();
    std::vector<void*>* p = Renderer::s_pendingFBEffectRequests;
    delete p;
    Renderer::s_sharedTargets._Erase(DAT_00C1EA84->f4);
    DAT_00C1EA84->f4 = DAT_00C1EA84;
    DAT_00C1EA88 = 0;
    DAT_00C1EA84->f0 = DAT_00C1EA84;
    DAT_00C1EA84->f8 = DAT_00C1EA84;
    g_loadedFrameBufferEffects.DeleteAll();
    g_screenFrameBufferEffects.DeleteAll();
    Renderer::g_areaColorCurveTexture.Assign(0);
    Renderer::g_defaultColorCurveTexture.Assign(0);
    s_started = 0;
    g_frameEffectsEnabled = 0;
}


