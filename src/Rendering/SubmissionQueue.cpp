#include "../../include/Renderer/SubmissionQueue.h"

extern "C" void _ReadWriteBarrier();

void __cdecl _invalid_parameter_noinfo();

namespace Renderer {
class SubmissionQueueNULL {
public:
    SubmissionQueueNULL();
    int pad0[0x30 / 4];
};
}

namespace Renderer {
class SubmissionQueueProgram {
public:
    SubmissionQueueProgram();
    int pad0[0x58 / 4];
};
}

// From src/Rendering/0x004696D0_Renderer_SubmissionQueue_AddAll.cpp
// FUNCTION: 0x004696D0
void Renderer::SubmissionQueue::AddAll(void * items)
{
    void ** first = ((void ***)items)[1];
    int count;
    if (first == 0) {
        count = 0;
    } else {
        count = ((int)((char *)((void ***)items)[2] - (char *)first)) >> 2;
    }
    _ReadWriteBarrier();
    if (first != 0 && ((unsigned)(((void ***)items)[2] - first) > 0)) {
        if (first > ((void ***)items)[2]) _invalid_parameter_noinfo();
        if (first >= ((void ***)items)[2]) _invalid_parameter_noinfo();
        items = first;
    } else {
        items = 0;
    }
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        Submit(((void **)items)[i]);
    }
}

// From src/Rendering/0x0046D170_Renderer_SubmissionQueue_SubmissionQueue.cpp
// FUNCTION: 0x0046D170
Renderer::SubmissionQueue::SubmissionQueue(int type)
{
    unk4 = type;
}

// From src/Rendering/0x0046D190_Renderer_SubmissionQueue_SubmissionQueue.cpp
// FUNCTION: 0x0046D190
Renderer::SubmissionQueue::~SubmissionQueue() {}

// From src/Rendering/0x0046D1A0_Renderer_SubmissionQueue_Create.cpp
// FUNCTION: 0x0046D1A0
void * Renderer::SubmissionQueue::Create(int type)
{
    switch (type) {
    case 0:
        return new Renderer::SubmissionQueueNULL();
    case 1:
        return new Renderer::SubmissionQueueProgram();
    }
    return 0;
}
