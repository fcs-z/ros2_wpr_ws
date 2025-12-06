#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>
using sensor_msgs::msg::LaserScan;

class LidarData: public rclcpp::Node{
public:
    LidarData(const std::string &node_name):Node(node_name){
        RCLCPP_INFO(this->get_logger(),"start");
        lidar_sub_ = this->create_subscription<LaserScan>("/scan",10,
            std::bind(&LidarData::lidar_data_callback,this,std::placeholders::_1));
    }

private:
    void lidar_data_callback(const LaserScan::SharedPtr msg){
        RCLCPP_INFO(this->get_logger(),"call");
        int nNum = msg->ranges.size();
        int nMid = nNum / 2;
        float fMidDist = msg->ranges[nMid];
        RCLCPP_INFO(this->get_logger(), "ranges[%d] = %f m", nMid, fMidDist);
    }
    rclcpp::Subscription<LaserScan>::SharedPtr lidar_sub_;
};

int main(int argc, char const *argv[])
{
    rclcpp::init(argc, argv);
    auto lidar_data = std::make_shared<LidarData>("lidar_data_node");
    rclcpp::spin(lidar_data);
    rclcpp::shutdown();
    return 0;
}
