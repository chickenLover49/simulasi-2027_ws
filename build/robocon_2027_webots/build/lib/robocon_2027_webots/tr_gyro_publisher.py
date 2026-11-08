import math
import time
import rclpy

from geometry_msgs.msg import Twist, TransformStamped
from controller import Robot, Gyro

class TRGyroPublisher:
    def __init__(self):
        super().__init__('tr_gyro_publisher')
        self.node = None
        self._gyro_sensor = None
        self._gyro_publisher = self.create_publisher(Twist, '/gyro', 10)
        timer_period = 0.5
        self.timer = self.create_timer(timer_period, self.timer_callback)

    def init(self, webots_node, properties):
        self._robot = getattr(webots_node, 'robot', None)
        self._node = rclpy.create_node('tr_gyro_publisher')
        self._gyro_sensor = self._robot.getDevice('gyro_sensor')
        self._gyro_sensor.enable(int(self._robot.getBasicTimeStep()))
        timestep_ms = int(self._robot.getBasicTimeStep())
        self._timestep_sec = timestep_ms / 1000.0

    def timer_callback(self):
        gyro_values = self._gyro_sensor.getValues()
        gyro_msg = Twist()
        gyro_msg.angular.x = gyro_values[0]
        gyro_msg.angular.y = gyro_values[1]
        gyro_msg.angular.z = gyro_values[2]
        self._gyro_publisher.publish(gyro_msg)

def main(args=None):
    rclpy.init(args=args)
    node = rclpy.create_node('tr_gyro_publisher')
    gyro_publisher = TRGyroPublisher()
    gyro_publisher.node = node
    gyro_publisher.robot = None
    rclpy.spin(gyro_publisher)
    gyro_publisher.destroy_node()
    rclpy.shutdown()