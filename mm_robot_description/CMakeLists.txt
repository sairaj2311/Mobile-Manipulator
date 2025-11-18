cmake_minimum_required(VERSION 3.8)
project(mm_robot_description)

find_package(ament_cmake REQUIRED)
find_package(xacro REQUIRED)
# find_package(dsr_description2 REQUIRED)

# Xacro → URDF generation (optional)
xacro_add_files(
  urdf/mobile_manipulator.urdf.xacro
  INSTALL
)

# Install URDF / meshes / xacro files
install(DIRECTORY urdf
  DESTINATION share/${PROJECT_NAME}/
)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}/
)

ament_package()