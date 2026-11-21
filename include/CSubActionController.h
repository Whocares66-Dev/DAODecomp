#pragma once

class CSubActionController {
public:
    virtual ~CSubActionController();
    virtual void Initialize() = 0;
    virtual void Execute() = 0;
};
