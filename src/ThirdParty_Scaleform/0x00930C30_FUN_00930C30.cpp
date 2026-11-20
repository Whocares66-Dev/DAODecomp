class EnumerateOpVisitor {
public:
    virtual ~EnumerateOpVisitor();
    void* first;
    void* second;
    EnumerateOpVisitor(void* a, void* b);
};
// FUNCTION: 0x00930C30
EnumerateOpVisitor::EnumerateOpVisitor(void* a, void* b) : first(a), second(b) {}
