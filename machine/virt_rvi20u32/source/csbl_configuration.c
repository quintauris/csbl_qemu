/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/boot/csbl_boot.h"

extern csbl_pointer_t text_begin_flash, text_end_flash, text_begin_dram;
extern csbl_pointer_t rodata_begin_flash, rodata_end_flash, rodata_begin_dram;
extern csbl_pointer_t data_begin_flash, data_end_flash, data_begin_dram;
extern csbl_pointer_t bss_begin, bss_end;

__attribute__((section(".rodata.start"))) const csbl_boot_step boot_steps[] = {
    {.action = csbl_boot_action_copy,
     .parameters = {.copy = {&text_begin_flash, &text_end_flash, &text_begin_dram}}},
    {.action = csbl_boot_action_copy,
     .parameters = {.copy = {&rodata_begin_flash, &rodata_end_flash, &rodata_begin_dram}}},
    {.action = csbl_boot_action_copy,
     .parameters = {.copy = {&data_begin_flash, &data_end_flash, &data_begin_dram}}},
    {.action = csbl_boot_action_fill, .parameters = {.fill = {&bss_begin, &bss_end, 0}}},
    {.action = csbl_boot_action_finish}
};
