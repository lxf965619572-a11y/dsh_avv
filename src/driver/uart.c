#include <stdint.h>

#define UART_BAUDRATE 9600

// 假设 UART 寄存器地址
#define UART0_BASE 0x40001000
#define UART1_BASE 0x40002000

// 寄存器偏移
#define UART_SR   0x00
#define UART_DR   0x04
#define UART_BRR  0x08
#define UART_CR1  0x0C
#define UART_CR2  0x10
#define UART_CR3  0x14

// 控制寄存器位
#define UART_CR1_RE   (1 << 2)
#define UART_CR1_TE   (1 << 3)
#define UART_CR1_RXNEIE (1 << 5)
#define UART_CR1_UE   (1 << 13)

// 计算波特率分频值（假设时钟频率 8MHz）
#define CLOCK_FREQ  8000000
#define UART_DIV    (CLOCK_FREQ / UART_BAUDRATE)

// 接收缓冲区
#define RX_BUF_SIZE 128
static volatile uint8_t rx0_buf[RX_BUF_SIZE];
static volatile uint32_t rx0_head = 0;
static volatile uint32_t rx0_tail = 0;

static volatile uint8_t rx1_buf[RX_BUF_SIZE];
static volatile uint32_t rx1_head = 0;
static volatile uint32_t rx1_tail = 0;

void uart_init(void) {
    volatile uint32_t *uart0_cr1 = (uint32_t *)(UART0_BASE + UART_CR1);
    volatile uint32_t *uart0_brr = (uint32_t *)(UART0_BASE + UART_BRR);
    volatile uint32_t *uart0_cr2 = (uint32_t *)(UART0_BASE + UART_CR2);
    
    volatile uint32_t *uart1_cr1 = (uint32_t *)(UART1_BASE + UART_CR1);
    volatile uint32_t *uart1_brr = (uint32_t *)(UART1_BASE + UART_BRR);
    volatile uint32_t *uart1_cr2 = (uint32_t *)(UART1_BASE + UART_CR2);
    
    // 初始化 UART0
    *uart0_brr = UART_DIV;
    *uart0_cr2 = 0;
    *uart0_cr1 = UART_CR1_UE | UART_CR1_RE | UART_CR1_TE | UART_CR1_RXNEIE;
    
    // 初始化 UART1
    *uart1_brr = UART_DIV;
    *uart1_cr2 = 0;
    *uart1_cr1 = UART_CR1_UE | UART_CR1_RE | UART_CR1_TE | UART_CR1_RXNEIE;
}

void UART0_IRQHandler(void) {
    volatile uint32_t *uart0_sr = (uint32_t *)(UART0_BASE + UART_SR);
    volatile uint32_t *uart0_dr = (uint32_t *)(UART0_BASE + UART_DR);
    if (*uart0_sr & (1 << 5)) { // RXNE
        uint8_t data = (uint8_t)(*uart0_dr & 0xFF);
        uint32_t next_head = (rx0_head + 1) % RX_BUF_SIZE;
        if (next_head != rx0_tail) {
            rx0_buf[rx0_head] = data;
            rx0_head = next_head;
        }
    }
}

void UART1_IRQHandler(void) {
    volatile uint32_t *uart1_sr = (uint32_t *)(UART1_BASE + UART_SR);
    volatile uint32_t *uart1_dr = (uint32_t *)(UART1_BASE + UART_DR);
    if (*uart1_sr & (1 << 5)) {
        uint8_t data = (uint8_t)(*uart1_dr & 0xFF);
        uint32_t next_head = (rx1_head + 1) % RX_BUF_SIZE;
        if (next_head != rx1_tail) {
            rx1_buf[rx1_head] = data;
            rx1_head = next_head;
        }
    }
}

uint8_t uart0_read(void) {
    if (rx0_head == rx0_tail) return 0;
    uint8_t data = rx0_buf[rx0_tail];
    rx0_tail = (rx0_tail + 1) % RX_BUF_SIZE;
    return data;
}

uint8_t uart1_read(void) {
    if (rx1_head == rx1_tail) return 0;
    uint8_t data = rx1_buf[rx1_tail];
    rx1_tail = (rx1_tail + 1) % RX_BUF_SIZE;
    return data;
}
