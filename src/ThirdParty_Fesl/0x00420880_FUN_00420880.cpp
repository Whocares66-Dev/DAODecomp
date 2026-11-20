struct Log { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void log(int, const char *, ...); };
extern Log *DAT_00c1d9e8;
struct Callback { virtual void f0(); virtual void f1(); virtual void call(int, int *); };
struct FeslContext { char pad[0x33bc]; Callback *callback; };
// Logs a connection error and forwards its value to the callback.
// FUNCTION: 0x00420880
void __fastcall FUN_00420880(FeslContext *self, void *, int value)
{
    Log *logger = DAT_00c1d9e8;
    int local = value;
    logger->log(0, "conn err %d\n", value);
    self->callback->call(0, &local);
}

