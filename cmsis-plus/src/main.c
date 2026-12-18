/*
 * This file is part of the µOS++ distribution.
 *   (https://github.com/micro-os-plus)
 * Copyright (c) 2016-2026 Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software
 * for any purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can
 * be obtained from https://opensource.org/licenses/mit/.
 */

#include "cmsis_rv.h"

#include <cmsis-plus/rtos/os-c-api.h>
#include <cmsis-plus/diag/trace.h>

int
//os_main (int argc, char* argv[])
os_main (int argc __attribute__ ((unused)),
         char* argv[] __attribute__ ((unused)))
{
  return cmsis_rv ();
}

// extern void
// (*TST_IRQHandler) (void);

#if defined(__ARM_EABI__)

void
ARM_CMSIS_VALIDATOR_IRQHandler (void);

void
ARM_CMSIS_VALIDATOR_IRQHandler (void)
{
  if (TST_IRQHandler != NULL)
    {
      TST_IRQHandler ();
      return;
    }
  __asm__ volatile ("bkpt 0");
  for (;;)
    ;
}

#elif defined(__APPLE__) || defined(__linux__)

// The synthetic platforms have no interrupt controller; simulate the single
// interrupt used by the validator, with the same semantics as the NVIC: a
// request made while the interrupt is disabled, or while its handler is
// active, remains pending, and is served when the interrupt is enabled, or
// when the handler returns.
//
// The handler is called directly, in an interrupts critical section, and the
// context switches it requests are delayed until the section ends, after the
// handler returns. The RTOS may enable the interrupts while the handler is
// active (the message queues do so while copying the messages), so a system
// tick may request the interrupt again; the handler must not be re-entered.

// Defined by the synthetic POSIX port; not zero while in handler mode.
extern uint32_t signal_nesting;

// Accessed only in interrupts critical sections.
static bool is_irq_enabled;
static bool is_irq_pending;
static bool is_irq_active;

static void
serve_irq (void);

void
NVIC_DisableIRQ (int i);

void
NVIC_EnableIRQ (int i);

void
NVIC_SetPendingIRQ (int i);

// Must be called in an interrupts critical section.
static void
serve_irq (void)
{
  if (is_irq_active)
    {
      // Served by the loop below, after the active handler returns.
      return;
    }

  while (is_irq_enabled && is_irq_pending)
    {
      is_irq_pending = false;

      if (TST_IRQHandler != NULL)
        {
          is_irq_active = true;
          signal_nesting++;

          TST_IRQHandler ();

          signal_nesting--;
          is_irq_active = false;
        }
    }
}

void
NVIC_DisableIRQ (int i __attribute__ ((unused)))
{
  os_irq_state_t state = os_irq_critical_enter ();

  is_irq_enabled = false;

  os_irq_critical_exit (state);
}

void
NVIC_EnableIRQ (int i __attribute__ ((unused)))
{
  os_irq_state_t state = os_irq_critical_enter ();

  is_irq_enabled = true;
  serve_irq ();

  os_irq_critical_exit (state);
}

void
NVIC_SetPendingIRQ (int i __attribute__ ((unused)))
{
  os_irq_state_t state = os_irq_critical_enter ();

  is_irq_pending = true;
  serve_irq ();

  os_irq_critical_exit (state);
}

#endif
