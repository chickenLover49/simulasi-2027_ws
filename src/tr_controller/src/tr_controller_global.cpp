#include <functional>
#include <memory>
#include <termios.h>
#include <unistd.h>
#include <math.h>

#include "bits/stdc++.h"
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using std::placeholders::_1;

class tr_controller : public rclcpp::Node
{
public:
    double theta = 0.0;
    double gyro_z_{0.0};
    double pi = 2*acos(0.0);
    tr_controller()
    : Node("tr_controller")
    {
      if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &original_terminal_) == 0) {
        terminal_configured_ = true;
        auto raw_terminal = original_terminal_;
        raw_terminal.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
        raw_terminal.c_cc[VMIN] = 0;
        raw_terminal.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &raw_terminal) != 0) {
          terminal_configured_ = false;
          RCLCPP_WARN(this->get_logger(), "Could not configure terminal for non-blocking keyboard input");
        }
      }

      subscription_ = this->create_subscription<geometry_msgs::msg::Twist>(
        "/gyro", 10,
        std::bind(&tr_controller::read_gyro, this, _1));
      publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
      timer_key_pressed = this->create_wall_timer(
        std::chrono::milliseconds(1),
        std::bind(&tr_controller::key_pressed, this));
    }

    ~tr_controller() override
    {
      if (terminal_configured_) {
        tcsetattr(STDIN_FILENO, TCSANOW, &original_terminal_);
      }
    }

private:
    void read_gyro(const geometry_msgs::msg::Twist & message)
    {
      gyro_z_ = message.angular.z;
      theta = theta + ((gyro_z_/32)*0.5);
      if(theta > pi) {
        theta = theta - 2*pi;
      } else if (theta < -pi) {
        theta = theta + 2*pi;
      }
    }

    void key_pressed()
    {
      if (!terminal_configured_) {
        return;
      }

      char key;
      const auto bytes_read = read(STDIN_FILENO, &key, 1);
      if (bytes_read != 1) {
        return;
      }

      if (key == '.') {
        rclcpp::shutdown();
        return;
      }

      auto message = geometry_msgs::msg::Twist();
      if (key == 'w') {
        message.linear.x = 1.0 * cos(theta);
        message.linear.y = -1.0 * sin(theta);
      } else if (key == 's') {
        message.linear.x = -1.0 * cos(theta);
        message.linear.y = 1.0 * sin(theta);
      } else if (key == 'a') {
        message.linear.x = 1.0 * sin(theta);
        message.linear.y = 1.0 * cos(theta);
      } else if (key == 'd') {
        message.linear.x = -1.0 * sin(theta);
        message.linear.y = -1.0 * cos(theta);
      } else {
        return;
      }
      publisher_->publish(message);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr subscription_;
    rclcpp::TimerBase::SharedPtr timer_key_pressed;
    termios original_terminal_{};
    bool terminal_configured_{false};
};

int main (int argc, char * argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<tr_controller>());
    rclcpp::shutdown();
    return 0;
}