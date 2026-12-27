#include <chrono>
#include <cmath>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point.hpp"

using namespace std::chrono_literals;

class MockDetectorNode : public rclcpp::Node
{
public:
    MockDetectorNode()
    : Node("mock_detector_node")
    {
        this->declare_parameter<double>("step", 0.2);
        publisher_ = this->create_publisher<geometry_msgs::msg::Point>("/target_point", 10);

        timer_ = this->create_wall_timer(
            500ms,
            [this]() { this->publish_mock_target(); }
        );

        RCLCPP_INFO(this->get_logger(), "Mock detector node started.");
    }

private:
    void publish_mock_target()
    {
        const double step = this->get_parameter("step").as_double();
        geometry_msgs::msg::Point msg;
        msg.x = std::sin(t_);
        msg.y = 0.0;
        msg.z = 0.0;

        publisher_->publish(msg);
        RCLCPP_INFO(this->get_logger(), "Publishing target offset: x=%.2f, y=%.2f", msg.x, msg.y);

        t_ += step;
    }

    rclcpp::Publisher<geometry_msgs::msg::Point>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    double t_{0.0};
};

int main(int argc, char * argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MockDetectorNode>());
    rclcpp::shutdown();
    return 0;
}