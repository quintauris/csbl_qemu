/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/test/csbl_test.h"
#include "csbl/hardware/csbl_hardware.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/semihost/csbl_semihost.h"
#include "csbl/uart/csbl_uart_ns16550.h"

static const csbl_uart *uart = NULL;
static csbl_pointer_t instance = NULL;

static void enable_pmp(void)
{
    __asm__ volatile("csrw pmpaddr0, %0\n\t"
                     "csrw pmpaddr1, %1\n\t"
                     "csrw pmpcfg0, %2\n\t"
                     :
                     : "r"(0x80000000), "r"(0x81000000), "r"(0x0F0F)
                     :);
}

void csbl_test_initialize(void)
{
    enable_pmp();
    csbl_semihost_initialize();

    uart = &csbl_uart_ns16550;
    instance = (csbl_pointer_t)&csbl_uart_ns16550_instance_uart_default;
    uart->init(instance);
}

void csbl_test_putc(int c, void *p)
{
    (void)p;

    if (uart != NULL) {
        while (!uart->tx_ready(instance, NULL)) {
        }
        uart->putc(instance, c, NULL);
    }
}

static void csbl_test_machine_supervisor_software_interrupt_prepare(void)
{
    CSBL_REGISTER_FIELD_SET(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mie, ssie);
}

static void csbl_test_machine_supervisor_software_interrupt_trigger(void)
{
    CSBL_REGISTER_FIELD_SET(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mip, ssip);
}

static void csbl_test_machine_supervisor_software_interrupt_cleanup(void)
{
    CSBL_REGISTER_FIELD_CLEAR(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mie, ssie);
}

const csbl_test_interrupt_control csbl_test_machine_interrupt_control = {
    .can_trigger_interrupt = csbl_true,
    .interrupt_code = csbl_riscv_hart_privileged_mcause_code_values_Interrupt_SupervisorSoftware,
    .prepare_interrupt = csbl_test_machine_supervisor_software_interrupt_prepare,
    .trigger_interrupt = csbl_test_machine_supervisor_software_interrupt_trigger,
    .cleanup_interrupt = csbl_test_machine_supervisor_software_interrupt_cleanup,
};

const csbl_test_interrupt_control csbl_test_supervisor_interrupt_control = {
    .can_trigger_interrupt = csbl_false,
    .interrupt_code = 0,
    .prepare_interrupt = NULL,
    .trigger_interrupt = NULL,
    .cleanup_interrupt = NULL,
};
