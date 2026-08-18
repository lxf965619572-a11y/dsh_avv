#include <stdint.h>

// 假设硬件串口发送函数
void uart_send(uint8_t port, const uint8_t *data, uint16_t len);

#define HEARTBEAT_PERIOD_MS 87
#define TASK_PERIOD_MS 30

volatile uint32_t systick = 0;

void systick_handler(void) {
    systick++;
}

void heartbeat_init(void) {
    // 定时器配置
}

void uart_init(void) {
    // 串口配置
}

void scheduler_init(void) {
    // 调度器配置
}

void send_heartbeat(void) {
    uint8_t packet[4] = {0xAA, 0x55, 0x01};
    uint8_t crc = 0;
    for (int i = 0; i < 3; i++) crc ^= packet[i];
    packet[3] = crc;
    uart_send(0, packet, 4);
}

void send_task_data(void) {
    uint8_t packet[4] = {0xBB, 0x66, 0x02};
    uint8_t crc = 0;
    for (int i = 0; i < 3; i++) crc ^= packet[i];
    packet[3] = crc;
    uart_send(1, packet, 4);
}

int main(void) {
    heartbeat_init();
    uart_init();
    scheduler_init();
    uint32_t last_heartbeat = 0;
    uint32_t last_task = 0;
    while (1) {
        if (systick - last_heartbeat >= HEARTBEAT_PERIOD_MS) {
            last_heartbeat = systick;
            send_heartbeat();
        }
        if (systick - last_task >= TASK_PERIOD_MS) {
            last_task = systick;
            send_task_data();
        }
    }
    return 0;
}
