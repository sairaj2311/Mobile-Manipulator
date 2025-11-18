from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(package='mm_mission_control', executable='mission_controller', output='screen')
    ])
