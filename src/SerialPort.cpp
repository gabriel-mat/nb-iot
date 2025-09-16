#include "SerialPort.hpp"
#include <iostream>
#include <fcntl.h>
#include <unistd.h>

namespace
{
    constexpr const char *AT_EOL = "\r\n";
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
    {
        perror("Error opening serial port");
        return false;
    }

    fcntl(this->fd, F_SETFL, 0);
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
    char buffer[256];
    std::string message;

    int n = read(fd, buffer, sizeof(buffer));

    if (n <= 0)
        return "";

    message.assign(buffer, n);
    return message;
}