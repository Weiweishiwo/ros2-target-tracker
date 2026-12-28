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
        // 声明动态参数（运行中可用 ros2 param set 实时修改，无需重编译）
        this->declare_parameter<double>("kp", 0.8);                 // P 控制转向灵敏度
        this->declare_parameter<double>("deadzone", 0.08);          // 死区阈值，防止小抖动
        this->declare_parameter<double>("linear_speed", 0.1);       // 基础前进速度
        this->declare_parameter<double>("max_angular_speed", 0.5);  // 最大角速度限幅

        // 发布速度指令到 /cmd_vel（可通过 launch remappings 转接到小海龟或真小车）
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

        // 订阅目标坐标 /target_point，每收到一条消息自动调用 target_callback()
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
        // 每次回调读取最新参数；max_angular_speed 取绝对值防止误设为负数导致限幅反转
        const double kp = this->get_parameter("kp").as_double();
        const double deadzone = this->get_parameter("deadzone").as_double();
        const double linear_speed = this->get_parameter("linear_speed").as_double();
        const double max_angular_speed = std::abs(this->get_parameter("max_angular_speed").as_double());
        geometry_msgs::msg::Twist cmd;

        // 越界保护：合法水平偏移应在 [-1.0, +1.0]，异常数据主动发 0 速度急停并报警
        if (std::abs(msg.x) > 1.0) {
            cmd.linear.x = 0.0;
            cmd.angular.z = 0.0;
            publisher_->publish(cmd);
            RCLCPP_WARN(this->get_logger(), "Invalid target x=%.2f, stopping!", msg.x);
            return;
        }

        // 死区内直行加速；死区外用 P 控制（负号配合 ROS 右手定则：正=左转，负=右转）
        if (std::abs(msg.x) < deadzone) {
            cmd.linear.x = linear_speed * 2.0;
            cmd.angular.z = 0.0;
        } else {
            cmd.linear.x = linear_speed;
            cmd.angular.z = -kp * msg.x;
        }

        // 角速度限幅：把 angular.z 卡在 [-max_angular_speed, +max_angular_speed] 内
        if (cmd.angular.z > max_angular_speed) {
            cmd.angular.z = max_angular_speed;
        } else if (cmd.angular.z < -max_angular_speed) {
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