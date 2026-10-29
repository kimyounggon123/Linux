#ifndef TERMINALINPUT_H
#define TERMINALINPUT_H


#include <termios.h>
#include <unistd.h>
#include <poll.h>

#include <string>
#include <iostream>
#include <cctype>



class TerminalInput
{
    bool isInitialized;
    termios original;
public:
    TerminalInput();
    TerminalInput(const TerminalInput&) =delete;
    TerminalInput& operator=(const TerminalInput&) = delete;    
    ~TerminalInput();


    bool Initialize();

    bool ReadChar(char& ch);

};


#endif