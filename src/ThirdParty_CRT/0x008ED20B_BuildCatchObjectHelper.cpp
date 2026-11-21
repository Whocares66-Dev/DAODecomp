// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <string.h>
struct HandlerType { unsigned flags; char* type; int offset; };
struct CatchableType { unsigned flags; void* type; int displacement[3]; unsigned size; void* copy; };
struct ExceptionRecord { char pad[24]; int object; };
int __cdecl _ValidateRead(const void*, int);
int __cdecl _ValidateRead(const void*);
int __cdecl __AdjustPointer(int, int*);
void __cdecl _inconsistency();
__declspec(noreturn) void __cdecl terminate();
// FUNCTION: 0x008ED20B
int __cdecl __BuildCatchObjectHelper(ExceptionRecord* record, char* frameArg, HandlerType* handler, CatchableType* type)
{
    int result = 0;
    if (!handler->type || !handler->type[8] || (!handler->offset && !(handler->flags & 0x80000000))) return 0;
    unsigned flags = handler->flags;
    char* frame = frameArg;
    if (!(flags & 0x80000000)) frame += handler->offset + 12;
    __try {
        if (flags & 8) {
            if (_ValidateRead((void*)record->object, 1) && _ValidateRead(frame, 1)) {
                *(int*)frame = record->object;
                *(int*)frame = __AdjustPointer(*(int*)frame, type->displacement);
            } else _inconsistency();
        } else if (type->flags & 1) {
            if (_ValidateRead((void*)record->object, 1) && _ValidateRead(frame, 1)) {
                memmove(frame, (void*)record->object, type->size);
                if (type->size == 4 && *(int*)frame)
                    *(int*)frame = __AdjustPointer(*(int*)frame, type->displacement);
            } else _inconsistency();
        } else if (!type->copy) {
            if (_ValidateRead((void*)record->object, 1) && _ValidateRead(frame, 1))
                memmove(frame, (void*)__AdjustPointer(record->object, type->displacement), type->size);
            else _inconsistency();
        } else {
            if (_ValidateRead((void*)record->object, 1) && _ValidateRead(frame, 1) && _ValidateRead(type->copy))
                result = (type->flags & 4) ? 2 : 1;
            else _inconsistency();
        }
    } __except(1) { terminate(); }
    return result;
}
