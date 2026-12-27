#include <cmath>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point.hpp"
#include "geometry_msgs/msg/twist.hpp"

class TrackerNode : public rclcpp::Node
{
public:
    TrackerNode()
    : Node("tracker_node")
    {
        this->declare_parameter<double>("kp", 0.8);
        this->declare_parameter<double>("deadzone", 0.08);
        this->declare_parameter<double>("linear_speed", 0.1);
        this->declare_parameter<double>("max_angular_speed", 0.5);
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

        subscription_ = this->create_subscription<geometry_msgs::msg::Point>(
            "/target_point",
            10,
            [this](const geometry_msgs::msg::Point & msg) { this->target_callback(msg); }
        );

        RCLCPP_INFO(this->get_logger(), "Tracker node started.");
    }

private:
    void target_callback(const geometry_msgs::msg::Point & msg)
    {
        const double kp = this->get_parameter("kp").as_double();
        const double deadzone = this->get_parameter("deadzone").as_double();
        const double linear_speed = this->get_parameter("linear_speed").as_double();
        const double max_angular_speed = this->get_parameter("max_angular_speed").as_double();
        geometry_msgs::msg::Twist cmd;

        if (std::abs(msg.x) < deadzone) {
            cmd.linear.x = linear_speed * 2.0;
            cmd.angular.z = 0.0;
        } else {
            cmd.linear.x = linear_speed;
            cmd.angular.z = -kp * msg.x;
        }

        if (cmd.angular.z > max_angular_speed) {
            cmd.angular.z = max_angular_speed;
        } else if (cmd.angular.z < -max_angular_speed){
            cmd.angular.z = -max_angular_speed;
        }

        publisher_->publish(cmd);
        RCLCPP_INFO(
            this->get_logger(),
            "Target x=%.2f -> cmd_vel linear.x=%.2f, angular.z=%.2f",
            msg.x, cmd.linear.x, cmd.angular.z
        );
    }

    rclcpp::Subscription<geometry_msgs::msg::Point>::SharedPtr subscription_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TrackerNode>());
    rclcpp::shutdown();
    return 0;
}