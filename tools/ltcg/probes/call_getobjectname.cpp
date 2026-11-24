// LTCG probe caller: GetObjectNameByID is an FSCommand handler (its address is registered), called with opaque values.
// The entry has an 8-byte-aligned local, so the whole-program code generator aligns the stack there, as the game's
// WinMain does for everything below it; otherwise every function with such a local realigns its own frame.
class GuiMovie;
class GuiFSCommand { public: static void GetObjectNameByID(GuiMovie* movie, const char* name); };
GuiMovie* volatile g_ltcgMovie;
const char* volatile g_ltcgName;
double volatile g_ltcgD;
typedef void (*Handler)(GuiMovie*, const char*);
Handler volatile g_ltcgHandler = &GuiFSCommand::GetObjectNameByID;  // registered as an FSCommand handler
extern "C" void __cdecl ltcg_entry(void)
{
    volatile double keep = g_ltcgD;
    GuiFSCommand::GetObjectNameByID(g_ltcgMovie, g_ltcgName);
    g_ltcgD = keep;
}
