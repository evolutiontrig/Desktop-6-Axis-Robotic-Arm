///////////////////////////////////////////////////////////////////////////
// 测试库：SimpleFOC 2.3.0  
// 硬件版本：V1.01
// 软件版本: V1.00

// 供电电压为 12V
// 程序主要为用一个ESP32对电机驱动板发送旋转角度  所以需要两个esp32 ，如果只用串口进行控制 通过串口 T+角度值 来进行控制
// 1. 需要将获取MAC的条件编译打开，编译获取当前MAC的程序 分别下载到发送端与电机驱动板的ESP32中，分别记录串口打印MAC地址  
// 2. 将发送端打印出来的MAC替换 电机驱动板需要下载程序MAC地址，编译下载
// 3. 发送端编译下载发送端程序，修改myData1.c值 就可以远程控制


//电机驱动板需要下载程序
#if 1  

#include <SimpleFOC.h>
#include <Arduino.h>
#include "Freenove_WS2812_Lib_for_ESP32.h"
//无线通讯
#include <esp_now.h>
#include <WiFi.h>
#include "esp_wifi.h"


//ws2812相关配置
#define LEDS_COUNT 8 // 彩灯数目
#define LEDS_PIN 2   // ESP32控制ws2812的引脚
#define CHANNEL 0    // 控制通道，最多8路
//485相关配置
#define RS485_DE_Pin  4    //

// 发送端设备的 MAC 地址  30:C6:F7:31:15:B0
uint8_t SendAddress[] = {0x30, 0xC6, 0xF7, 0x31, 0x15, 0xB0}; // 这里替换你发送端设备的 MAC 地址为广播地址



/*FOC相关*************************************************************/
MagneticSensorI2C sensor = MagneticSensorI2C(AS5600_I2C); //磁编码器实例化
TwoWire I2Cone = TwoWire(0);
// 电机参数
BLDCMotor motor = BLDCMotor(7); // 根据选用电机的极对数，修改此处BLDCMotor()的值
BLDCDriver3PWM driver = BLDCDriver3PWM(32, 33, 25, 23);
// 命令设置
// 在串口窗口中输入：T+位置，就可以使得两个电机闭环转动
// 比如让两个电机都转动180°，则输入其弧度制：T3.14
float target_velocity = 0;
// commander通信实例
Commander command = Commander(Serial);

void doTarget(char *cmd) { command.scalar(&target_velocity, cmd); }
void doMotor(char *cmd) { command.motor(&motor, cmd); } // 串口控制指令：电机

/********************************************************************/

/* WIFI相关 创建一个结构体接收数据**********************************************/

typedef struct struct_message {
    char a[32];
  int b;
    float c;
    bool d;
} struct_message; 
struct_message myData;

// 发送数据回调函数
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}
// 创建一个回调函数，当 ESP32 通过 ESP-NOW 接收到数据时将被调用
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  // Serial.print("Bytes received: ");
  // Serial.println(len);
  // Serial.print("Char: ");
  // Serial.println(myData.a);
  // Serial.print("Int: ");
  // Serial.println(myData.b);
  Serial.print("Float: ");
  target_velocity = myData.c ;

  Serial.println(target_velocity); 
  Serial.println();
  // 向发送方发送角度与温度消息
  esp_err_t result6 = esp_now_send(SendAddress, (uint8_t *) &myData,sizeof(myData));
  delay(100);

}
/********************************************************************/

/*WS2812相关**************************************************************/
Freenove_ESP32_WS2812 strip = Freenove_ESP32_WS2812(LEDS_COUNT, LEDS_PIN, CHANNEL, TYPE_GRB); // 申请一个彩灯控制对象
uint8_t  m_color[5][3] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 255}, {0, 0, 0}}; // 彩灯颜色数组

// 彩虹色
void WS2812_show()
{

  for (int j = 0; j < 255; j += 2)
  {
    for (int i = 0; i < LEDS_COUNT; i++)
    {
      strip.setLedColorData(i, strip.Wheel((i * 256 / LEDS_COUNT + j) & 255)); // 设置彩灯颜色数据
    }
    strip.show(); // 显示颜色
    delay(5);
  }
}

void WS2812_1_show()
{
  for (int j = 0; j < 5; j++)
  {
    for (int i = 0; i < LEDS_COUNT; i++)
    {
      strip.setLedColorData(i, m_color[j][0], m_color[j][1], m_color[j][2]); // 指定彩灯显示的颜色
      strip.show();                                                          // 显示彩灯，不调用时彩灯不显示
      delay(5);
    }
  }
}
/********************************************************************/

