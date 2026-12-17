#!/usr/bin/env bash

source /opt/ros/jazzy/setup.bash
source ~/microros_ws/install/local_setup.bash

ros2 run micro_ros_agent micro_ros_agent serial --dev /dev/ttyUSB0 -b 115200 -v4
