#pragma optimize("s", on)
struct Record { int pad[6]; int object; };
struct Catch { unsigned flags; int unk4; int offset; };
struct Type { int pad[2]; int displacement[3]; int unk14; int copy; };
int __BuildCatchObjectHelper(Record*, int, Catch*, Type*);
int __AdjustPointer(int, int*);
__declspec(noreturn) void __cdecl terminate();
void __stdcall FID_conflict__CallMemberFunction1(int, int, int);
void __stdcall FID_conflict__CallMemberFunction1(int, int, int, int);
// FUNCTION: 0x008ED38A
void __BuildCatchObject(Record* record, int frame, Catch* c, Type* t) {
    int dest = (c->flags & 0x80000000) ? frame : frame + c->offset + 12;
    __try {
        switch (__BuildCatchObjectHelper(record, frame, c, t)) {
        case 1: FID_conflict__CallMemberFunction1(dest, t->copy, __AdjustPointer(record->object, t->displacement)); break;
        case 2: FID_conflict__CallMemberFunction1(dest, t->copy, __AdjustPointer(record->object, t->displacement), 1); break;
        }
    } __except(1) { terminate(); }
}

