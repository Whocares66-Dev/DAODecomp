class Stub {
public:
    bool ReturnFalse_4(void* arg);
};

class VfxManager {
public:
    bool DestroyEffectIfFinished(void* message);
    bool DetonateEmitter(void* event);
    bool HandleAnimationEvent(void* event);
};

// FUNCTION: 0x0079EAA0
bool VfxManager::HandleAnimationEvent(void* event)
{
    bool handled = false;
    switch (*(int*)event) {
    case 8:
        handled = ((Stub*)this)->ReturnFalse_4(event);
        break;
    case 0xd:
        handled = DestroyEffectIfFinished(event);
        break;
    case 0x10:
        handled = DetonateEmitter(event);
        break;
    }
    return handled;
}
