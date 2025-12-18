# WPR系列机器人ROS2仿真工具

## 系统版本
- ROS2 Humble (Ubuntu 22.04)
## 使用说明
1. 获取源码
```
cd ~/ros2_wpr_ws/src/
sudo git clone https://github.com/6-robot/wpr_simulation2.git
or
sudo git clone https://gitee.com/s-robot/wpr_simulation2.git
```
2. 安装依赖项
ROS2 Humble (Ubuntu 22.04)
```
cd ~/ros2_wpr_ws/src/wpr_simulation2/scripts
./install_for_humble.sh
```
3. 编译
```
cd ~/ros2_wpr_ws
colcon build
```
4. 运行

简单场景:
```
source install/setup.bash 
ros2 launch wpr_simulation2 wpb_simple.launch.py 
```
SLAM环境地图创建:
```
source install/setup.bash 
ros2 launch wpr_simulation2 slam.launch.py 
```
```
source install/setup.bash 
ros2 run rqt_robot_steering rqt_robot_steering 

or

source install/setup.bash 
ros2 run teleop_twist_keyboard teleop_twist_keyboard 
```
```
source install/setup.bash 
ros2 run nav2_map_server map_saver_cli -f map
```
Navigation导航:
```
source install/setup.bash 
ros2 launch wpr_simulation2 navigation.launch.py 
```
