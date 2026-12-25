#include <lvgl.h>
#include <TFT_eSPI.h>
#include "custom/gui_guider.h"
#include "custom/custom.h"
#include "custom/events_init.h"
lv_ui guider_ui;
 
static lv_disp_draw_buf_t draw_buf;       //定义显示器变量
static lv_color_t buf[TFT_WIDTH * 10];    //定义刷新缓存
 
TFT_eSPI tft = TFT_eSPI();

int t;

String inputString = "";  // 串口接收缓冲区
bool stringComplete = false;  // 字符串接收完成标志

// 串口配置
#define UART0_RX 3    // GPIO3
#define UART0_TX 1    // GPIO1
#define UART2_RX 16    // GPIO9 (可根据需要修改)
#define UART2_TX 17   // GPIO10 (可根据需要修改)
#define BAUDRATE 115200

float tp1_value = 0.0;     // 存储TP1的数值
float tp2_value = 0.0;     // 存储TP2的数值
bool tp1_received = false; // TP1接收标志
bool tp2_received = false; // TP2接收标志
String uart1_input = "";   // 串口1接收缓冲区

char TOutput1[32];char TOutput2[32];
char TFOutput1[32];char TFOutput2[32];
 

void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
 
    tft.startWrite();                                        //使能写功能
    tft.setAddrWindow(area->x1, area->y1, w, h);             //设置填充区域
    tft.pushColors((uint16_t *)&color_p->full, w * h, true); //写入颜色缓存和缓存大小
    tft.endWrite();                                          //关闭写功能
 
    lv_disp_flush_ready(disp); //调用区域填充颜色函数
}

void my_touchpad_read( lv_indev_drv_t * indev_driver, lv_indev_data_t * data )
{
    uint16_t touchX, touchY;

    bool touched = tft.getTouch( &touchX, &touchY, 600 );

   if( !touched )
    {
        data->state = LV_INDEV_STATE_REL;
    }
    else
    {
        data->state = LV_INDEV_STATE_PR;


        data->point.x = touchX;
        data->point.y = touchY; 
        //Serial.print( "Data x " );
        //Serial.println( touchX );   
        //Serial.print( "Data y " );
        //Serial.println( touchY );
    }
}

void sendAngles() {
  // 创建格式化字符串
  char buffer[100];  // 足够大的缓冲区
  
  // 使用sprintf格式化字符串，保留2位小数
  snprintf(buffer, sizeof(buffer), 
           "%.2f %.2f %.2f %.2f %.2f %.2f\r\n",
           Angles[0], Angles[1], Angles[2],
           Angles[3], Angles[4], Angles[5]);
  
  // 通过UART1发送
  Serial2.print(buffer);
  
  // 可选：在串口监视器显示发送的内容
  //Serial.print("Sent via UART1: ");
  //Serial.print(buffer);
}

void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    
    // 如果收到回车或换行符，表示字符串结束
    if (inChar == '\n' || inChar == '\r') {
      if (inputString.length() > 0) {
        stringComplete = true;
      }
    } else {
      // 否则将字符添加到字符串
      inputString += inChar;
    }
  }
}

// 处理接收到的字符串
void processInput() {
  // 去除可能的空格和换行符
  inputString.trim();
  
  // 检查字符串是否包含足够的数据
  if (inputString.length() > 0) {
    // 使用空格分割字符串
    int index = 0;
    char *token = strtok((char *)inputString.c_str(), " ");
    
    while (token != NULL && index < 6) {
      Angles[index] = atof(token);
      index++;
      token = strtok(NULL, " ");
    }
    
    // 检查是否成功解析了6个数值
    if (index == 6) {
      sendflag = 1;  // 设置发送标志
      
      // 可选：打印接收到的数据到串口监视器
      //Serial.print("Received Angles: ");
      for (int i = 0; i < 6; i++) {
        Serial.print(Angles[i], 2);
        Serial.print(" ");
      }
      Serial.println();
    } else {
      Serial.println("Error: Invalid data format. Expected 6 float values.");
    }
  }
}

