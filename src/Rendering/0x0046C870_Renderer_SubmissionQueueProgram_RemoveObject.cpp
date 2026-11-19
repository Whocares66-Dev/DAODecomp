namespace Renderer {
class SubmissionGroup {
public:
    bool RemoveObject(void* obj);
};

class SubmissionGroupList {
public:
    int pad0;
    SubmissionGroup** first;
    SubmissionGroup** last;
};

class SubmissionQueueProgram {
public:
    int pad0[0x34 / 4];
    unsigned unk34;
    int pad1[(0x54 - 0x38) / 4];
    SubmissionGroupList* activeList;
    void RemoveObject(void* obj);
};
}

void _invalid_parameter_noinfo();

static __forceinline int SubmissionGroupCount(Renderer::SubmissionGroupList* l)
{
    return l->first == 0 ? 0 : l->last - l->first;
}

// FUNCTION: 0x0046C870
void Renderer::SubmissionQueueProgram::RemoveObject(void* obj)
{
    SubmissionQueueProgram* self = this;
    unsigned count = SubmissionGroupCount(activeList);
    SubmissionGroupList* list = activeList;
    SubmissionGroup** items = list->first;
    if (items != 0 && SubmissionGroupCount(list) != 0) {
        if (items > list->last) _invalid_parameter_noinfo();
        if (!(items < list->last)) _invalid_parameter_noinfo();
    } else {
        items = 0;
    }
    for (unsigned i = 0; i < count; ++i) {
        if (items[i]->RemoveObject(obj)) {
            --self->unk34;
            return;
        }
    }
}
