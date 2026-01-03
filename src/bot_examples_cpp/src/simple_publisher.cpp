#include <rclcpp/rclcpp.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <std_msgs/msg/string.hpp>

namespace bot_examples_cpp {
class SimplePublisher : public rclcpp::Node {
public:
  explicit SimplePublisher(const rclcpp::NodeOptions &options)
      : Node("simple_publisher", options) {
    publisher_ = this->create_publisher<std_msgs::msg::String>("topic", 10);
    timer_ = this->create_wall_timer(
        std::chrono::milliseconds(500),
        std::bind(&SimplePublisher::timer_callback, this));
  }

private:
  void timer_callback() {
    auto message = std_msgs::msg::String();
    message.data = "Hello from Component!";
    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher_->publish(message);
  }
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};
} // namespace bot_examples_cpp

RCLCPP_COMPONENTS_REGISTER_NODE(bot_examples_cpp::SimplePublisher)
