#ifndef RTK_DRIVER_H
#define RTK_DRIVER_H

#include "tham04_rtk/serial_port.h"
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <sensor_msgs/msg/nav_sat_fix.hpp>

class RtkDriver {
public:
    RtkDriver(const std::string& rover_port, const std::string& base_port);
    ~RtkDriver();
    
    bool initialize();
    void start();
    void stop();
    sensor_msgs::msg::NavSatFix getNavSatFix();
    
private:
    SerialPort rover_serial_;
    SerialPort base_serial_;
    std::thread rover_thread_;
    std::thread base_thread_;
    std::atomic<bool> running_;
    sensor_msgs::msg::NavSatFix nav_sat_fix_;
    std::mutex data_mutex_;
    
    void roverDataThread();
    void baseDataThread();
};

#endif // RTK_DRIVER_H