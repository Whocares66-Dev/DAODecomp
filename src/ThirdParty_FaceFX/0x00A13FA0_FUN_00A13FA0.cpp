namespace OC3Ent { namespace Face {
class FxRefString;
class FxName {
public:
    mutable FxRefString** entry;
    static FxRefString** NullName;
    __forceinline bool operator==(const FxName& other) const {
        if (entry)
            return *entry == *other.entry;
        entry = NullName;
        return reinterpret_cast<unsigned>(*entry) == reinterpret_cast<unsigned>(*other.entry);
    }
};
class FxFaceGraphNodeUserProperty {
public:
    int unk0;
    FxName name;
    int pad8[6];
};
class FxFaceGraphNode {
public:
    int pad0[14];
    FxFaceGraphNodeUserProperty* properties;
    int unk3C;
    unsigned propertyCount;
    unsigned FUN_00A13FA0(const FxName& name);
};

// Searches the node's user properties by name, initializing unset names.
// Class evidence: caller 0x00A14010 is FxFaceGraphNode's virtual copy method;
// it copies 0x20-byte FxFaceGraphNodeUserProperty objects via 0x00A13BD0.
// FUNCTION: 0x00A13FA0
unsigned FxFaceGraphNode::FUN_00A13FA0(const FxName& name) {
    unsigned n = propertyCount, i = 0;
    if (n <= 0u) {
    } else {
        unsigned offset = 0;
        do {
            FxFaceGraphNodeUserProperty* property =
                reinterpret_cast<FxFaceGraphNodeUserProperty*>(offset + reinterpret_cast<unsigned>(properties));
            if (property->name == name)
                return i;
            ++i;
            offset += sizeof(FxFaceGraphNodeUserProperty);
        } while (i < n);
    }
    return 0xffffffff;
}
} }
