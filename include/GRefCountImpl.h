#pragma once

class GRefCountBaseImpl;
class GRefCountImpl {
public:
    void (__thiscall* addRef)(GRefCountBaseImpl*);
    void (__fastcall* release)(GRefCountBaseImpl*, int);
};
