/*#include <cstdio>

int main(int argc, char ** argv)
{
  (void) argc;
  (void) argv;

  printf("hello world pub_battery package\n");
  return 0;
}*/
#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

using namespace std::chrono_literals;

class BatteryPublisher : public rclcpp::Node
{
public:
    BatteryPublisher() : Node("battery_publisher"), battery_(100)
    {
        publisher_ = this->create_publisher<std_msgs::msg::Int32>(
            "battery_percentage", 10);

        timer_ = this->create_wall_timer(
            5s,
            std::bind(&BatteryPublisher::publishBattery, this));

        RCLCPP_INFO(this->get_logger(), "Battery Publisher Started");
    }

private:
    void publishBattery()
    {
        auto msg = std_msgs::msg::Int32();
        msg.data = battery_;

        RCLCPP_INFO(this->get_logger(),
                    "Battery: %d%%",
                    battery_);

        publisher_->publish(msg);

        if (battery_ > 0)
        {
            battery_--;
        }
    }

    int battery_;

    rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);

    rclcpp::spin(std::make_shared<BatteryPublisher>());

    rclcpp::shutdown();
    return 0;
}
