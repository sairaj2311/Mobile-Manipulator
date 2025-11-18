from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(package='mm_pick_place_mock', executable='pick_place_server', output='screen')
    ])