void parseTPData() {
  uart1_input.trim();
  
  // 检查是否是TP1数据
  if (uart1_input.startsWith("TP1")) {
    // 提取空格后的浮点数
    int spaceIndex = uart1_input.indexOf(' ');
    if (spaceIndex != -1) {
      String valueStr = uart1_input.substring(spaceIndex + 1);
      tp1_value = valueStr.toFloat();
      tp1_received = true;

    } else {
      Serial.println("Error: Invalid TP1 format. Expected 'TP1 <value>'");
    }
  }
  // 检查是否是TP2数据
  else if (uart1_input.startsWith("TP2")) {
    // 提取空格后的浮点数
    int spaceIndex = uart1_input.indexOf(' ');
    if (spaceIndex != -1) {
      String valueStr = uart1_input.substring(spaceIndex + 1);
      tp2_value = valueStr.toFloat();
      tp2_received = true;
      
    } else {
      Serial.println("Error: Invalid TP2 format. Expected 'TP2 <value>'");
    }
  }
  // 不是TP数据格式
  else {
    Serial.print("Warning: Unknown data format on UART1: ");
    Serial.println(uart1_input);
  }
}

void processUART2Data() {
  static bool receiving = false;
  
  while (Serial2.available()) {
    char c = (char)Serial2.read();
    
    // 检查是否是数据开始（以TP1或TP2开头）
    if (!receiving && (c == 'T' || uart1_input.length() > 0)) {
      receiving = true;
      uart1_input += c;
    } 
    // 如果正在接收，添加字符
    else if (receiving) {
      // 如果遇到回车或换行符，表示字符串结束
      if (c == '\n' || c == '\r') {
        if (uart1_input.length() > 0) {
          // 处理接收到的完整字符串
          parseTPData();
        }
        receiving = false;
        uart1_input = "";
      } else {
        uart1_input += c;
      }
    }
  }
}
 
void setup()
{
    
    tft.init();         //初始化
    uint16_t calData[5] = { 304, 3483, 335, 3538, 4 };
    tft.setTouch(calData);
    Serial.begin(BAUDRATE);
    Serial2.begin(112500, SERIAL_8N1, UART2_RX, UART2_TX);
  // 预留字符串内存空间
    inputString.reserve(100);
    //tft.setRotation(1); //屏幕旋转方向（横向）
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, TFT_WIDTH * 10);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);

    disp_drv.hor_res = TFT_WIDTH;
    disp_drv.ver_res = TFT_HEIGHT;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    disp_drv.sw_rotate = 1;
    disp_drv.rotated = LV_DISP_ROT_90;
    lv_disp_drv_register(&disp_drv);

    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init( &indev_drv );
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register( &indev_drv );

    setup_ui2(&guider_ui);
    events_init(&guider_ui);

}

void renew_showchase(void){
  
}
 
