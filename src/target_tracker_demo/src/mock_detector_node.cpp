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
        // 动态参数：step 控制目标左右晃动快慢；paused 控制暂停/恢复发消息
        this->declare_parameter<double>("step", 0.2);
        this->declare_parameter<bool>("paused", false);

        // 发布模拟目标坐标到 /target_point（队列长度 10）
        publisher_ = this->create_publisher<geometry_msgs::msg::Point>("/target_point", 10);

        // 定时器：每 500ms 触发一次 publish_mock_target()，模拟相机帧率
        timer_ = this->create_wall_timer(
            500ms,
            [this]() { this->publish_mock_target(); }
        );

        RCLCPP_INFO(this->get_logger(), "Mock detector node started.");
    }

private:
    void publish_mock_target()
    {
        // 每次回调实时读取参数，ros2 param set 后无需重启立刻生效
        const double step = this->get_parameter("step").as_double();
        const bool paused = this->get_parameter("paused").as_bool();

        // 暂停开关：不发消息也不推进时间 t_，直接结束本次回调
        if (paused) {
            RCLCPP_INFO(this->get_logger(), "Mock detector is paused.");
            return;
        }

        // 用 sin(t_) 生成 [-1.0, +1.0] 之间的水平偏移（负=偏左，正=偏右）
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
    double t_{0.0};  // 正弦相位，随 step 递增
};

int main(int argc, char * argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MockDetectorNode>());
    rclcpp::shutdown();
    return 0;
}