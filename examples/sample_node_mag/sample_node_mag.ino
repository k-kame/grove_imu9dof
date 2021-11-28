/**
 * @file sample_node_magnet.ino
 * @author K. Kameyama (kentaro.kameyama@gmail.com)
 * @brief seeed grove IMU 9DOF(lcm20600+AK09918) 
 * https://wiki.seeedstudio.com/Grove-IMU_9DOF-lcm20600%2BAK09918/
 * @version 0.1
 * @date 2021-11-28
 * 
 * @copyright Copyright (c) 2021
 * 
 */
#include "AK09918.h"
#include <Wire.h>
#include <ros.h>
#include <geometry_msgs/Vector3.h>

ros::NodeHandle  nh; // instantiate the node handle

geometry_msgs::Vector3 mag_msg;       

ros::Publisher mag_info("mag_info", &mag_msg);  // instantiate publisher

int32_t x, y, z;
AK09918 ak09918;

// 処理周期
unsigned long time_past    = 0;
const int     INTERVAL     = 1000;

void setup() {
    // join I2C bus (I2Cdev library doesn't do this automatically)
    Wire.begin();

    ak09918.switchMode(AK09918_POWER_DOWN);
    ak09918.switchMode(AK09918_CONTINUOUS_100HZ);
    Serial.begin(9600);

    while (ak09918.isDataReady() != AK09918_ERR_OK);
        delay(100);

    nh.initNode();              // initialize node handle
    nh.advertise(mag_info);     // advertize node handle

    time_past = millis();
}

void loop() {
    if (ak09918.isDataReady()==AK09918_ERR_OK) {
        if (ak09918.getData(&x, &y, &z) == AK09918_ERR_OK) {
            mag_msg.x = x;
            mag_msg.y = y;
            mag_msg.z = z;
        }
    }

    if(millis() >= time_past + INTERVAL){
        // -------------------------
        // ROS publish
        mag_info.publish( &mag_msg );
        // -------------------------
        time_past = millis();
    }
    nh.spinOnce();
}
