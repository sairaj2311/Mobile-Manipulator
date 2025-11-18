# from launch import LaunchDescription
# from launch_ros.actions import Node, IncludeLaunchDescription
# from launch.launch_description_sources import PythonLaunchDescriptionSource
# from ament_index_python.packages import get_package_share_directory
# import os

# def generate_launch_description():
#     pkg_desc = get_package_share_directory('mm_robot_description')
#     pkg_nav = get_package_share_directory('nav2_bringup')
#     pkg_hospital = get_package_share_directory('aws_robomaker_hospital_world')
#     pkg_moveit = get_package_share_directory('my_doosan_pkg')

#     return LaunchDescription([
#         # Start Gazebo hospital world
#         IncludeLaunchDescription(
#             PythonLaunchDescriptionSource(
#                 os.path.join(pkg_hospital, 'launch', 'hospital.launch.py')
#             )
#         ),

#         # Publish robot description
#         Node(
#             package='robot_state_publisher',
#             executable='robot_state_publisher',
#             parameters=[{'robot_description': open(os.path.join(pkg_desc,'urdf/mobile_manipulator.urdf.xacro')).read()}]
#         ),

#         # Spawn the robot
#         Node(
#             package='gazebo_ros', executable='spawn_entity.py',
#             arguments=['-topic', 'robot_description', '-entity', 'mm_robot'],
#         ),

#         # Nav2
#         IncludeLaunchDescription(
#             PythonLaunchDescriptionSource(
#                 os.path.join(pkg_nav, 'launch', 'bringup_launch.py')
#             )
#         ),

#         # MoveIt2 for Doosan
#         IncludeLaunchDescription(
#             PythonLaunchDescriptionSource(
#                 os.path.join(pkg_moveit, 'launch', 'my_doosan_gazebo_controller.launch.py')
#             )
#         ),
#     ])


from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, ExecuteProcess
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    pkg_desc = get_package_share_directory('mm_robot_description')
    pkg_doosan = get_package_share_directory('my_doosan_pkg')
    pkg_nav2 = get_package_share_directory('mm_nav2_config')
    pkg_moveit = get_package_share_directory('mm_moveit_config')
    pkg_sensors = get_package_share_directory('mm_sensors')
    pkg_pick = get_package_share_directory('mm_pick_place_mock')

    # hospital world (if package exists) else you can launch an empty world
    try:
        pkg_world = get_package_share_directory('aws_robomaker_hospital_world')
        world_launch = IncludeLaunchDescription(
            PythonLaunchDescriptionSource(os.path.join(pkg_world, 'launch', 'hospital.launch.py'))
        )
    except:
        world_launch = ExecuteProcess(cmd=['gazebo', '--verbose', '-s', 'libgazebo_ros_factory.so'], shell=False)

    # robot_state_publisher
    rsp_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(pkg_desc, 'launch', 'robot_state_pub.launch.py'))
    )

    # spawn entity handled by robot_state_publisher + gazebo spawn (we assume robot_state_pub provides robot_description)
    # Nav2 launch
    nav2_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(pkg_nav2, 'launch', 'nav2_launch.py'))
    )

    # MoveIt2 launch
    moveit_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(pkg_moveit, 'launch', 'moveit_launch.py'))
    )

    sensors_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(pkg_sensors, 'launch', 'sensors.launch.py'))
    )

    pick_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(pkg_pick, 'launch', 'pick_place.launch.py'))
    )

    mission_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(get_package_share_directory('mm_mission_control'), 'launch', 'mission.launch.py'))
    )

    return LaunchDescription([
        world_launch,
        rsp_launch,
        sensors_launch,
        nav2_launch,
        moveit_launch,
        pick_launch,
        mission_launch
    ])

