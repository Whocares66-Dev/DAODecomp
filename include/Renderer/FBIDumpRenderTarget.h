#pragma once

#include "Renderer/FrameBufferInstruction.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);



namespace Renderer {


class FBIDumpRenderTarget : public FrameBufferInstruction {
public:
    FBIDumpRenderTarget(void* target, void* path);
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    char getUnk4() const { return enabled; }
    void setUnk4(char value) { enabled = value; }
    __declspec(property(get=getUnk4, put=setUnk4)) char unk4;
    int unkC;
    std::wstring name;
};
}
