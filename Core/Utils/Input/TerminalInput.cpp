#include "TerminalInput.hpp"
TerminalInput::TerminalInput() : isInitialized(false), original{}
{
}

TerminalInput::~TerminalInput()
{
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
}
bool TerminalInput::Initialize()
{
    if (tcgetattr(STDIN_FILENO, &original) != 0) return isInitialized;

    termios mode = original;
    mode.c_lflag &= ~(ICANON | ECHO);
    mode.c_cc[VMIN] = 0;
    mode.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &mode) == 0) isInitialized = true;
    
    return isInitialized;
}

bool TerminalInput::ReadChar(char& ch)
{
    pollfd fd{};
    fd.fd = STDIN_FILENO;
    fd.events = POLLIN;

    if (poll(&fd, 1, 0) <= 0 || !(fd.revents & POLLIN)) return false;

    return read(STDIN_FILENO, &ch, 1) == 1;
}
