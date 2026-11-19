// Candidate for 0x007425A0 Commands::DefaultStart. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Commands {
public:
    int DefaultStart(void* command, void* object);
};

// FUNCTION: 0x007425A0
int Commands::DefaultStart(void* command, void* object)
{
    return object != 0;
}
