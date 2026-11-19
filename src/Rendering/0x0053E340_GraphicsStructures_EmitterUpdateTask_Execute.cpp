namespace GraphicsStructures {

class EmitterUpdateTask {
public:
    int Execute(void* unused);
    char pad0[0x18];
    void* emitter;
};

}

typedef void (__thiscall *EmitterSlotFn)(void* self, int flag, float value);

// FUNCTION: 0x0053E340
int GraphicsStructures::EmitterUpdateTask::Execute(void* unused)
{
    void* e = this->emitter;
    void** vtable = *(void***)e;
    ((EmitterSlotFn)vtable[0x88 / 4])(e, 0, -1.0f);
    return 3;
}
