#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

class FetchNode : public rclcpp::Node
{
public:
    FetchNode() : Node("fetch_node"), fetch_step_(STEP_WAIT)
    {
        // 初始化发布器
        navi_pub_ = this->create_publisher<std_msgs::msg::String>("/waterplus/navi_waypoint", 10);
        behavior_pub_ = this->create_publisher<std_msgs::msg::String>("/wpb_home/behavior", 10);
        
        // 初始化订阅器
        navi_result_sub_ = this->create_subscription<std_msgs::msg::String>(
            "waterplus/navi_result", 10,
            std::bind(&FetchNode::naviResultCallback, this, std::placeholders::_1));
            
        grab_result_sub_ = this->create_subscription<std_msgs::msg::String>(
            "/wpb_home/grab_result", 10,
            std::bind(&FetchNode::grabResultCallback, this, std::placeholders::_1));
        
        // 初始化定时器（替代原来的循环）
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(33),  // 约30Hz
            std::bind(&FetchNode::timerCallback, this));
            
        RCLCPP_INFO(this->get_logger(), "FetchNode initialized");
    }

private:
    void naviResultCallback(const std_msgs::msg::String::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "[NaviResultCallback] %s", msg->data.c_str());
        
        if(fetch_step_ == STEP_GOTO_KITCHEN && msg->data == "navi done")
        {
            std_msgs::msg::String behavior_msg;
            behavior_msg.data = "start grab";
            behavior_pub_->publish(behavior_msg);
            fetch_step_ = STEP_GRAB_DRINK;
            RCLCPP_INFO(this->get_logger(), "[STEP_GOTO_KITCHEN] -> [STEP_GRAB_DRINK]");
        }

        if(fetch_step_ == STEP_GOTO_GUEST && msg->data == "navi done")
        {
            fetch_step_ = STEP_DONE;
            RCLCPP_INFO(this->get_logger(), "[STEP_GOTO_GUEST] -> [STEP_DONE]");
        }
    }

    void grabResultCallback(const std_msgs::msg::String::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "[GrabResultCallback] %s", msg->data.c_str());
        
        if(fetch_step_ == STEP_GRAB_DRINK && msg->data == "grab done")
        {
            std_msgs::msg::String navi_msg;
            navi_msg.data = "guest";
            navi_pub_->publish(navi_msg);
            fetch_step_ = STEP_GOTO_GUEST;
            RCLCPP_INFO(this->get_logger(), "[STEP_GRAB_DRINK] -> [STEP_GOTO_GUEST]");
        }
    }

    void timerCallback()
    {
        if(fetch_step_ == STEP_WAIT)
        {
            std_msgs::msg::String navi_msg;
            navi_msg.data = "kitchen";
            navi_pub_->publish(navi_msg);
            fetch_step_ = STEP_GOTO_KITCHEN;
            RCLCPP_INFO(this->get_logger(), "[STEP_WAIT] -> [STEP_GOTO_KITCHEN]");
        }
    }

    // 状态定义
    enum FetchStep {
        STEP_WAIT = 0,
        STEP_GOTO_KITCHEN = 1,
        STEP_GRAB_DRINK = 2,
        STEP_GOTO_GUEST = 3,
        STEP_DONE = 4
    };
    
    // 成员变量
    int fetch_step_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr navi_pub_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr behavior_pub_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr navi_result_sub_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr grab_result_sub_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    
    // 创建节点并运行
    auto node = std::make_shared<FetchNode>();
    
    // 等待1秒让系统稳定
    rclcpp::sleep_for(std::chrono::milliseconds(1000));
    
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}