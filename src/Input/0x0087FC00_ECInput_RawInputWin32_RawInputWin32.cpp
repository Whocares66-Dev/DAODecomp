namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};

template<class K> class _Tree {
public:
    struct iterator {
        void* cont;
        void* node;
    };
    iterator erase(iterator first, iterator last);
};
}

namespace ECMemory {
void operator_delete(void* p);
}

namespace ECInput {

class IDirectInputDevice8 {
public:
    virtual int __stdcall QueryInterface(void* riid, void** out);
    virtual unsigned __stdcall AddRef();
    virtual unsigned __stdcall Release();
    virtual int __stdcall GetCapabilities(void* caps);
    virtual int __stdcall EnumObjects(void* callback, void* ref, unsigned flags);
    virtual int __stdcall GetProperty(void* guid, void* prop);
    virtual int __stdcall SetProperty(void* guid, void* prop);
    virtual int __stdcall Acquire();
    virtual int __stdcall Unacquire();
    virtual int __stdcall GetDeviceState(unsigned cbData, void* data);
};

class IRawInput {
public:
    virtual ~IRawInput() {}
    virtual void Poll(int arg) = 0;
    virtual void GetInputState(unsigned int* word, void* out) = 0;
    virtual bool Acquire();
};

class Map : public std::_Tree<int> {
public:
    int unk0;
    void* head;
    int size;
    int unkC;
    int unk10;
    iterator Begin() {
        iterator it;
        it.cont = this;
        it.node = *(void**)head;
        return it;
    }
    iterator End() {
        iterator it;
        it.cont = this;
        it.node = head;
        return it;
    }
    ~Map() {
        erase(Begin(), End());
        ECMemory::operator_delete(head);
        head = 0;
        size = 0;
    }
};

class RawInputWin32 : public IRawInput {
public:
    virtual ~RawInputWin32();
    virtual void Poll(int arg);
    virtual void GetInputState(unsigned int* word, void* out);
    virtual bool Acquire();
    char pad0[0x1c - 4];
    IDirectInputDevice8* unk1C;
    IDirectInputDevice8* keyboard;
    IDirectInputDevice8* mouse;
    char pad1[0x140 - 0x28];
    std::vector<void*> typedCharacters;
    std::vector<void*> windowKeyEvents;
    Map lastPressTime;
};

}

// FUNCTION: 0x0087FC00
ECInput::RawInputWin32::~RawInputWin32()
{
    if (keyboard) {
        keyboard->Unacquire();
        keyboard->Release();
    }
    if (mouse) {
        mouse->Unacquire();
        mouse->Release();
    }
    if (unk1C) {
        unk1C->Release();
    }
}
