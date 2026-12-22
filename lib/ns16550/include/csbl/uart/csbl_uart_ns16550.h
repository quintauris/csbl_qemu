/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

/// = NS16550 Device Library
/// Quintauris GmbH
///
/// Implements NS16550 UART interface.

#ifndef CSBL_UART_NS_16550_H
#define CSBL_UART_NS_16550_H

/// == <csbl_uart_ns16550.h>

#include "csbl/uart/csbl_uart.h"

/// === Global `csbl_uart_ns16550`
///
/// Set of function pointers implementing access to NS16550 UART device.
extern const csbl_uart csbl_uart_ns16550;

#endif
