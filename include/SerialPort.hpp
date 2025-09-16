#ifndef SERIALPORT_HPP
#define SERIALPORT_HPP

#include <string>

constexpr int DEFAULT_FD = -1;
constexpr int DEFAULT_TIMEOUT = 1000;
constexpr int DEFAULT_BAUDRATE = 115200;

class SerialPort
{
public:
    SerialPort(const std::string &device, int baudrate = DEFAULT_BAUDRATE, int timeoutMs = DEFAULT_TIMEOUT)
        : device(device), baudrate(baudrate), timeoutMs(timeoutMs), fd(DEFAULT_FD) {};

    ~SerialPort()
    {
        closePort();
    };

    std::string getDevice() const;
    int getBaudrate() const;
    int getTimeoutMs() const;

    bool openPort();
    void closePort();

    bool isOpen() const;

    ssize_t writeData(const std::string &data);
    std::string readData();

private:
    std::string device;
    int baudrate;
    int timeoutMs;
    int fd;
};

#endif