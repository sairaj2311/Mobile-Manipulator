# 

from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    # In Gazebo, sensors are typically spawned with robot description.
    # For demo: create a simple fake camera publisher or assume Gazebo camera plugin publishes topics.
    return LaunchDescription([
        Node(package='tf2_ros', executable='static_transform_publisher',
             name='tf_camera', output='screen',
             arguments=['0','0','0.5','0','0','0','base_link','camera_link'])
    ])
