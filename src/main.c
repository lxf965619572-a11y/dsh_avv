int main(void) {
    heartbeat_init();
    uart_init();
    scheduler_init();
    return 0;
}
