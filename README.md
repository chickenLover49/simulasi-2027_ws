# FP Robocon
Simulasi terdiri atas robot TR dengan ketentuan hingga poin C.
Robot TR memiliki fitur:
  + Dapat digerakkan secara manual.
  + Memiliki node yang dapat menggerakannya menggunakan keyboard.
  + Dapat dikontrol berdasarkan mode global.

Launch program menggunakan `bringup.launch.py.`

Controller local dapat diexecute menggunakan `ros2 run tr_controller controller`

Controller global dapat diexecute menggunakan `ros2 run tr_controller global_controller`

Robot memiliki gyro sensor untuk mendapatkan sudut yang sedang dihadap oleh robot.
