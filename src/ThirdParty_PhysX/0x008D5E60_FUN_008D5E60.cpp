extern void* __cdecl operator_new(unsigned int size);
struct Rep { unsigned int size; unsigned int capacity; char str[1]; };
extern Rep DAT_00C3EC58;
class FUN_008D5E60 {
public:
    Rep* rep_;
    void Init(unsigned int sz, unsigned int cap);
};

// FUNCTION: 0x008D5E60
void FUN_008D5E60::Init(unsigned int sz, unsigned int cap)
{
    if (cap) {
        unsigned int bytesNeeded = sizeof(Rep) + cap;
        unsigned int intsNeeded = (bytesNeeded + sizeof(int) - 1) / sizeof(int);
        rep_ = (Rep*)new int[intsNeeded];
        rep_->str[rep_->size = sz] = '\0';
        rep_->capacity = cap;
    } else {
        rep_ = &DAT_00C3EC58;
    }
}
