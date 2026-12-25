#include <Arduino.h>
//#include <FreeRTOS.h>
//#include <queue.h>
#include <ESP32Servo.h>
#include <math.h>

// 串口配置
#define UART0_RX_PIN 3
#define UART0_TX_PIN 1
#define UART1_RX_PIN 19
#define UART1_TX_PIN 4
#define BAUDRATE 115200
#define BUFFER_SIZE 128

// 舵机配置（根据实际连接修改引脚）
#define SERVO1_PIN 13
#define SERVO2_PIN 26
#define SERVO3_PIN 14
#define SERVO4_PIN 27

// 舵机角度限制（根据舵机规格调整）
#define MIN_ANGLE 0
#define MAX_ANGLE 180

// 数学常数
#ifndef PI
#define PI 3.14159265358979323846
#endif

// 数据队列结构体
typedef struct {
    float data[6];
    TickType_t timestamp;
} DataPacket;

// 全局变量
QueueHandle_t dataQueue;
Servo servos[4];
TaskHandle_t receiveTaskHandle = NULL;
TaskHandle_t transmitTaskHandle = NULL;
TaskHandle_t servoTaskHandle = NULL;
TaskHandle_t uart1ReceiveTaskHandle = NULL;  // 新增任务句柄

// 互斥锁保护舵机数据
SemaphoreHandle_t servoMutex;
float currentServoAngles[4] = {90.0, 90.0, 90.0, 90.0};  // 默认90度

