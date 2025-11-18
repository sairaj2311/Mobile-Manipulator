from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    pkg = get_package_share_directory('mm_nav2_config')
    params_file = os.path.join(pkg, 'config', 'nav2_params.yaml')
    nav2_bringup = os.path.join('nav2_bringup', 'launch', 'bringup_launch.py')

    # use nav2_bringup from system package (installed)
    return LaunchDescription([
        Node(
            package='nav2_lifecycle_manager',
            executable='lifecycle_manager',
            name='lifecycle_manager_navigation',
            output='screen',
            parameters=[{'use_sim_time': True, 'autostart': True}, params_file]
        )
    ])
