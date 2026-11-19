// Candidate for 0x0052AEB0 Eclipse::IGraphicsInternal::RemoveEndFrameTask.

namespace Core {
class Core {
public:
    template<class T> void VectorRemoveValue(const T& value);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    int pad0[0x11C / 4];
    Core::Core unk11C;
    void RemoveEndFrameTask(void * task);
};
}

// FUNCTION: 0x0052AEB0
void Eclipse::IGraphicsInternal::RemoveEndFrameTask(void * task)
{
    unk11C.VectorRemoveValue<void*>(task);
}
