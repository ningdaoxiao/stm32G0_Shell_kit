// -*- coding: utf-8 -*-
/**
 * @file    drv_rtc.c
 * @author  Thonelyne
 * @brief   Implementation of the example module
 * @version 1.0.0
 * @date    2025-09-19
 *
 * @copyright
 * Copyright (c) 2025 Your Company. All rights reserved.
 */

/* -------------------------------------------------------------------------- */
/*                                  Includes                                  */
/* -------------------------------------------------------------------------- */
#include "drv_rtc.h"
#include <stdio.h>

/* -------------------------------------------------------------------------- */
/*                             Private Definitions                             */
/* -------------------------------------------------------------------------- */
#define EXAMPLE_INTERNAL_CONST   (42)

/* -------------------------------------------------------------------------- */
/*                             Private Global Vars                             */
/* -------------------------------------------------------------------------- */
static int example_internal_state = 0;

/* -------------------------------------------------------------------------- */
/*                          Private Function Prototypes                        */
/* -------------------------------------------------------------------------- */
static void example_internal_helper(void);

/* -------------------------------------------------------------------------- */
/*                           Public Function Definitions                       */
/* -------------------------------------------------------------------------- */
void example_init(void)
{
    example_internal_state = 0;
    printf("Example module initialized.\n");
}

int example_do_something(int value)
{
    example_internal_helper();
    printf("Doing something with %d\n", value);
    return 0;
}

/* -------------------------------------------------------------------------- */
/*                           Private Function Definitions                       */
/* -------------------------------------------------------------------------- */
static void example_internal_helper(void)
{
    example_internal_state++;
}
