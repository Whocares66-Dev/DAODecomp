#include <windows.h>

void __cdecl _invalid_parameter_noinfo();

namespace Renderer {
struct SubmissionQueueRange {
    int pad;
    void** first;
    void** last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
};

class SubmissionQueueProgram {
public:
    int pad0[1];
    void RemoveObject(void* object);
    void Remove(void* objects);
};
}

// FUNCTION: 0x0046C900
void Renderer::SubmissionQueueProgram::Remove(void* objects)
{
    Renderer::SubmissionQueueRange* range = (Renderer::SubmissionQueueRange*)objects;
    void** first = range->first;
    unsigned count;
    if (first == 0) {
        count = 0;
    } else {
        count = (unsigned)(range->last - first);
    }
    void** base;
    if (first == 0 || range->size() == 0) {
        base = 0;
    } else {
        void** last = range->last;
        if (first > last) _invalid_parameter_noinfo();
        if (first >= range->last) _invalid_parameter_noinfo();
        base = first;
    }
    for (unsigned i = 0; i < count; ++i) {
        RemoveObject(base[i]);
    }
}
