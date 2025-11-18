cmake_minimum_required(VERSION 3.8)
project(mm_pick_place_mock)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_srvs REQUIRED)

add_executable(pick_place_server src/pick_place_service.cpp)
ament_target_dependencies(pick_place_server rclcpp std_srvs)

install(TARGETS pick_place_server
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME})

ament_package()
