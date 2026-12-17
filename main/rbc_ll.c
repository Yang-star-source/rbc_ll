/*
	This is AI-generated hello world scripts to test the
	functionality of micro-ros with ESP-IDF framework.

	micro-ros works when the "hello world" count increased
	with command:
		
		Terminal 1 (ros2 sourced):
			ros2 run micro_ros_agent micro_ros_agent serial --dev /dev/ttyUSB0 -b 115200 -v4 
		
		Terminal 2:
			ros2 topic echo /hello_count
*/


#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <std_msgs/msg/int32.h>

#include <rmw_microxrcedds_c/config.h>
#include <rmw_microros/rmw_microros.h>
#include "esp32_serial_transport.h"     // must come after rmw_microros.h

// Stop this task if a micro-ROS setup call fails
#define CHECK(fn) do { rcl_ret_t rc = (fn); if (rc != RCL_RET_OK) {            \
    printf("micro-ROS error %d at line %d\n", (int)rc, __LINE__);               \
    vTaskDelete(NULL); } } while (0)

static size_t uart_port = UART_NUM_0;

static void micro_ros_task(void *arg)
{
    while (rmw_uros_ping_agent(1000, 1) != RMW_RET_OK) {
        vTaskDelay(pdMS_TO_TICKS(500));
    }

    // Open a session with the Agent
    rcl_allocator_t allocator = rcl_get_default_allocator();
    rclc_support_t support;
    CHECK(rclc_support_init(&support, 0, NULL, &allocator));

    // Create a node and publisher
    rcl_node_t node;
    CHECK(rclc_node_init_default(&node, "hello_node", "", &support));

    rcl_publisher_t publisher;
    CHECK(rclc_publisher_init_default(&publisher, &node,
          ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32), "hello_count"));

    // Publish once per second
    std_msgs__msg__Int32 msg = { .data = 0 };
    while (1) {
        if (rcl_publish(&publisher, &msg, NULL) != RCL_RET_OK) {
            printf("publish failed\n");
        }
        msg.data++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    // Tell micro-ROS to use our UART functions as its "wire"
#if defined(RMW_UXRCE_TRANSPORT_CUSTOM)
    rmw_uros_set_custom_transport(true, (void *)&uart_port,
        esp32_serial_open, esp32_serial_close,
        esp32_serial_write, esp32_serial_read);
#else
#error "app-colcon.meta must set -DRMW_UXRCE_TRANSPORT=custom"
#endif

    // micro-ROS needs a big stack; app_main's default stack (~3.5 KB) is too small
    xTaskCreate(micro_ros_task, "micro_ros", 16000, NULL, 5, NULL);
}
