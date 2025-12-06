import os
from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

# generate_launch_description固定
def generate_launch_description():

    slam_params = {
        "use_sim_time": True,
        "base_frame": "base_footprint",
        "odom_frame": "odom",
        "map_frame": "map",
        "map_update_interval": 1.0
    }
    # 执行 ros2 run slam_toolbox sync_slam_toolbox_node
    slam_cmd = Node(
        package="slam_toolbox",
        executable="sync_slam_toolbox_node",
        parameters=[slam_params]
    )

    # 文件地址:wpr_simulation2/rviz/slam.rviz
    rviz_file = os.path.join(
        get_package_share_directory('wpr_simulation2'), 'rviz', 'slam.rviz')
    # 执行 ros2 run rviz2 rviz2 
    rviz_cmd = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        arguments=['-d', rviz_file]
    )

    ld = LaunchDescription()
    ld.add_action(slam_cmd)
    ld.add_action(rviz_cmd)

    return ld