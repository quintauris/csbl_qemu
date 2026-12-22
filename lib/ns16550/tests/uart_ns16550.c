/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/machine/csbl_machine.h"
#include "csbl/test/csbl_test.h"
#include "csbl/uart/csbl_uart_ns16550.h"

int main(void)
{
    const char *message = "PASS\n";

    csbl_hart_hang_if_not(0);
    csbl_test_initialize();

    csbl_uart_ns16550.init(&csbl_uart_ns16550_instance_uart_default);

    for (const char *i = message; *i != '\0'; ++i) {
        while (!csbl_uart_ns16550.tx_ready(&csbl_uart_ns16550_instance_uart_default, NULL)) {
        }
        csbl_uart_ns16550.putc(&csbl_uart_ns16550_instance_uart_default, *i, NULL);
    }

    csbl_semihost_exit(csbl_semihost_exit_code_success);

    return 0;
}
