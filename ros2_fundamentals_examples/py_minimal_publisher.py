#! /usr/bin/env python3

"""

"""

import rclpy #Import the ROS2 clients library  for python 
from rclpy.node import Node #Import the Node class from the rclpy library

from std_msgs.msg import String #Import the String message from the std_msgs package

class MinimalPyPublsher(Node): #Create a class that inherits from the Node class

    def __init__(self): #Constructor of the class
        super().__init__('minimal_py_publisher') #Call the constructor of the parent class and give the node a name
        self.publisher_1 = self.create_publisher(String, '/py_example_topic', 10) #Create a publisher that publishes String messages to the topic 'topic' with a queue size of 10
        timer_period = 0.5  # seconds #Set the timer period to 0.5 seconds
        self.timer = self.create_timer(timer_period, self.timer_callback) #Create a timer that calls the timer_callback function every timer_period seconds
        self.i = 0 #Initialize a counter variable

    def timer_callback(self): #Define the timer callback function
        msg = String() #Create a new String message
        msg.data = 'Hello, world! %d' % self.i #Set the data of the message to 'Hello, world!' followed by the counter value
        self.publisher_1.publish(msg) #Publish the message
        self.get_logger().info('Publishing: "%s"' % msg.data) #Log the published message
        self.i = self.i + 1 #Increment the counter variable

def main(args=None): 
    rclpy.init(args=args) #Initialize the ROS2 client library
    minimal_py_publisher = MinimalPyPublsher() #Create an instance of the MinimalPyPublisher class
    rclpy.spin(minimal_py_publisher) #Keep the node running and processing callbacks
    minimal_py_publisher.destroy_node() #Destroy the node when done
    rclpy.shutdown() #Shutdown the ROS2 client library

if __name__ == '__main__': #If this script is run directly
    main() #Call the main function