int main(void) {
    uart_init();
    heartbeat_init();
    scheduler_init();
    while(1) {
        scheduler_run();
        heartbeat_run();
    }
    return 0;
}
