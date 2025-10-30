import rclpy
from status_interfaces.msg import SystemStatus
from rclpy.node import Node
import psutil
import platform

class SysStatusPub(Node):
    def __init__(self,node_name):
        super().__init__(node_name)
        self.my_status_publisher = self.create_publisher(
            SystemStatus,'sys_status',10
        )
        self.my_timer = self.create_timer(1.0,self.timer_callback)
        
    def timer_callback(self):
        # 每1s获取一次系统状态
        # 消息类型builtin_interfaces/msg/Time 当该接口类型依赖其他功能包的接口时，中间msg不用
        # builtin_interfaces/Time stamp   # 记录时间戳
        # string host_name                # 主机名字
        # float32 cpu_percent             # CPU使用率
        # float32 memory_percent          # 内存使用率
        # float32 memory_total            # 内存总大小
        # float32 memory_available        # 剩余内存
        # float64 net_sent                # 网络发送数据总量 MB
        # float64 net_recv                # 网络数据接受总量 1MB=8Mb
        cpu_percent = psutil.cpu_percent()
        memory_info = psutil.virtual_memory()
        net_io_counters = psutil.net_io_counters()
        
        # 把变量msg更改为SystemStatus消息类型
        msg = SystemStatus()
        msg.stamp = self.get_clock().now().to_msg()
        msg.host_name = platform.node()
        msg.cpu_percent = cpu_percent
        msg.memory_percent = memory_info.percent
        msg.memory_total = memory_info.total /1024 /1024
        msg.memory_available = memory_info.available /1024 /1024
        msg.net_sent = net_io_counters.bytes_sent /1024 /1024
        msg.net_recv = net_io_counters.bytes_recv /1024 /1024
        
        self.get_logger().info(f'发布:{str(msg)}')
        self.my_status_publisher.publish(msg)
        
def main():
    rclpy.init()
    node = SysStatusPub('sys_status_pub')
    rclpy.spin(node)
    rclpy.shutdown()