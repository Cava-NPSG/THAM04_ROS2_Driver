from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package='tham04_rtk_ros2',
            executable='rtk_node',
            name='tham04_rtk_node',
            parameters=[
                {'rover_port': '/dev/ttyS7'},
                {'base_port': '/dev/ttyS3'}
            ],
            output='screen'
        )
    ])