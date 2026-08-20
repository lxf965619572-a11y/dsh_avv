void uart_init(void);
void heartbeat_init(void);
void scheduler_init(void);

int main(void) {
    uart_init();
    heartbeat_init();
    scheduler_init();

    while (1) {
        /* 保持固件运行，等待心跳与任务周期遥测输出 */
    }

    return 0;
}
