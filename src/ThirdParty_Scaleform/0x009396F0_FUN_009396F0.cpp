struct GASString;
struct GASValue;
struct Table { void FUN_009394B0(const GASString&, const GASValue&, bool); };

static struct {
    char pad0[0x274];
    Table unk274;
    // Assigns the key and value with a flag derived from the context.
    // FUNCTION: 0x009396F0
    bool FUN_009396F0(const unsigned char* context, const GASString& key, const GASValue& value) {
        unk274.FUN_009394B0(key, value, context[4] > 6);
        return true;
    }
} instance;
bool use(const unsigned char* c, const GASString& k, const GASValue& v) { return instance.FUN_009396F0(c,k,v); }