// 接收任务函数（UART0接收）
void receiveTask(void *pvParameters) {
    char buffer[BUFFER_SIZE];
    char tempBuffer[BUFFER_SIZE];
    int index = 0;
    DataPacket packet;
    
    Serial.begin(BAUDRATE, SERIAL_8N1, UART0_RX_PIN, UART0_TX_PIN);
    
    while (1) {
        int bytesAvailable = Serial.available();
        
        if (bytesAvailable > 0) {
            char c = Serial.read();
            
            if (c == '\r') {
                continue;
            }
            
            if (c == '\n') {
                buffer[index] = '\0';
                
                strcpy(tempBuffer, buffer);
                char *token = strtok(tempBuffer, " ");
                int count = 0;
                
                while (token != NULL && count < 6) {
                    packet.data[count] = atof(token);
                    token = strtok(NULL, " ");
                    count++;
                }
                
                if (count == 6) {
                    packet.timestamp = xTaskGetTickCount();
                    
                    if (xQueueSend(dataQueue, &packet, 0) != pdTRUE) {
                        DataPacket temp;
                        xQueueReceive(dataQueue, &temp, 0);
                        xQueueSend(dataQueue, &packet, 0);
                    }
                }
                
                index = 0;
            } else if (index < BUFFER_SIZE - 1) {
                buffer[index++] = c;
            }
            
            if (bytesAvailable > 1) {
                continue;
            }
        }
        
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}

// 发送任务函数（UART1发送）
void transmitTask(void *pvParameters) {
    DataPacket packet;
    char outputA[32];
    char outputB[32];
    
    Serial1.begin(BAUDRATE, SERIAL_8N1, UART1_RX_PIN, UART1_TX_PIN);
    
    while (1) {
        if (xQueueReceive(dataQueue, &packet, pdMS_TO_TICKS(100)) == pdTRUE) {
            float radianA = packet.data[0] * PI / 180.0f;
            float radianB = packet.data[1] * PI / 180.0f;
            
            dtostrf(radianA, 1, 2, outputA);
            char finalOutputA[32];
            snprintf(finalOutputA, sizeof(finalOutputA), "A%s\r\n", outputA);
            
            dtostrf(radianB, 1, 2, outputB);
            char finalOutputB[32];
            snprintf(finalOutputB, sizeof(finalOutputB), "B%s\r\n", outputB);
            
            Serial1.print(finalOutputA);
            Serial1.print(finalOutputB);
            
            if (xSemaphoreTake(servoMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                for (int i = 0; i < 4; i++) {
                    float angle = packet.data[2 + i];
                    if (angle < MIN_ANGLE) angle = MIN_ANGLE;
                    if (angle > MAX_ANGLE) angle = MAX_ANGLE;
                    currentServoAngles[i] = angle;
                }
                xSemaphoreGive(servoMutex);
            }
        } else {
            vTaskDelay(pdMS_TO_TICKS(5));
        }
        
        static TickType_t lastHeartbeat = 0;
        TickType_t now = xTaskGetTickCount();
        if (now - lastHeartbeat > pdMS_TO_TICKS(1000)) {
            Serial1.print("SYSTEM_ALIVE\r\n");
            lastHeartbeat = now;
        }
    }
}

// 舵机控制任务函数
void servoControlTask(void *pvParameters) {
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);
    
    servos[0].setPeriodHertz(50);
    servos[0].attach(SERVO1_PIN, 500, 2400);
    
    servos[1].setPeriodHertz(50);
    servos[1].attach(SERVO2_PIN, 500, 2400);
    
    servos[2].setPeriodHertz(50);
    servos[2].attach(SERVO3_PIN, 500, 2400);
    
    servos[3].setPeriodHertz(50);
    servos[3].attach(SERVO4_PIN, 500, 2400);
    
    for (int i = 0; i < 4; i++) {
        servos[i].write(currentServoAngles[i]);
    }
    
    while (1) {
        float angles[4];
        
        if (xSemaphoreTake(servoMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
            for (int i = 0; i < 4; i++) {
                angles[i] = currentServoAngles[i];
            }
            xSemaphoreGive(servoMutex);
        }
        
        for (int i = 0; i < 4; i++) {
            servos[i].write(angles[i]);
        }
        
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

// 新增：UART1接收任务，监听TP1/TP2数据并通过UART0转发
void uart1ReceiveTask(void *pvParameters) {
    char lineBuffer[64];          // 接收一行数据
    int index = 0;
    
    // 注意：Serial1已在transmitTask中初始化，这里不再重复初始化
    // 但为了确保Serial1已经初始化，可以等待一小段时间
    vTaskDelay(pdMS_TO_TICKS(50));
    
    while (1) {
        while (Serial1.available()) {
            char c = Serial1.read();
            
            // 存储到行缓冲区
            if (index < sizeof(lineBuffer) - 1) {
                lineBuffer[index++] = c;
            } else {
                // 缓冲区溢出，重置
                index = 0;
                continue;
            }
            
            // 检测行结束
            if (c == '\n') {
                lineBuffer[index] = '\0';  // 字符串结束
                
                // 检查是否以"TP1 "或"TP2 "开头
                if (strncmp(lineBuffer, "TP1 ", 4) == 0 || strncmp(lineBuffer, "TP2 ", 4) == 0) {
                    // 原封不动通过UART0发送（包括\r\n）
                    Serial.print(lineBuffer);
                }
                
                // 重置缓冲区，准备下一行
                index = 0;
            }
        }
        
        // 短暂延时，避免任务占用过多CPU
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}

// 备用发送任务（未使用）
void transmitTaskOptimized(void *pvParameters) {
    DataPacket packet;
    char outputBuffer[64];
    
    Serial1.begin(BAUDRATE, SERIAL_8N1, UART1_RX_PIN, UART1_TX_PIN);
    
    while (1) {
        if (xQueueReceive(dataQueue, &packet, pdMS_TO_TICKS(100)) == pdTRUE) {
            float radianA = packet.data[0] * PI / 180.0f;
            float radianB = packet.data[1] * PI / 180.0f;
            
            snprintf(outputBuffer, sizeof(outputBuffer), "A%.2f\r\n", radianA);
            Serial1.print(outputBuffer);
            
            snprintf(outputBuffer, sizeof(outputBuffer), "B%.2f\r\n", radianB);
            Serial1.print(outputBuffer);
            
            if (xSemaphoreTake(servoMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                for (int i = 0; i < 4; i++) {
                    float angle = packet.data[2 + i];
                    if (angle < MIN_ANGLE) angle = MIN_ANGLE;
                    if (angle > MAX_ANGLE) angle = MAX_ANGLE;
                    currentServoAngles[i] = angle;
                }
                xSemaphoreGive(servoMutex);
            }
        } else {
            vTaskDelay(pdMS_TO_TICKS(5));
        }
    }
}

void setup() {
    // 创建互斥锁
    servoMutex = xSemaphoreCreateMutex();
    if (servoMutex == NULL) {
        while (1);
    }
    
    // 创建队列
    dataQueue = xQueueCreate(5, sizeof(DataPacket));
    if (dataQueue == NULL) {
        while (1);
    }
    
    // 任务优先级
    const int receivePriority = 2;
    const int servoPriority = 2;
    const int transmitPriority = 1;
    const int uart1ReceivePriority = 2;  // 新增任务优先级
    
    // 创建接收任务（核心1）
    xTaskCreatePinnedToCore(
        receiveTask,
        "UART0_Rx",
        4096,
        NULL,
        receivePriority,
        &receiveTaskHandle,
        1
    );
    
    // 创建舵机控制任务（核心1）
    xTaskCreatePinnedToCore(
        servoControlTask,
        "ServoCtrl",
        4096,
        NULL,
        servoPriority,
        &servoTaskHandle,
        1
    );
    
    // 创建发送任务（核心0）
    xTaskCreatePinnedToCore(
        transmitTask,
        "UART1_Tx",
        4096,
        NULL,
        transmitPriority,
        &transmitTaskHandle,
        0
    );
    
    // 新增：创建UART1接收任务（核心0）
    xTaskCreatePinnedToCore(
        uart1ReceiveTask,
        "UART1_Rx",
        2048,                       // 较小的堆栈
        NULL,
        uart1ReceivePriority,
        &uart1ReceiveTaskHandle,
        0
    );
    
    // 删除默认任务
    vTaskDelete(NULL);
}

void loop() {
    // FreeRTOS任务接管
}