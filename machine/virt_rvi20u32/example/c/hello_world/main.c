/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/machine/csbl_machine.h"
#include "csbl/semihost/csbl_semihost.h"
#include "csbl/uart/csbl_uart_ns16550.h"

int main(void)
{
    const char *hello = "Hello world!\n";
    const char *p = hello;

    while (CSBL_REGISTER_FIELD_READ(
               riscv_hart, privileged, &csbl_riscv_hart_instance_0, mhartid, hartid
           ) != 0) {
    }

    csbl_semihost_initialize();

    csbl_uart_ns16550.init(&csbl_uart_ns16550_instance_uart_default);

    while (*p != '\0') {
        while (!csbl_uart_ns16550.tx_ready(&csbl_uart_ns16550_instance_uart_default, NULL)) {
        }
        csbl_uart_ns16550.putc(&csbl_uart_ns16550_instance_uart_default, *p, NULL);
        ++p;
    }

    csbl_semihost_exit(csbl_semihost_exit_code_success);

    return 0;
}
