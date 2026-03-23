#include "tham04_rtk/serial_port.h"
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <errno.h>

SerialPort::SerialPort() : fd_(-1) {
}

SerialPort::~SerialPort() {
    close();
}

bool SerialPort::open(const std::string& port, int baudrate) {
    // Open serial port
    fd_ = ::open(port.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd_ < 0) {
        std::cerr << "Failed to open serial port: " << port << std::endl;
        return false;
    }
    
    // Get current terminal settings
    struct termios tty;
    memset(&tty, 0, sizeof(tty));
    if (tcgetattr(fd_, &tty) != 0) {
        std::cerr << "Failed to get terminal attributes" << std::endl;
        close();
        return false;
    }
    
    // Set baudrate
    speed_t speed;
    switch (baudrate) {
        case 9600:
            speed = B9600;
            break;
        case 19200:
            speed = B19200;
            break;
        case 38400:
            speed = B38400;
            break;
        case 57600:
            speed = B57600;
            break;
        case 115200:
            speed = B115200;
            break;
        case 230400:
            speed = B230400;
            break;
        case 460800:
            speed = B460800;
            break;
        default:
            std::cerr << "Unsupported baudrate: " << baudrate << std::endl;
            close();
            return false;
    }
    
    cfsetospeed(&tty, speed);
    cfsetispeed(&tty, speed);
    
    // Set 8N1
    tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;
    
    // Disable hardware flow control
    tty.c_cflag &= ~CRTSCTS;
    
    // Enable receiver and set local mode
    tty.c_cflag |= CREAD | CLOCAL;
    
    // Set non-canonical mode
    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    
    // Set no software flow control
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    
    // Set output mode
    tty.c_oflag &= ~OPOST;
    
    // Set timeout
    tty.c_cc[VMIN] = 0;
    tty.c_cc[VTIME] = 10; // 1 second timeout
    
    // Apply settings
    if (tcsetattr(fd_, TCSANOW, &tty) != 0) {
        std::cerr << "Failed to set terminal attributes" << std::endl;
        close();
        return false;
    }
    
    return true;
}

void SerialPort::close() {
    if (fd_ >= 0) {
        ::close(fd_);
        fd_ = -1;
    }
}

int SerialPort::read(uint8_t* buffer, size_t size) {
    if (fd_ < 0) {
        return -1;
    }
    // 使用非阻塞读取，提高性能
    int bytes_read = ::read(fd_, buffer, size);
    if (bytes_read < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
        std::cerr << "Error reading from serial port: " << strerror(errno) << std::endl;
    }
    return bytes_read;
}

int SerialPort::write(const uint8_t* buffer, size_t size) {
    if (fd_ < 0) {
        return -1;
    }
    return ::write(fd_, buffer, size);
}

bool SerialPort::isOpen() const {
    return fd_ >= 0;
}