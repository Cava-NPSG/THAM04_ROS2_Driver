cmake_minimum_required(VERSION 3.8)
project(tham04_rtk_ros2)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)

# Add include directories
include_directories(
  include
)

# Add source files
set(SOURCES
  src/serial_port.cpp
  src/rtk_driver.cpp
  src/rtk_node.cpp
)

# Add executable
add_executable(rtk_node ${SOURCES})

# Link libraries
target_link_libraries(rtk_node
  ${rclcpp_LIBRARIES}
  ${sensor_msgs_LIBRARIES}
  ${std_msgs_LIBRARIES}
)

ament_target_dependencies(rtk_node
  rclcpp
  sensor_msgs
  std_msgs
)

# Install executable
install(TARGETS
  rtk_node
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()