void loop()
{
    lv_timer_handler(); 
    delay(5);
    if(t <= 600){
        t += 1;
    }
    if(t==201){
		if (guider_ui.main_del == true)
			  setup_scr_main(&guider_ui);
		    lv_scr_load_anim(guider_ui.main, LV_SCR_LOAD_ANIM_OVER_TOP, 0, 0, true);
        //Serial.print("eee4");
		    guider_ui.main_del = true;
        t += 1;
        dtostrf(tp1_value, 3, 1, TOutput1);
        dtostrf(tp2_value, 3, 1, TOutput2);
        snprintf(TFOutput1, sizeof(TFOutput1), "%s", TOutput1);
        snprintf(TFOutput2, sizeof(TFOutput2), "%s", TOutput2);

        lv_label_set_text_static(guider_ui.main_label_10, TFOutput1);
        lv_label_set_text_static(guider_ui.main_label_11, TFOutput2);
    }
    if (stringComplete) {
      processInput();
      inputString = "";
      stringComplete = false;
    }
    if(sendflag==1){
      Serial.print("eee3");
      //renew_showchase();
      char finalOutput1[32];char finalOutput2[32];char finalOutput3[32];char finalOutput4[32];char finalOutput5[32];char finalOutput6[32];
      char output1[32];char output2[32];char output3[32];char output4[32];char output5[32];char output6[32];
      dtostrf(Angles[0], 3, 2, output1);
      dtostrf(Angles[1], 3, 2, output2);
      dtostrf(Angles[2], 3, 2, output3);
      dtostrf(Angles[3], 3, 2, output4);
      dtostrf(Angles[4], 3, 2, output5);
      dtostrf(Angles[5], 3, 2, output6);
      snprintf(finalOutput1, sizeof(finalOutput1), "关节1 %s", output1);
      snprintf(finalOutput2, sizeof(finalOutput2), "关节2 %s", output2);
      snprintf(finalOutput3, sizeof(finalOutput3), "关节3 %s", output3);
      snprintf(finalOutput4, sizeof(finalOutput4), "关节4 %s", output4);
      snprintf(finalOutput5, sizeof(finalOutput5), "关节5 %s", output5);
      snprintf(finalOutput6, sizeof(finalOutput6), "关节6 %s", output6);
      lv_label_set_text_static(guider_ui.main_label_1, finalOutput1);
      lv_label_set_text_static(guider_ui.main_label_2, finalOutput2);
      lv_label_set_text_static(guider_ui.main_label_3, finalOutput3);
      lv_label_set_text_static(guider_ui.main_label_4, finalOutput4);
      lv_label_set_text_static(guider_ui.main_label_5, finalOutput5);
      lv_label_set_text_static(guider_ui.main_label_6, finalOutput6);
      sendAngles();
      sendflag=0;
    }
    if (Serial2.available()) {
      processUART2Data();
    }
    if (tp1_received || tp2_received) {
      //show_tp();
      dtostrf(tp1_value, 3, 1, TOutput1);
      dtostrf(tp2_value, 3, 1, TOutput2);
      snprintf(TFOutput1, sizeof(TFOutput1), "%s", TOutput1);
      snprintf(TFOutput2, sizeof(TFOutput2), "%s", TOutput2);

      lv_label_set_text_static(guider_ui.main_label_10, TFOutput1);
      lv_label_set_text_static(guider_ui.main_label_11, TFOutput2);
      Serial2.printf(TFOutput1);
      Serial2.printf(TFOutput2);
      tp1_received = false;
      tp2_received = false;
    }
}

/*
  Sketch to generate the setup() calibration values, these are reported
  to the Serial Monitor.

  The sketch has been tested on the ESP8266 and screen with XPT2046 driver.


#include <SPI.h>
#include <TFT_eSPI.h>      // Hardware-specific library

TFT_eSPI tft = TFT_eSPI(); // Invoke custom library
void touch_calibrate()
{
  uint16_t calData[5];
  uint8_t calDataOK = 0;

  // Calibrate
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(20, 0);
  tft.setTextFont(2);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  tft.println("Touch corners as indicated");

  tft.setTextFont(1);
  tft.println();

  tft.calibrateTouch(calData, TFT_MAGENTA, TFT_BLACK, 15);

  Serial.println(); Serial.println();
  Serial.println("// Use this calibration code in setup():");
  Serial.print("  uint16_t calData[5] = ");
  Serial.print("{ ");

  for (uint8_t i = 0; i < 5; i++)
  {
    Serial.print(calData[i]);
    if (i < 4) Serial.print(", ");
  }

  Serial.println(" };");
  Serial.print("  tft.setTouch(calData);");
  Serial.println(); Serial.println();

  tft.fillScreen(TFT_BLACK);
  
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.println("Calibration complete!");
  tft.println("Calibration code sent to Serial port.");

  delay(4000);
}
//------------------------------------------------------------------------------------------

void setup() {
  // Use serial port
  Serial.begin(115200);

  // Initialise the TFT screen
  tft.init();

  // Set the rotation to the orientation you wish to use in your project before calibration
  // (the touch coordinates returned then correspond to that rotation only)
  tft.setRotation(0);

  // Calibrate the touch screen and retrieve the scaling factors
  touch_calibrate();



  // Clear the screen
  tft.fillScreen(TFT_BLACK);
  tft.drawCentreString("Touch screen to test!",tft.width()/2, tft.height()/2, 2);
}

//------------------------------------------------------------------------------------------

void loop(void) {
  uint16_t x = 0, y = 0; // To store the touch coordinates

  // Pressed will be set true is there is a valid touch on the screen
  bool pressed = tft.getTouch(&x, &y);

  // Draw a white spot at the detected coordinates
  if (pressed) {
    tft.fillCircle(x, y, 2, TFT_WHITE);
    //Serial.print("x,y = ");
    //Serial.print(x);
    //Serial.print(",");
    Serial.println(y);
  }
}

//------------------------------------------------------------------------------------------

// Code to run a screen calibration, not needed when calibration values set in setup()


*/