# Mobile-Manipulator# Mobile Manipulator — ROS2 Humble Project

## Prerequisites
- Ubuntu 22.04
- ROS2 Humble installed
- Gazebo (comes with ROS2 desktop-full)
- colcon

## Setup
1. Clone this repo into `ros2_ws/src/`
2. Put your `my_doosan_pkg` and `turtlebot3_sim_bringup` into `src/` (or install via apt)
3. From workspace root:
    cd ros2_ws
    rosdep update
    rosdep install --from-paths src --ignore-src -r -y
    colcon build
    source install/setup.bash


## Run full simulation
1. Start bringup:
    ros2 launch mm_bringup full_sim.launch.py

    This will start Gazebo world, robot_state_publisher, sensors, Nav2, MoveIt2, pick/place mock, and mission controller.

2. To test pick/place services separately:
    ros2 service call /pick_object std_srvs/srv/Trigger
    ros2 service call /place_object std_srvs/srv/Trigger