/*计算温度相关 *********************************************************/
//B3590 10K NTC 相关配置
const float voltagePower=3.3;
const double Rs=10;//采样电阻为10千欧 常温对应的阻值，注意单位是千欧
const int B=3590;
const double T_V = 273.15+25.0;//常温值
double TIME ; /*计算完成结果温度**/
#define  TIME_MAX  80 /*温度上限***/

// 在进行 ADC2 读取之前禁用 Wi-Fi
void disable_wifi() {esp_wifi_stop();}
// 完成 ADC2 读取后重新启用 Wi-Fi
void enable_wifi() {esp_wifi_start();}
//计算温度函数
void words_display()
{
  //获得ADC的原始值
  double digitalValue=analogRead(A14);
  double voltageValue=(digitalValue/4095)*voltagePower;//将模拟量换算转换为电压值
  Serial.println(voltageValue);

  //通过分压比获得热敏电阻的阻值

  double Rt=(voltageValue*Rs)/(voltagePower-voltageValue);
  //Serial.println(Rt);

  //换算得到温度值
  TIME=(((T_V*B)/(B+T_V*log(Rt/Rs)))-273.15);//摄氏度
  // const double F=(C*1.8)+32;//华氏度
  Serial.printf("TP2 %.1f\r\n",TIME);

  vTaskDelay(200);    //任务延时调度
  

}
/********************************************************************/



/*温度测量与WS2812控制****/
void task1(void *pvParameters)
{
//任务初始化程序
   while(1)
   {
   //任务的循环任务
   

     // 禁用 Wi-Fi
    disable_wifi();

    words_display();

    // 重新启用 Wi-Fi
    enable_wifi();

    if (TIME > TIME_MAX)
    {
      strip.setLedColorData(0, 255,0, 0); // 指定彩灯显示的红颜色
      strip.show();
    }
    else
    {
      
      WS2812_show();

    }

    vTaskDelay(20);    //任务延时调度
   }
   vTaskDelete(NULL);  //删除自身函数
}

/*WIFI控制****/
void wifi_task(void *pvParameters)
{
//任务初始化程序
   while(1)
   {
 

    

    vTaskDelay(20);    //任务延时调度
   }
   vTaskDelete(NULL);  //删除自身函数
}


void setup()
{


  // 创建ws2812任务
  xTaskCreate(task1, 		//任务函数
	            "task1",    //任务名字
	            4096,       //任务堆栈大小
		        NULL,		//传递给任务函数的参数
	            5,          //任务优先级
	            NULL);      //任务句柄
  // 创建任务
  /*xTaskCreate(wifi_task, 		//任务函数
	            "wifi_task",    //任务名字
	            4096,       //任务堆栈大小
		        NULL,		//传递给任务函数的参数
	            6,          //任务优先级
	            NULL);      //任务句柄


  // pinMode(RS485_DE_Pin, OUTPUT); // 将 LED 引脚设为输出模式

  ****WiFi相关初始化****************************************************************
  WiFi.mode(WIFI_STA);// 将设备设置为 Wi-Fi Station
  // 初始化 ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  //注册发送回调函数
  esp_now_register_send_cb(OnDataSent);
  // 注册通信频道
  // esp_now_peer_info_t peerInfo;
  // memcpy(peerInfo.peer_addr, SendAddress, 6);
  // peerInfo.channel = 0;  
  // peerInfo.encrypt = false; 
  // if (esp_now_add_peer(&peerInfo) != ESP_OK){return;}
  //注册接收回调函数
  esp_now_register_recv_cb(OnDataRecv);*/

  pinMode(22, OUTPUT );   // 开启引脚输出模式（有个别引脚不可以设置输出模式，在文章后面会提到）
  digitalWrite(22,HIGH);

  /*****WS2812相关初始化*****************************************************************/
  strip.begin();           // 初始化彩灯控制引脚
  strip.setBrightness(10); // 设置彩灯亮度

  /*****FOC相关初始化*****************************************************************/
  I2Cone.begin((static_cast<int>(19)), (static_cast<int>(18)), (static_cast<uint32_t>(400000)));
  sensor.init(&I2Cone);
  // 连接motor对象与传感器对象
  motor.linkSensor(&sensor);
  // 供电电压设置 [V]
  driver.voltage_power_supply = 12; // 根据供电电压，修改此处voltage_power_supply的值
  driver.init();
  // 连接电机和driver对象
  motor.linkDriver(&driver);

  // 速度PI环设置

  // motor.PID_velocity.P = 0.5;
  // motor.PID_velocity.I =10.0;
  // motor.PID_velocity.D = 0.0;
  // motor.PID_velocity.output_ramp = 1000.0;
  // motor.PID_velocity.limit = 120.0;/*PID输出限幅***/
  // motor.LPF_velocity.Tf = 0.05;
  motor.PID_velocity.P = 0.05;
  motor.PID_velocity.I = 1.0;
  motor.PID_velocity.D = 0.0;
  motor.PID_velocity.output_ramp = 1000.0;
  motor.PID_velocity.limit = 120.0;/*PID输出限幅***/
  motor.LPF_velocity.Tf = 0.05;
  
  // 角度P环设置
  motor.P_angle.P = 60.0;
  motor.P_angle.I = 0.0;
  motor.P_angle.D = 0.0;
  motor.P_angle.output_ramp = 0.0;
  motor.P_angle.limit = 20.0;
  motor.LPF_angle.Tf = 0.05;

  // 最大电机限制电机
  motor.velocity_limit = 50.0;//设置最大速度限制
  motor.voltage_limit = 12.0;// 根据供电电压，修改此处voltage_limit的值
  motor.current_limit = 8;//电流极限


  //monitor相关设置
  // motor.monitor_downsample = 100;
  // motor.monitor_variables = _MON_TARGET | _MON_VEL | _MON_ANGLE | _MON_CURR_Q;


   // FOC模型选择 
  // motor.foc_modulation = FOCModulationType::SinePWM;
  motor.foc_modulation = FOCModulationType::SpaceVectorPWM;
  // 运动控制模式设置

  motor.controller = MotionControlType::velocity;
  //motor.controller = MotionControlType::angle;
  //motor.controller = MotionControlType::torque;

  Serial.begin(112500);
  motor.useMonitoring(Serial);

  // 初始化电机
  motor.init();
  // 初始化 FOC
  motor.initFOC();

  // Serial.println(motor.zero_electric_angle);
  // motor.disable();
  // while (true);

  command.add('W', doTarget, "target velocity");
   // 映射电机到commander
  command.add('M', doMotor, "motor control");

  Serial.println(F("Motor ready."));
  Serial.println(F("Set the target velocity using serial terminal:"));

}

