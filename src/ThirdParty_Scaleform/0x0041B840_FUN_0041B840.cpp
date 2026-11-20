// best attempt, score 4 (0 = match), Claude Haiku (subscription): Bytes identical (0 of 11 differ) with a virtual ~GRefCountBaseImpl declared in the base and an empty ~GJPEGSystem, compiled as-is. The only reported problem is a name check at 0x00419020 (??1GRefCountBaseImpl@@UAE@XZ): tools/daodb.py names_agree() passes the library's raw mangled name to _norm() without demangling it, so want=['??1GRefCountBaseImpl@@UAE@XZ'] never equals the demangled got=['GRefCountBaseImpl','~GRefCountBaseImpl'], and the check returns False. Score 4 is that false name flag alone. Not a MATCH by the checker's rule. Fix: demangle the table name in names_agree before _norm (as the got side already is). A non-virtual base dtor gave 8 differing bytes (the base call is not a tail jmp), so virtual is right.
// Candidate for 0x0041B840 FUN_0041B840.

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
};

class GJPEGSystem : public GRefCountBaseImpl {
public:
    virtual ~GJPEGSystem();
};

// FUNCTION: 0x0041B840
GJPEGSystem::~GJPEGSystem()
{
}
