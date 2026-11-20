struct exception {
    virtual void vf0();
    virtual const char* what() const;
    char* message;
};

// FUNCTION: 0x008E0FB3
const char* exception::what() const
{
    char* message = this->message;
    if (message == 0)
        message = (char*)"Unknown exception";
    return message;
}