void loop()
{

  if (TIME < TIME_MAX) /*温度低于下限工作***/
  { 
    motor.loopFOC();
    motor.move(target_velocity*2); /*65为当前减速器减速比***/
  }
  //motor.monitor();
  command.run();
}

#endif

#if 0
   
///////////////////////////////////////////////////////////////////////////
//获取当前MAC的程序

#include <WiFi.h>

void setup(){
  Serial.begin(115200);
  Serial.println();
  Serial.print("ESP Board MAC Address:  ");
  Serial.println(WiFi.macAddress());
}
 
void loop(){
Serial.println(WiFi.macAddress());
delay(1000);
}

#endif

// ///////////////////////////////////////////////////////////////////////////ss


//发送端的程序
#if 0  



#include <esp_now.h>
#include <WiFi.h>
#include <SimpleFOC.h>
#include <Arduino.h>

// 这里填写你电机驱动板打印出的MAC 地址  我是用关节电机做机械臂 所以录入了6个MAC地址 自行删减
uint8_t broadcastAddress1[] = {0xD4, 0x8A, 0xFC, 0xAA, 0x7C, 0x58}; 

uint8_t broadcastAddress2[] = {0x84, 0xCC, 0xA8, 0x0F, 0x0F, 0x00};

uint8_t broadcastAddress3[] = {0x10, 0x52, 0x1C, 0xB6, 0xD0, 0x1C};

uint8_t broadcastAddress4[] = {0x34, 0xAB, 0x95, 0x54, 0xAF, 0xE4};

uint8_t broadcastAddress5[] = {0xC4, 0xDD, 0x57, 0x8E, 0x6C, 0xF8};

uint8_t broadcastAddress6[] = {0xD4, 0x8A, 0xFC, 0xAA, 0x7C, 0x6C};


// 创建一个包含我们要发送的数据类型的结构体
typedef struct struct_message {
  char a[32];
  int b;
  float c;
  bool d;
} struct_message;

// 创建struct_message结构体类型的变量存储数据
struct_message myData1;
struct_message myData2;
struct_message myData3;
struct_message myData4;
struct_message myData5;
struct_message myData6;

// 创建esp_now_peer_info_t类型变量存储有关peer方的信息。
esp_now_peer_info_t peerInfo;

