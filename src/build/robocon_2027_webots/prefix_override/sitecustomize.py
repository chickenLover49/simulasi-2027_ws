import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/home/aan/simulasi-2027_ws/src/install/robocon_2027_webots'
