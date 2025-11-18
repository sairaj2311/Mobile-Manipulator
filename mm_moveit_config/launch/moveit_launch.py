from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    pkg = get_package_share_directory('mm_moveit_config')
    # This is a minimal start; for full MoveIt2 setup you should generate moveit config for Doosan using moveit_setup_assistant
    return LaunchDescription([
        Node(package='moveit_ros_move_group', executable='move_group', output='screen',
             parameters=[{'use_sim_time': True}])
    ])
