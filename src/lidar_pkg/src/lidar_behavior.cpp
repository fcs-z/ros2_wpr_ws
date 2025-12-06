#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>
#include <geometry_msgs/msg/twist.hpp>
using sensor_msgs::msg::LaserScan;
using geometry_msgs::msg::Twist;
 
class LidarBehavior: public rclcpp::Node{
public:
    LidarBehavior(const std::string &node_name):Node(node_name){
        vel_pub_ = this->create_publisher<Twist>("/cmd_vel", 10);
        lidar_sub_ = this->create_subscription<LaserScan>("/scan", 10, 
            std::bind(&LidarBehavior::lidar_behvior_callback,this,std::placeholders::_1));
    }

private:
    void lidar_behvior_callback(const LaserScan::SharedPtr msg){
        int nNum = msg->ranges.size();
        int nMid = nNum / 2;
        float fMidDist = msg->ranges[nMid];
        RCLCPP_INFO(get_logger(), "ranges[%d] = %f m", nMid, fMidDist);

        
        if(nCount_ > 0){
            nCount_--;
            return;
        }

        Twist vel_msg;
        if(fMidDist < 1.5f){
            vel_msg.angular.z = 0.3;
            nCount_ = 100;
        }else{
            vel_msg.linear.x = 0.5;
        }

        vel_pub_->publish(vel_msg);

    }
    rclcpp::Publisher<Twist>::SharedPtr vel_pub_;
    rclcpp::Subscription<LaserScan>::SharedPtr lidar_sub_;
    int nCount_ = 0;
};
 
int main(int argc, char* argv[]){
    rclcpp::init(argc, argv);
    auto lidar_behvior = std::make_shared<LidarBehavior>("lidar_behvior_node");
    rclcpp::spin(lidar_behvior);
    rclcpp::shutdown();
    return 0;
}