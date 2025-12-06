#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

class WaypointNavigationNode : public rclcpp::Node
{
public:
    WaypointNavigationNode() : Node("waypoint_navigation_node"), dest_waypoint_("1"){
        // 创建发布器
        navigation_pub_ = this->create_publisher<std_msgs::msg::String>("/waterplus/navi_waypoint", 10);
        // 创建定时器，1秒后发布第一个航点
        timer_ = this->create_wall_timer(std::chrono::milliseconds(1000),
            std::bind(&WaypointNavigationNode::publishFirstWaypoint, this));

        // 创建订阅器
        result_sub_ = this->create_subscription<std_msgs::msg::String>("/waterplus/navi_result", 10,
            std::bind(&WaypointNavigationNode::resultCallback, this, std::placeholders::_1));   
    }

private:
    void publishFirstWaypoint(){
        // 只发布一次，所以取消定时器
        timer_->cancel();
        publishWaypoint();
    }

    void publishWaypoint(){
        std_msgs::msg::String waypoint_msg;
        waypoint_msg.data = dest_waypoint_;
        navigation_pub_->publish(waypoint_msg);
        RCLCPP_INFO(this->get_logger(), "Published waypoint: %s", waypoint_msg.data.c_str());
    }

    void resultCallback(const std_msgs::msg::String::SharedPtr msg){
        if(msg->data == "navi done"){
            if(dest_waypoint_ == "1"){
                RCLCPP_INFO(this->get_logger(), "Arrived Waypoint 1 !");
                dest_waypoint_ = "2";
                publishWaypoint();
                return;
            }

            if(dest_waypoint_ == "2"){
                RCLCPP_INFO(this->get_logger(), "Arrived Waypoint 2 !");
                dest_waypoint_ = "3";
                publishWaypoint();
                return;
            }

            if(dest_waypoint_ == "3"){
                RCLCPP_INFO(this->get_logger(), "Arrived Waypoint 3 !");
                // 导航完成，不需要再发布新的航点
                return;
            }
        }
    }

    // 成员变量
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr navigation_pub_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr result_sub_;
    rclcpp::TimerBase::SharedPtr timer_;
    std::string dest_waypoint_;
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<WaypointNavigationNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}