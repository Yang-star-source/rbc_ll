# Low Level Programming with Micro-ROS and ESP-IDF

Develop ESP32 using ESPIDF framework and micro ros in c.

## Setup Environment

For development, tools required are :
- **Ubuntu 24.04 (Jazzy)** was the OS chose in development.
- **ESP-IDF Installation Manager (EIM)** to conveniently switch between different ESP-IDF version
- **IDF v6.0.2** chose since **micro-ros** chose this version

### Activate venv and install dependencies

[microros-dep docs](https://github.com/micro-ROS/micro_ros_espidf_component/tree/rolling#dependencies)

```bash
eim select # get the source command

source "$HOME/.espressif/tools/activate_idf_v6.0.2.sh"

python -m pip install catkin_pkg colcon-common-extensions lark # Only if this haven't execute before

# Build and flash codes
idf.py build
ls /dev/ttyUSB* /dev/ttyACM*
idf.py -p <YOUR_PORT> flash

bash scripts/agent.sh
```

Open another terminal to view:
```bash
ros2 topic echo <TOPIC>
```


