cmake_minimum_required(VERSION 3.8)
project(bot_examples_cpp)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(std_msgs REQUIRED)

# --- Publisher ---
add_library(simple_publisher SHARED src/simple_publisher.cpp)
target_compile_definitions(simple_publisher PRIVATE "COMPOSITION_BUILDING_DLL")
ament_target_dependencies(simple_publisher rclcpp rclcpp_components std_msgs)

rclcpp_components_register_nodes(simple_publisher "bot_examples_cpp::SimplePublisher")

# --- Subscriber ---
add_library(simple_subscriber SHARED src/simple_subscriber.cpp)
target_compile_definitions(simple_subscriber PRIVATE "COMPOSITION_BUILDING_DLL")
ament_target_dependencies(simple_subscriber rclcpp rclcpp_components std_msgs)

rclcpp_components_register_nodes(simple_subscriber "bot_examples_cpp::SimpleSubscriber")

install(TARGETS
  simple_publisher
  simple_subscriber
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
