// #include <rclcpp/rclcpp.hpp>
// #include <geometry_msgs/msg/twist.hpp>
// using geometry_msgs::msg::Twist;
// using namespace std::chrono_literals;

// class VelNode: public rclcpp::Node{
// public:
//     VelNode(const std::string &node_name):Node(node_name){
//         RCLCPP_INFO(this->get_logger(),"starts");
//         vel_pub_ = this->create_publisher<Twist>("/cmd_vel",10);
        
//         vel_msg_.linear.x = 0.5;
//         vel_msg_.linear.y = 0;
//         vel_msg_.linear.z = 0;
//         vel_msg_.angular.x = 0;
//         vel_msg_.angular.y = 0;
//         vel_msg_.angular.z = 0;

//         timer_ = this->create_wall_timer(500ms,
//                 std::bind(&VelNode::velocity_callback,this));       
//     }

// private:
//     void velocity_callback(){
//         RCLCPP_INFO(this->get_logger(),"call");
        
//         vel_pub_->publish(vel_msg_);

//     }
//     rclcpp::Publisher<Twist>::SharedPtr vel_pub_;
//     rclcpp::TimerBase::SharedPtr timer_;
//     Twist vel_msg_;
// };

// int main(int argc, char const *argv[])
// {
//     rclcpp::init(argc,argv);
//     auto vel = std::make_shared<VelNode>("vel_node");
//     rclcpp::spin(vel);
//     rclcpp::shutdown();
//     return 0;
// }


#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
using geometry_msgs::msg::Twist;
using namespace std::chrono_literals;

class VelNode: public rclcpp::Node{
public:
    VelNode(const std::string &node_name):Node(node_name){
        RCLCPP_INFO(this->get_logger(),"start");
        vel_pub_ = this->create_publisher<Twist>("/cmd_vel",10);
        
        timer_ = this->create_wall_timer(500ms,
                std::bind(&VelNode::velocity_callback,this));       
    }

private:
    void velocity_callback(){
        RCLCPP_INFO(this->get_logger(),"call");
        auto vel_msg_ = Twist();
        vel_msg_.linear.x = 0.5;
        vel_msg_.linear.y = 0;
        vel_msg_.linear.z = 0;
        vel_msg_.angular.x = 0;
        vel_msg_.angular.y = 0; 
        vel_msg_.angular.z = 0.5;
        vel_pub_->publish(vel_msg_);
    }
    rclcpp::Publisher<Twist>::SharedPtr vel_pub_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char const *argv[])
{
    rclcpp::init(argc,argv);
    auto vel = std::make_shared<VelNode>("vel_node");
    rclcpp::spin(vel);
    rclcpp::shutdown();
    return 0;
}