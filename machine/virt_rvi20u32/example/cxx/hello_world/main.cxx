/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

extern "C" {
#include "rvbl/semihost/rvbl_semihost.h"
#define NANOPRINTF_IMPLEMENTATION
#define NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS 0
#define NANOPRINTF_USE_FIELD_WIDTH_FORMAT_SPECIFIERS 1
#define NANOPRINTF_USE_PRECISION_FORMAT_SPECIFIERS 0
#define NANOPRINTF_USE_LARGE_FORMAT_SPECIFIERS 1
#define NANOPRINTF_USE_BINARY_FORMAT_SPECIFIERS 0
#define NANOPRINTF_USE_WRITEBACK_FORMAT_SPECIFIERS 0
#define NANOPRINTF_USE_SMALL_FORMAT_SPECIFIERS 0
#define NANOPRINTF_VISIBILITY_STATIC 1
#include "nanoprintf.h"
}

#include "rvbl/machine/rvbl_machine.hpp"

static void rvbl_test_putc(int c, void *)
{
    rvbl::machine::uart_ns16550_uart_default.registers.data.store(c);
}

int main(void)
{
    const auto hart = rvbl::machine::riscv_hart_0.privileged.mhartid.load();

    rvbl_semihost_initialize();

    npf_pprintf(rvbl_test_putc, NULL, "Hello world from HART %d!", hart);

    rvbl_semihost_exit(rvbl_semihost_exit_code_success);

    return 0;
}
