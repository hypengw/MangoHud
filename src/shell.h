#pragma once
#include <fcntl.h>
#include <cstring>
#ifdef __linux__
#include <sys/wait.h>
#include <unistd.h>
#endif
#include <string>
#include <memory>
#include <sys/stat.h>

class Shell {
private:
    int to_shell[2];
    int from_shell[2];
    bool success;
    struct stat stat_buffer;
    bool runtime = false;

#ifdef __linux__
    pid_t shell_pid;

    void setNonBlocking(int fd) {
        int flags = fcntl(fd, F_GETFL, 0);
        fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    }
#endif

    void writeCommand(std::string command);
    std::string readOutput();

public:
    Shell();
    ~Shell();
    std::string exec(std::string cmd);

};

extern std::unique_ptr<Shell> shell;
