#include "../include/SerialPort.hpp"
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>

namespace
{
    constexpr const char *AT_EOL = "\r\n";

    speed_t getBaudrateFlag(int baudrate)
    {
        switch (baudrate)
        {
        case 9600:
            return B9600;
        case 19200:
            return B19200;
        case 38400:
            return B38400;
        case 57600:
            return B57600;
        case 115200:
            return B115200;
        case 230400:
            return B230400;
        default:
            return B115200;
        }
    }
}

std::string SerialPort::getDevice() const
{
    return this->device;
}

int SerialPort::getBaudrate() const
{
    return this->baudrate;
}

int SerialPort::getTimeoutMs() const
{
    return this->timeoutMs;
}

bool SerialPort::openPort()
{
    this->fd = open((this->device).c_str(), O_RDWR | O_NOCTTY);

    if (this->fd == -1)
        return false;

    fcntl(this->fd, F_SETFL, 0);

    struct termios opt;
    tcgetattr(fd, &opt);

    cfsetispeed(&opt, getBaudrateFlag(this->getBaudrate()));
    cfsetospeed(&opt, getBaudrateFlag(this->getBaudrate()));

    cfmakeraw(&opt);

    opt.c_cflag |= (CLOCAL | CREAD);
    opt.c_cflag &= ~PARENB;
    opt.c_cflag &= ~CSTOPB;
    opt.c_cflag &= ~CSIZE;
    opt.c_cflag |= CS8;

    opt.c_cc[VMIN] = 0;
    opt.c_cc[VTIME] = (this->getTimeoutMs() + 99) / 100;

    tcsetattr(fd, TCSANOW, &opt);

    return true;
}

void SerialPort::closePort()
{
    if (this->fd == DEFAULT_FD)
        return;

    close(this->fd);
    this->fd = DEFAULT_FD;
}

bool SerialPort::isOpen() const
{
    return (this->fd != DEFAULT_FD);
}

ssize_t SerialPort::writeData(const std::string &data)
{
    std::string message = data + AT_EOL;

    return write(fd, message.c_str(), message.size());
}

std::string SerialPort::readData()
{
    char buffer[256] = {0};
    std::string message;

    int n = read(fd, buffer, sizeof(buffer));

    if (n <= 0)
        return "";

    message.assign(buffer, n);

    return message;
}