/**
 * @file sample_node_6axis.ino
 * @author K. Kameyama (kentaro.kameyama@gmail.com)
 * @brief seeed grove IMU 9DOF(lcm20600+AK09918) 
 * https://wiki.seeedstudio.com/Grove-IMU_9DOF-lcm20600%2BAK09918/
 * @version 0.1
 * @date 2021-11-28
 * 
 * @copyright Copyright (c) 2021
 * 
 */

#include "ICM20600.h"
#include <Wire.h>
#include <ros.h>
// #include <std_msgs/String.h>
// #include <rosserial_arduino/Adc.h>
#include <geometry_msgs/Twist.h>

ros::NodeHandle  nh; // instantiate the node handle

geometry_msgs::Twist imu_msg;       

ros::Publisher imu_6axis("imu_6axis", &imu_msg);  // instantiate publisher

ICM20600 icm20600(true);

// 処理周期
unsigned long time_past    = 0;
const int     INTERVAL     = 1000;

void setup() {
    // join I2C bus (I2Cdev library doesn't do this automatically)
    Wire.begin();

    Serial.begin(9600);
    icm20600.initialize();
    // icm20600.reset();

    nh.initNode();              // initialize node handle
    nh.advertise(imu_6axis);    // advertize node handle

    time_past = millis();
}

void loop() {
    // Serial.print("DeviceID: ");
    // Serial.println(icm20600.getDeviceID(), HEX);

    if(millis() >= time_past + INTERVAL){
    // -------------------------

    // Serial.print("x = ");
    // Serial.print(icm20600.getGyroscopeX());
    // Serial.println(" dps");
    // Serial.print("y = ");
    // Serial.print(icm20600.getGyroscopeY());
    // Serial.println(" dps");
    // Serial.print("z = ");
    // Serial.print(icm20600.getGyroscopeZ());
    // Serial.println(" dps");

    // Serial.print("x = ");
    // Serial.print(icm20600.getAccelerationX());
    // Serial.println(" mg");
    // Serial.print("y = ");
    // Serial.print(icm20600.getAccelerationY());
    // Serial.println(" mg");
    // Serial.print("z = ");
    // Serial.print(icm20600.getAccelerationZ());
    // Serial.println(" mg");
    // Serial.println("-------------------------");
    // delay(600);

        // ROS publish
        imu_msg.linear.x  = icm20600.getGyroscopeX();
        imu_msg.linear.y  = icm20600.getGyroscopeY();
        imu_msg.linear.z  = icm20600.getGyroscopeZ();
        imu_msg.angular.x = icm20600.getAccelerationX();
        imu_msg.angular.y = icm20600.getAccelerationY();
        imu_msg.angular.z = icm20600.getAccelerationZ();

        imu_6axis.publish( &imu_msg );

        // -------------------------
        time_past = millis();
    }
    nh.spinOnce();
}
