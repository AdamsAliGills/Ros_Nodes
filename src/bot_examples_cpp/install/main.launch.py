from launch import LaunchDescription
from launch_ros.actions import ComposableNodeContainer
from launch_ros.descriptions import ComposableNode


def generate_launch_description():
    # Define the nodes we want to run
    node_1 = ComposableNode(
        package="bot_examples_cpp",
        plugin="bot_examples_cpp::SimpleSubscriber",
        name="simple_publisher",
        extra_arguments=[{"use_intra_process_comms": True}],  # Enable Zero-Copy
    )

    node_2 = ComposableNode(
        package="bot_examples_cpp",
        plugin="bot_examples_cpp::SimpleSubscriber",
        name="simple_subscriber",
        extra_arguments=[{"use_intra_process_comms": True}],
    )

    # Define the Container (The process that runs the Executor)
    container = ComposableNodeContainer(
        name="my_container",
        namespace="",
        package="rclcpp_components",
        executable="component_container",  # This executable has the MultiThreadedExecutor inside!
        composable_node_descriptions=[node_1, node_2],
        output="screen",
    )

    return LaunchDescription([container])
