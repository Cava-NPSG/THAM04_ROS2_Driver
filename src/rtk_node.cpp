#include "tham04_rtk/rtk_driver.h"
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/nav_sat_fix.hpp>
#include <std_msgs/msg/string.hpp>

class RtkNode : public rclcpp::Node {
public:
    RtkNode() : Node("tham04_rtk_node") {
        // Get parameters
        this->declare_parameter<std::string>("rover_port", "/dev/ttyS7");
        this->declare_parameter<std::string>("base_port", "/dev/ttyS3");
        
        std::string rover_port = this->get_parameter("rover_port").as_string();
        std::string base_port = this->get_parameter("base_port").as_string();
        
        // Initialize RTK driver
        rtk_driver_ = std::make_unique<RtkDriver>(rover_port, base_port);
        if (!rtk_driver_->initialize()) {
            RCLCPP_ERROR(this->get_logger(), "Failed to initialize RTK driver");
            return;
        }
        
        // Start RTK driver
        rtk_driver_->start();
        
        // Create publisher
        nav_sat_publisher_ = this->create_publisher<sensor_msgs::msg::NavSatFix>("/nav_sat/fix", 10);
        
        // Create timer
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&RtkNode::timerCallback, this)
        );
        
        RCLCPP_INFO(this->get_logger(), "RTK node started");
    }
    
    ~RtkNode() {
        if (rtk_driver_) {
            rtk_driver_->stop();
        }
    }
    
private:
    void timerCallback() {
        if (rtk_driver_) {
            auto fix = rtk_driver_->getNavSatFix();
            fix.header.stamp = this->now();
            fix.header.frame_id = "rtk_link";
            nav_sat_publisher_->publish(fix);
        }
    }
    
    std::unique_ptr<RtkDriver> rtk_driver_;
    rclcpp::Publisher<sensor_msgs::msg::NavSatFix>::SharedPtr nav_sat_publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<RtkNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}