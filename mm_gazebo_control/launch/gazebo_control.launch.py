from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():

    pkg_share = get_package_share_directory('mm_gazebo_control')
    controller_config = os.path.join(pkg_share, "config", "ros2_controllers.yaml")

    # Spawn controller manager
    controller_manager = Node(
        package="controller_manager",
        executable="ros2_control_node",
        parameters=[controller_config],
        output="both"
    )

    # Load joint state broadcaster
    load_jsb = Node(
        package="controller_manager",
        executable="spawner",
        arguments=["joint_state_broadcaster"],
        output="screen"
    )

    # Load diff drive controller (TB3 base)
    load_diff_drive = Node(
        package="controller_manager",
        executable="spawner",
        arguments=["diff_drive_controller"],
        output="screen"
    )

    # Load Doosan arm controller
    load_arm_controller = Node(
        package="controller_manager",
        executable="spawner",
        arguments=["arm_controller"],
        output="screen"
    )

    return LaunchDescription([
        controller_manager,
        load_jsb,
        load_diff_drive,
        load_arm_controller
    ])
