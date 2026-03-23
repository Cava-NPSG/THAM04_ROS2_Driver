#ifndef SERIAL_PORT_H
#define SERIAL_PORT_H

#include <string>

class SerialPort {
public:
    SerialPort();
    ~SerialPort();
    
    bool open(const std::string& port, int baudrate);
    void close();
    int read(uint8_t* buffer, size_t size);
    int write(const uint8_t* buffer, size_t size);
    bool isOpen() const;
    
private:
    int fd_;
};

#endif // SERIAL_PORT_H