// 数据发送回调函数-此函数仅打印消息是否成功发送
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  char macStr[18];
  Serial.print("Packet to: ");
  // Copies the sender mac address to a string
  snprintf(macStr, sizeof(macStr), "%02x:%02x:%02x:%02x:%02x:%02x",
           mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
  Serial.print(macStr);
  Serial.print(" send status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}
float target_velocity1 = 0;
float target_velocity2 = 0;
float target_velocity3 = 0;
float target_velocity4 = 0;
float target_velocity5 = 0;
float target_velocity6 = 0;


// commander通信实例
Commander command = Commander(Serial); 

void doTarget1(char *cmd) { command.scalar(&target_velocity1, cmd); }
void doTarget2(char *cmd) { command.scalar(&target_velocity2, cmd); }
void doTarget3(char *cmd) { command.scalar(&target_velocity3, cmd); }
void doTarget4(char *cmd) { command.scalar(&target_velocity4, cmd); }
void doTarget5(char *cmd) { command.scalar(&target_velocity5, cmd); }
void doTarget6(char *cmd) { command.scalar(&target_velocity6, cmd); }

void task1(void *pvParameters)
{
//任务初始化程序
   while(1)
   {
   //任务的循环任务
    // strip.setLedColorData(0, m_color[1][0], m_color[1][1], m_color[1][2]); // 指定彩灯显示的颜色
    // strip.show();
     // Send message via ESP-NOW
      esp_err_t result1 = esp_now_send(broadcastAddress1, (uint8_t *) &myData1, sizeof(myData1));

      // if (result1 == ESP_OK) {
      //   Serial.println("Sent with success");
      // }
      // else {
      //   Serial.println("Error sending the data");
      // }
      delay(100);
      esp_err_t result2 = esp_now_send(broadcastAddress2, (uint8_t *) &myData2,sizeof(myData2));
      delay(100);
      esp_err_t result3 = esp_now_send(broadcastAddress3, (uint8_t *) &myData3, sizeof(myData3));
      delay(100);

      esp_err_t result4 = esp_now_send(broadcastAddress4, (uint8_t *) &myData4,sizeof(myData4));
      delay(100);

      esp_err_t result5 = esp_now_send(broadcastAddress5, (uint8_t *) &myData5, sizeof(myData5));
      delay(100);

      esp_err_t result6 = esp_now_send(broadcastAddress6, (uint8_t *) &myData6,sizeof(myData6));
      delay(100);

    vTaskDelay(1);    //任务延时调度
   }
   vTaskDelete(NULL);  //删除自身函数
}



void setup() {
  Serial.begin(115200);
  command.add('A', doTarget1, "target_velocity1");
  command.add('B', doTarget2, "target_velocity2");

  command.add('C', doTarget3, "target_velocity3");
  command.add('D', doTarget4, "target_velocity4");
  
  command.add('E', doTarget5, "target_velocity5");
  command.add('F', doTarget6, "target_velocity6");

  WiFi.mode(WIFI_STA); // 设置为WiFi站点
 
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // 注册发送消息时调用的回调函数 OnDataSent
  esp_now_register_send_cb(OnDataSent);

  xTaskCreate(task1, 		//任务函数
	            "task1",    //任务名字
	            4096,       //任务堆栈大小
		        NULL,		//传递给任务函数的参数
	            5,          //任务优先级
	            NULL);      //任务句柄

  // register peer
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  // register first peer  
  memcpy(peerInfo.peer_addr, broadcastAddress1, 6);
  if (esp_now_add_peer(&peerInfo) != ESP_OK){return;}
  
  // register second peer  
  memcpy(peerInfo.peer_addr, broadcastAddress2, 6);
  if (esp_now_add_peer(&peerInfo) != ESP_OK){return;}
  

  memcpy(peerInfo.peer_addr, broadcastAddress3, 6);
  if (esp_now_add_peer(&peerInfo) != ESP_OK){return;}

  memcpy(peerInfo.peer_addr, broadcastAddress4, 6);
  if (esp_now_add_peer(&peerInfo) != ESP_OK){return;}

  memcpy(peerInfo.peer_addr, broadcastAddress5, 6);
  if (esp_now_add_peer(&peerInfo) != ESP_OK){return;}
  
  /// register third peer
  memcpy(peerInfo.peer_addr, broadcastAddress6, 6);
  if (esp_now_add_peer(&peerInfo) != ESP_OK){return;}
  
}



void loop() {




  //  myData1.c = target_velocity1;
  // myData2.c = target_velocity2;
  // myData3.c = target_velocity3;
  // myData4.c = target_velocity4;
  // myData5.c = target_velocity5;
  // myData6.c = target_velocity6;



  myData1.c = 0;
  myData2.c = 0;
  myData3.c = 0;
  myData4.c = 0;
  myData5.c = 0;
  myData6.c = 0;


  delay(8000); 

  // myData1.c = 0.785;
  // myData2.c = 0;
  // myData3.c = -0.785;
  // myData4.c = 0.785;
  // myData5.c = 0.785;
  // myData6.c = 0.785;

  myData1.c = 0.785;
  myData2.c = 0.5;
  myData3.c = -0.785;
  // myData4.c = 0.785;
  myData5.c = -1.9;
  myData6.c = 0.785;




  delay(8000);

 

  command.run();
}



#endif