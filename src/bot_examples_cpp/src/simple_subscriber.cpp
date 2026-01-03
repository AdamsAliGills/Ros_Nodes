#include <rclcpp/rclcpp.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <std_msgs/msg/string.hpp>

namespace bot_examples_cpp {
class SimpleSubscriber : public rclcpp::Node {
public:
  explicit SimpleSubscriber(const rclcpp::NodeOptions &options)
      : Node("simple_subscriber", options) {
    subscription_ = this->create_subscription<std_msgs::msg::String>(
        "topic", 10,
        std::bind(&SimpleSubscriber::topic_callback, this,
                  std::placeholders::_1));
  }

private:
  void topic_callback(const std_msgs::msg::String::SharedPtr msg) {
    RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
  }

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};
} // namespace bot_examples_cpp

RCLCPP_COMPONENTS_REGISTER_NODE(bot_examples_cpp::SimpleSubscriber)
