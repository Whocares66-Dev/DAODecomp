namespace std { struct wstring { int pad[7]; wstring(const wchar_t*); ~wstring(); }; }
namespace ECBase { struct ECString : std::wstring { __forceinline ECString(const wchar_t* s) : std::wstring(s) {} }; }
class Core { public: template<class T> void VectorRemoveValue(T); int pad[4]; };
namespace Renderer {
class ISubmissionOperation { public: ISubmissionOperation(void*); virtual ~ISubmissionOperation() {} virtual void Execute(void*); };
class FrameBufferStage {};
class FrameBufferEffect { public: virtual ~FrameBufferEffect() {} void BroadcastEvent(int); FrameBufferStage* FindStage(const ECBase::ECString*); };
class FrameBufferEffects : public Core { public: FrameBufferEffects(unsigned int); ~FrameBufferEffects(); unsigned int LoadAndAdd(const void*, bool); FrameBufferEffect* Find(const ECBase::ECString*); unsigned char enabled; };
class SOFBEffectStage : public ISubmissionOperation { public: SOFBEffectStage(wchar_t*, wchar_t*); virtual ~SOFBEffectStage(); virtual void Execute(void*); int pad4[2]; FrameBufferEffect* eventGroup; FrameBufferStage* eventGroup10; unsigned char enabled; };
}
// FUNCTION: 0x004716A0
Renderer::SOFBEffectStage::SOFBEffectStage(wchar_t* effect, wchar_t* stage) : ISubmissionOperation(0)
{
    eventGroup = 0;
    eventGroup10 = 0;
    enabled = false;
    FrameBufferEffects fbe(1);
    wchar_t* s = effect;
    bool found = s && stage && fbe.LoadAndAdd(&ECBase::ECString(s), true) >= 1;
    if (found) {
        FrameBufferEffect* g = fbe.Find(&ECBase::ECString(s));
        if (g) {
            FrameBufferEffect* remove = g;
            fbe.VectorRemoveValue<void*>(&remove);
            eventGroup = g;
            g->BroadcastEvent(0);
            FrameBufferStage* p = eventGroup->FindStage(&ECBase::ECString(stage));
            if (p) { eventGroup10 = p; enabled = true; }
            else { delete eventGroup; eventGroup = 0; }
        }
    }
}



