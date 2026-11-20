class GThread {
public:
    int pad0[6];
    volatile unsigned int flags;
    int unk1C;
    enum ThreadState { State0, State1, State2 };
    bool IsSuspended() const;
    ThreadState GetThreadState() const;
};
bool GThread::IsSuspended() const { int x = unk1C; unsigned r = 0; if (x > 0) ++r; return r != 0; }
// FUNCTION: 0x00418790
GThread::ThreadState GThread::GetThreadState() const {
    if (IsSuspended()) return State2;
    if (((unsigned char)flags & 1) != 0) return State1; return State0;
}

