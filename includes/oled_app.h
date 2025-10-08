
#ifndef __OLED_APP_H
#define	__OLED_APP_H

#define OLED_COMMEND_ADDR 0x00
#define OLED_DATA_ADDR 0x40

static int i2c_write(int fd, unsigned char addr,unsigned char reg,unsigned char val);
void OLED_Init(int fd,unsigned char addr);
void OLED_Fill(unsigned char addr,unsigned char fill_Data); //全屏填充
void OLED_CLS(unsigned char addr);//清屏
void oled_set_Pos(unsigned char addr,unsigned char x, unsigned char y); //设置起始点坐标
void OLED_ShowStr(unsigned char addr,unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize);
void OLED_ShowCN(unsigned char addr,unsigned char x, unsigned char y, unsigned char N);
void OLED_DrawBMP(unsigned char addr,unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[]);

// 新增系统信息函数声明
unsigned int get_cpu_freq();
float get_mem_usage();
float get_disk_usage();
float get_cpu_temp();
unsigned int get_net_speed(const char *iface);

// 在oled_app.h中添加
void OLED_DrawLine(unsigned char addr, unsigned char x1, unsigned char y1, unsigned char x2, unsigned char y2);
void OLED_ShowSymbol(unsigned char addr, unsigned char x, unsigned char y, unsigned char symbol);

// 原有函数声明...
unsigned int get_net_speed(const char *iface);

// 新增IP地址函数声明
int get_ip_address(const char *iface, char *ip_buf);

#endif