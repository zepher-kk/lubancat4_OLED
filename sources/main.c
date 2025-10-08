
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/time.h>
#include <errno.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <time.h>  // 用于获取时间

#include "oled_app.h"

#define Address         0x3c
#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   8  // 页模式下共8页

extern int fd;
extern const unsigned char BMP1[];
#define Address         0x3c

void show_system_info() {
    char buf[32];
    time_t now;
    struct tm *t;

    // 1. 绘制边框
    OLED_DrawLine(Address, 0, 0, SCREEN_WIDTH-1, 0);       // 顶部边框
    //OLED_DrawLine(Address, 0, SCREEN_HEIGHT-1, SCREEN_WIDTH-1, SCREEN_HEIGHT-1); // 底部边框
    //OLED_DrawLine(Address, 64, 1, 64, SCREEN_HEIGHT-2);    // 中间分隔线

    // 2. 显示标题（顶部居中）
    OLED_ShowStr(Address, 36, 0, (unsigned char*)"System Info", 1);

     OLED_ShowStr(Address, 2, 1, (unsigned char*)"Do what I want", 1);

    // 3. 左侧区域显示CPU和温度
    // CPU频率
    snprintf(buf, sizeof(buf), "CPU:%4uMHz", get_cpu_freq() / 1000);
    OLED_ShowStr(Address, 2, 2, (unsigned char*)buf, 1);
    
    // CPU温度（带℃符号）
    snprintf(buf, sizeof(buf), "Temp:%.1f", get_cpu_temp());
    OLED_ShowStr(Address, 2, 3, (unsigned char*)buf, 1);
    OLED_ShowSymbol(Address, 58, 3, 'C');  // 显示℃符号

    // 4. 右侧区域显示内存和磁盘
    // 内存占用
    snprintf(buf, sizeof(buf), "Mem:%.1f%%", get_mem_usage());
    OLED_ShowStr(Address, 2, 4, (unsigned char*)buf, 1);
    
    // 磁盘占用
    snprintf(buf, sizeof(buf), "Disk:%.0f%%", get_disk_usage());
    OLED_ShowStr(Address, 2, 5, (unsigned char*)buf, 1);

    // 5. 底部显示网络速度和时间
    // 网络速度（带箭头符号）
    snprintf(buf, sizeof(buf), "Net:%3uKB/s", get_net_speed("eth0"));
    OLED_ShowStr(Address, 2, 6, (unsigned char*)buf, 1);
    //OLED_ShowSymbol(Address, 42, 5.5, 'U');  // 显示上传箭头

    // 当前时间
    time(&now);
    t = localtime(&now);
    snprintf(buf, sizeof(buf), "%02d:%02d", t->tm_hour, t->tm_min);
    OLED_ShowStr(Address, 88, 4, (unsigned char*)buf, 2);

    char ip_buf[16] = {0};  // 存储IP地址的缓冲区（16字节足够存IPv4地址）
    
    // 读取并显示IP地址（以eth0为例，根据实际接口修改）
    if (get_ip_address("eth0", ip_buf) == 0) {
        snprintf(buf, sizeof(buf), "IP:%s", ip_buf);  // 单独格式化IP，避免覆盖
        OLED_ShowStr(Address, 2, 7, (unsigned char*)buf, 1);  // y=7（整数，在8页范围内）
    } else {
    OLED_ShowStr(Address, 2, 7, (unsigned char*)"IP:Not Found", 1);  // 失败时也显示，避免空白
    }

}

int main(int argc, char *argv[]) {
    if(argc < 2){
        printf("Wrong use !!!!\n");
        printf("Usage: %s [dev]\n", argv[0]);
        return -1;
    }
    fd = open(argv[1], O_RDWR);
    if (fd < 0){
        printf("Can't open %s \n", argv[1]);
        exit(1);
    }

    OLED_Init(fd, Address);
    usleep(1000 * 100);
    OLED_CLS(Address);

    // 循环刷新界面
    while (1) {
        OLED_CLS(Address);  // 清屏
        show_system_info(); // 显示美化后的界面
        sleep(1);           // 1秒刷新一次
    }

    close(fd);
    return 0;
}