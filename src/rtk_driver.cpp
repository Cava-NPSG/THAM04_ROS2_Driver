#include "tham04_rtk/rtk_driver.h"
#include <iostream>
#include <sstream>
#include <cmath>

RtkDriver::RtkDriver(const std::string& rover_port, const std::string& base_port) 
    : running_(false) {
    // Open serial ports
    if (!rover_serial_.open(rover_port, 460800)) {
        std::cerr << "Failed to open rover serial port: " << rover_port << std::endl;
    }
    
    if (!base_serial_.open(base_port, 115200)) {
        std::cerr << "Failed to open base serial port: " << base_port << std::endl;
    }
}

RtkDriver::~RtkDriver() {
    stop();
}

bool RtkDriver::initialize() {
    // No SDK initialization needed - we'll parse NMEA directly
    std::cout << "RTK Driver initialized without SDK" << std::endl;
    return true;
}

void RtkDriver::start() {
    running_ = true;
    rover_thread_ = std::thread(&RtkDriver::roverDataThread, this);
    base_thread_ = std::thread(&RtkDriver::baseDataThread, this);
}

void RtkDriver::stop() {
    running_ = false;
    if (rover_thread_.joinable()) {
        rover_thread_.join();
    }
    if (base_thread_.joinable()) {
        base_thread_.join();
    }
    rover_serial_.close();
    base_serial_.close();
}

sensor_msgs::msg::NavSatFix RtkDriver::getNavSatFix() {
    std::lock_guard<std::mutex> lock(data_mutex_);
    return nav_sat_fix_;
}

void RtkDriver::roverDataThread() {
    const size_t buffer_size = 4096;
    uint8_t buffer[buffer_size];
    std::string nmea_buffer;
    
    while (running_) {
        int bytes_read = rover_serial_.read(buffer, buffer_size);
        if (bytes_read > 0) {
            nmea_buffer.append(reinterpret_cast<char*>(buffer), bytes_read);
            
            // Process NMEA sentences
            size_t pos;
            while ((pos = nmea_buffer.find('\n')) != std::string::npos) {
                std::string sentence = nmea_buffer.substr(0, pos);
                nmea_buffer.erase(0, pos + 1);
                
                // Check if it's a GGA sentence
                if (sentence.substr(0, 6) == "$GPGGA") {
                    std::lock_guard<std::mutex> lock(data_mutex_);
                    // Parse GGA string
                    std::istringstream iss(sentence);
                    std::string token;
                    std::vector<std::string> tokens;
                    
                    // Split by comma
                    while (std::getline(iss, token, ',')) {
                        tokens.push_back(token);
                    }
                    
                    // Check if we have enough tokens
                    if (tokens.size() < 15) {
                        continue;
                    }
                    
                    // Parse latitude
                    if (!tokens[2].empty() && !tokens[3].empty()) {
                        double lat_deg = std::stod(tokens[2].substr(0, 2));
                        double lat_min = std::stod(tokens[2].substr(2));
                        double latitude = lat_deg + lat_min / 60.0;
                        if (tokens[3] == "S") {
                            latitude = -latitude;
                        }
                        nav_sat_fix_.latitude = latitude;
                    }
                    
                    // Parse longitude
                    if (!tokens[4].empty() && !tokens[5].empty()) {
                        double lon_deg = std::stod(tokens[4].substr(0, 3));
                        double lon_min = std::stod(tokens[4].substr(3));
                        double longitude = lon_deg + lon_min / 60.0;
                        if (tokens[5] == "W") {
                            longitude = -longitude;
                        }
                        nav_sat_fix_.longitude = longitude;
                    }
                    
                    // Parse altitude
                    if (!tokens[9].empty() && !tokens[10].empty()) {
                        nav_sat_fix_.altitude = std::stod(tokens[9]);
                    }
                    
                    // Parse fix quality
                    if (!tokens[6].empty()) {
                        int fix_quality = std::stoi(tokens[6]);
                        // Map to NavSatFix status
                        switch (fix_quality) {
                            case 0: // Invalid
                                nav_sat_fix_.status.status = sensor_msgs::msg::NavSatStatus::STATUS_NO_FIX;
                                break;
                            case 1: // SPP
                                nav_sat_fix_.status.status = sensor_msgs::msg::NavSatStatus::STATUS_FIX;
                                break;
                            case 2: // DGPS
                                nav_sat_fix_.status.status = sensor_msgs::msg::NavSatStatus::STATUS_SBAS_FIX;
                                break;
                            case 4: // RTK Fixed
                                nav_sat_fix_.status.status = sensor_msgs::msg::NavSatStatus::STATUS_GBAS_FIX;
                                break;
                            case 5: // RTK Float
                                nav_sat_fix_.status.status = sensor_msgs::msg::NavSatStatus::STATUS_GBAS_FIX;
                                break;
                            default:
                                nav_sat_fix_.status.status = sensor_msgs::msg::NavSatStatus::STATUS_NO_FIX;
                                break;
                        }
                    }
                    
                    // Parse HDOP
                    if (!tokens[8].empty()) {
                        double hdop = std::stod(tokens[8]);
                        // Set covariance
                        nav_sat_fix_.position_covariance[0] = hdop * hdop;
                        nav_sat_fix_.position_covariance[4] = hdop * hdop;
                        nav_sat_fix_.position_covariance[8] = (2 * hdop) * (2 * hdop);
                        nav_sat_fix_.position_covariance_type = sensor_msgs::msg::NavSatFix::COVARIANCE_TYPE_APPROXIMATED;
                    }
                    
                    // Set service type to GNSS
                    nav_sat_fix_.status.service = sensor_msgs::msg::NavSatStatus::SERVICE_GPS;
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void RtkDriver::baseDataThread() {
    // Base station data is typically RTCM, which we don't need to parse for NavSatFix
    const size_t buffer_size = 4096;
    uint8_t buffer[buffer_size];
    
    while (running_) {
        int bytes_read = base_serial_.read(buffer, buffer_size);
        if (bytes_read > 0) {
            // Just consume the data for now
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}