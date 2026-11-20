namespace log_type { typedef struct {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void Print(const char*); virtual void Printf(int, const char*, ...);
} Logger; }
typedef log_type::Logger Logger;
namespace node_type { typedef struct {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual const char* Name();
 void* next;
} Node; }
typedef node_type::Node Node;
typedef struct { int unk0; Node* init; int unk8; Node* connect; } Registrar;
extern Logger* DAT_00C1D9E8;
// Prints the registered initialization and connection services.
// FUNCTION: 0x0041F640
void __fastcall FUN_0041F640(Registrar* self) {
 Logger* log = DAT_00C1D9E8;
 log->Print("  ServiceRegistrar's Registered Services/Managers:\n");
 log->Print("\tServices Registered for Init-time:\n");
 Node* node = self->init;
 if (!node) log->Print("\t\tNONE\n");
 else do { log->Printf(0, "\t\t%s\n", node->Name()); node = (Node*)node->next; } while (node);
 log->Print("\tServices Registered for Connect-time:\n");
 node = self->connect;
 if (!node) log->Print("\t\tNONE\n");
 else do { log->Printf(0, "\t\t%s\n", node->Name()); node = (Node*)node->next; } while (node);
}



