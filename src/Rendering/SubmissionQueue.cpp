extern "C" void _ReadWriteBarrier();
#include "../../include/Renderer/SubmissionQueue.h"

#include "Renderer/SubmissionQueueProgram.h"
#include "Renderer/SubmissionQueueNULL.h"

// From src/Rendering/0x004696D0_Renderer_SubmissionQueue_AddAll.cpp
// FUNCTION: 0x004696D0
void Renderer::SubmissionQueue::AddAll(void * items)
{
    AddAllItems(items);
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
