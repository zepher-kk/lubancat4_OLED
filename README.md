鲁班猫4 OLED系统信息显示器
项目概述
本项目基于鲁班猫4开发板（Ubuntu系统），通过I2C接口驱动0.96寸OLED显示屏，实时显示系统状态信息，并支持开机自启动功能。
功能特性
✅ 实时显示CPU频率和温度
✅ 内存使用率监控
✅ 磁盘空间占用显示
✅ 网络速度监测
✅ IP地址显示
✅ 系统时间显示
✅ 美观的界面布局
✅ 开机自启动服务
硬件要求
所需设备
鲁班猫4开发板（Ubuntu 22.04系统）
0.96寸OLED显示屏（I2C接口，SSD1306驱动）
杜邦线若干
硬件连接
OLED引脚
鲁班猫4 I2C5接口
VCC
3.3V
GND
GND
SCL
引脚3
SDA
引脚5
软件依赖
sudo apt update
sudo apt install i2c-tools wget gcc -y
快速开始
1. 启用I2C接口
编辑设备树配置文件：
sudo vim /boot/firmware/ubuntuenv.txt
取消以下行的注释：
#dtb=amlogic/meson-g12b-lubancat4.dtb
2. 检测I2C设备
sudo i2cdetect -a 5
正常应检测到OLED设备地址：0x3c
3. 获取项目代码
git clone https://github.com/zepher-kk/lubancat4_OLED.git
cd lubancat4_OLED
4. 编译项目
make
5. 运行程序
sudo ./i2c_oled /dev/i2c-5
显示信息说明
程序将显示以下系统信息：
​​CPU信息​​：当前频率和温度
​​内存使用率​​：实时内存占用百分比
​​磁盘空间​​：根目录使用情况
​​网络速度​​：以太网接口实时速率
​​IP地址​​：eth0接口的IP地址
​​系统时间​​：当前时分显示
开机自启动设置
创建systemd服务文件
sudo vim /etc/systemd/system/oled.service
服务配置内容
[Unit]
Description=OLED System Info Display
After=network.target

[Service]
Type=simple
ExecStart=/path/to/your/oled_app
WorkingDirectory=/path/to/your/project
Restart=on-failure
User=root

[Install]
WantedBy=multi-user.target
启用服务
sudo systemctl daemon-reload
sudo systemctl enable oled.service
sudo systemctl start oled.service
项目结构
lubancat4_OLED/
├── oled_app.h          # 头文件声明
├── oled_app.c          # OLED驱动函数
├── main.c              # 主程序入口
├── Makefile            # 编译配置
└── README.md           # 项目说明
核心功能函数
系统信息获取
unsigned int get_cpu_freq();          // 获取CPU频率
float get_mem_usage();               // 获取内存使用率
float get_disk_usage();              // 获取磁盘使用率
float get_cpu_temp();                // 获取CPU温度
unsigned int get_net_speed();        // 获取网络速度
int get_ip_address();                // 获取IP地址
OLED显示控制
void OLED_Init();                    // OLED初始化
void OLED_CLS();                     // 清屏
void OLED_Fill();                    // 全屏填充
void OLED_ShowStr();                 // 显示字符串
void OLED_DrawLine();                // 绘制线条
技术原理
I2C通信协议
​​物理层​​：使用SCL（时钟线）和SDA（数据线）进行通信
​​设备地址​​：OLED设备地址为0x3C
​​数据传输​​：支持多主机多从机通信模式
显示原理
基于SSD1306驱动芯片
128×64像素分辨率
页模式显示（8页×128列）
故障排除
I2C设备未检测到
检查硬件连接是否正确
确认I2C接口已启用
检查设备树配置
显示异常
验证OLED设备地址（0x3C）
检查电源电压（3.3V）
重新编译程序
服务启动失败
检查服务文件路径是否正确
验证执行权限
查看系统日志：journalctl -u oled.service
贡献指南
欢迎提交Issue和Pull Request来改进项目！
许可证
本项目采用 CC 4.0 BY-SA 版权协议
参考资源
鲁班猫官方文档
I2C协议规范
SSD1306数据手册
更新日志
​​2025-10-08​​：项目初始版本发布
​​2025-10-15​​：完善文档和功能优化
​​注意​​：使用前请确保硬件连接正确，避免短路损坏设备。
