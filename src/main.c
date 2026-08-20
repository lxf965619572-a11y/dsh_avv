int main(void) {
    uart_init();
    heartbeat_init();
    scheduler_init();
    return 0;
}
