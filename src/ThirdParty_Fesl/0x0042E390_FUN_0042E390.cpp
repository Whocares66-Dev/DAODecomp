struct Transaction { int id; char pad04[0x20]; int unk24; char pad28[0x34]; };
struct Logger;
struct LoggerVTable { void* pad[5]; void (__cdecl *log)(Logger*, int, const char*, ...); };
struct Logger { LoggerVTable* vtable; };
extern Logger* DAT_00C1D9E8;
typedef struct {
    char pad0[0x2c];
    Transaction* first;
    Transaction* last;
public:
    void FUN_00429F00(Transaction*, int);
    void FUN_0042E390(int);
} FeslContext;
// Cancels transactions associated with the deleted object.
// FUNCTION: 0x0042E390
void FeslContext::FUN_0042E390(int object)
{
    int count = last - first;
    if (count) {
        for (int i = 0; i != count; ++i) {
            Transaction* transaction = (Transaction*)((char*)first + i * 0x5c);
            if (transaction->unk24 == object) {
                DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0x100, "canceling transaction %i due to object deletion.\n", transaction->id);
                FUN_00429F00(transaction, -104);
            }
        }
    }
}

