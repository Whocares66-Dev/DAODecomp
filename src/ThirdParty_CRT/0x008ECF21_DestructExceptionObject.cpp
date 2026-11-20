#pragma optimize("s", on)
struct ExceptionRecord { unsigned code; int unk04[5]; int object; int unk1c; };
void __stdcall FID_conflict__CallMemberFunction1(int, int);
__declspec(noreturn) void __cdecl terminate();
// FUNCTION: 0x008ECF21
void __DestructExceptionObject(ExceptionRecord* record, unsigned char flag)
{
    if (record && record->code == 0xE06D7363 && record->unk1c) {
        int function = *(int*)(record->unk1c + 4);
        if (function) {
            __try { FID_conflict__CallMemberFunction1(record->object, function); }
            __except(flag != 0) { terminate(); }
        }
    }
}



