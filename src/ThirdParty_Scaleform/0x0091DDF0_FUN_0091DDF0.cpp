struct Interface { virtual void unused(); virtual bool call(int); };
struct Object { int pad[8]; Interface* target; bool FUN_0091DDF0(int arg); };
// Returns whether the wrapped object's virtual operation succeeds.
// FUNCTION: 0x0091DDF0
bool Object::FUN_0091DDF0(int arg) {
    Interface* p = target;
    if (!p) return false;
    return p->call(arg) ? true : false;
}
