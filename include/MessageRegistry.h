#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace std {
template<class T> struct allocator {};
template<class T, class A = allocator<T> > class vector {
public:
    A _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n);
    void push_back(const vector<void*>& tmp);
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(_Myfirst + i); }
};
}
class MessageHandler;
struct MessageRow { std::vector<MessageHandler*> slots; };
typedef std::vector<unsigned int> SlotRow;
class Message {
public:
    virtual void* GetKey();
    virtual Message* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message() {}
    bool flag;
};
class MessageHandler {
public:
    virtual void Slot0();
    virtual bool Handle(Message* a, Message* b);
};
class Messages { public: static bool Send(void* a, void* b); };
struct PostedEntry { void* handler; Message* target; };
class MessageRegistry {
public:
    std::vector<MessageRow> rows;
    int nextClassId;
    char pad14[4];
    PostedEntry** blocks;
    unsigned int cap, head, count;
    class Row { public: std::vector<unsigned int> slots; unsigned int* GetSlot(unsigned int index); };
    static MessageRow s_defaultRow;
    static MessageHandler* s_defaultSlot;
    MessageRegistry();
    static MessageRegistry* Get();
    void AssignClassId(int* classId);

    // Preserve calls and prevent VC8 from sharing register-clobber information.
    inline __declspec(noinline) MessageRow& GetRow(unsigned int index);

    bool HasHandler(int* a, int* b);
    MessageHandler* Find(int* a, int* b);
    bool Dispatch(Message* a, Message* b);
    void DeliverPosted();
    void Register(unsigned int* classId, unsigned int* slot, unsigned int value);
};

