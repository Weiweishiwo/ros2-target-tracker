from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    # 1. 启动你手写的模拟检测节点
    mock_detector = Node(
        package='target_tracker_demo',
        executable='mock_detector_node',
        output='screen',  # 把日志打印到当前终端
    )

    # 2. 启动你手写的追踪节点
    #    remappings：不用改一行 C++ 代码，就把 /cmd_vel 转接到海龟的 /turtle1/cmd_vel
    tracker = Node(
        package='target_tracker_demo',
        executable='tracker_node',
        output='screen',
        remappings=[
            ('/cmd_vel', '/turtle1/cmd_vel'),
        ],
    )

    # 3. 启动 ROS 2 自带的小海龟仿真窗口
    turtle = Node(
        package='turtlesim',
        executable='turtlesim_node',
        output='screen',
    )

    # 打包 3 个节点，一条命令同时启动！
    return LaunchDescription([
        mock_detector,
        tracker,
        turtle,
    ])