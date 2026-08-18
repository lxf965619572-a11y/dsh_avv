#include <stdint.h>

// 声明外部函数
void uart_send(uint8_t port, const uint8_t *data, uint16_t len);
void heartbeat_init(void);
void uart_init(void);
void scheduler_init(void);

#define HEARTBEAT_PERIOD_MS 87
#define TASK_PERIOD_MS     30

volatile uint32_t systick = 0;

void systick_handler(void) {
    systick++;
}

// 配置 SysTick 为 1ms 中断
static void sys_tick_init(void) {
    // 假设内核时钟为 72MHz，则重载值 = 72000 - 1
    uint32_t reload = 72000 - 1;
    // 通用 SysTick 配置（实际寄存器地址依赖具体平台，此处仅示意）
    // SysTick->LOAD = reload;
    // SysTick->VAL  = 0;
    // SysTick->CTRL = 0x07;  // 使能 SysTick、中断、使用内核时钟
    // 由于无法确定具体硬件，这里用注释表示初始化逻辑
    // 在实际部署时需替换为真实寄存器操作
}

// 覆盖默认的 SysTick 中断处理函数
void SysTick_Handler(void) {
    systick_handler();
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
    sys_tick_init();  // 启动 systick 中断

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
