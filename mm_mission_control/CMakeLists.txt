cmake_minimum_required(VERSION 3.8)
project(mm_mission_control)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav2_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)

add_executable(mission_controller
  src/mission_controller.cpp
)

ament_target_dependencies(mission_controller
  rclcpp rclcpp_action
  std_msgs std_srvs
  geometry_msgs nav2_msgs nav_msgs
  tf2 tf2_ros tf2_geometry_msgs)

install(TARGETS mission_controller
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME})

ament_package()
