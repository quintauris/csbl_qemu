/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/uart/csbl_uart.h"
#include "csbl/hardware/csbl_hardware.h"
#include "csbl/type/csbl_types.h"
#include "csbl/uart/csbl_uart_ns16550.h"

#include "csbl/machine/csbl_uart_ns16550.h"

void csbl_uart_ns16550_init(const struct csbl_uart_ns16550_t *const instance) { (void)instance; }

void csbl_uart_ns16550_putc(const struct csbl_uart_ns16550_t *const instance, const int c, void *p)
{
    (void)p;
    CSBL_REGISTER_FIELD_WRITE(uart_ns16550, registers, instance, data, data, c);
}

int csbl_uart_ns16550_getc(const struct csbl_uart_ns16550_t *const instance, void *p)
{
    (void)p;
    return CSBL_REGISTER_FIELD_READ(uart_ns16550, registers, instance, data, data);
}

csbl_bool_t csbl_uart_ns16550_rx_ready(const struct csbl_uart_ns16550_t *const instance, void *p)
{
    (void)p;
    return CSBL_REGISTER_FIELD_READ(uart_ns16550, registers, instance, line_status, data_ready);
}

csbl_bool_t csbl_uart_ns16550_tx_ready(const struct csbl_uart_ns16550_t *const *instance, void *p)
{
    (void)p;
    (void)instance;
    return csbl_true;
}

const csbl_uart csbl_uart_ns16550 = {
    .init = (csbl_uart_init)csbl_uart_ns16550_init,
    .rx_ready = (csbl_uart_rx_ready)csbl_uart_ns16550_rx_ready,
    .getc = (csbl_uart_getc)csbl_uart_ns16550_getc,
    .tx_ready = (csbl_uart_tx_ready)csbl_uart_ns16550_tx_ready,
    .putc = (csbl_uart_putc)csbl_uart_ns16550_putc,
    .write = NULL
};
