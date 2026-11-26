#include "Renderer/SubmissionGroup.h"
#include "Renderer/SQObject.h"

// FUNCTION: 0x0046EF40
bool Renderer::SubmissionGroup::Classify(void* node)
{
    ExclusionDirective** begin;
    ExclusionDirective** end;
    ((ECBase::ECDynArray<ExclusionDirective*>*)&unk10)->GetRange(&begin, &end);
    SQObject* item = reinterpret_cast<SQObject*>(node);
    for (ExclusionDirective** it = begin; it != end; ++it) {
        if ((*it)->f04(item) == true) {
            return false;
        }
    }
    void** stageBegin;
    void** stageEnd;
    GetRange(&stageBegin, &stageEnd);
    for (; stageBegin != stageEnd; ++stageBegin) {
        SubmissionStage* stage = reinterpret_cast<SubmissionStage*>(*stageBegin);
        if (stage->AcceptsNode(item)) {
            item->classes.push_back(stage);
            if (!reinterpret_cast<SubmissionClass*>(stage)->KeepsCopy()) {
                return true;
            }
        }
    }
    return false;
}
