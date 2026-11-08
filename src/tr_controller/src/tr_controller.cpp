#include <cmath>
#include <functional>
#include <memory>

#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using std::placeholders::_1;

class tr_controller : public rclcpp::Node
{
public:
  tr_controller()
  : Node("tr_controller")
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(1),
      std::bind(&tr_controller::key_pressed, this));
  }
private:
  void key_pressed()
  {
        std::cout <<"'w' maju, 's' mundur, 'a' kiri, 'd' kanan, '.' keluar"<<std::endl;
        char c;
        system("stty raw");
        c = getchar(); 
        // terminate when "." is pressed
        system("stty cooked");
        system("clear");
        if(c == '.') {
            system("stty cooked");
            exit(0);
        }
        if(c == 'w') {
            auto message = geometry_msgs::msg::Twist();
            message.linear.x = 1.0;
            message.angular.z = 0.0;
            publisher_->publish(message);
        }
        if(c == 's') {
            auto message = geometry_msgs::msg::Twist();
            message.linear.x = -1.0;
            message.angular.z = 0.0;
            publisher_->publish(message);
        }
        if(c == 'a') {
            auto message = geometry_msgs::msg::Twist();
            message.linear.x = 0.0;
            message.angular.z = 0.2;
            publisher_->publish(message);
        }
        if(c == 'd') {
            auto message = geometry_msgs::msg::Twist();
            message.linear.x = 0.0;
            message.angular.z = -0.2;
            publisher_->publish(message);
        }
    }

  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main (int argc, char * argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<tr_controller>());
    rclcpp::shutdown();
    return 0;
}