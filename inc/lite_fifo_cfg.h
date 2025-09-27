/**
 * @file    lite_fifo_cfg.h
 * @brief   Configuration file for lightweight FIFO library.
 *
 * Contains user-adjustable macros:
 *   - FIFO size
 *   - Static vs dynamic allocation
 *   - Overwrite policy
 *   - Critical section protection method
 *
 * @author  HughWu
 * @date    2025-09-27
 * @version 1.0
 */

#ifndef __LITE_FIFO_CFG_H__
#define __LITE_FIFO_CFG_H__

/**
 * @brief Enable dynamic allocation
 *   - 0 = use user-provided static buffer
 *   - 1 = allocate buffer internally using malloc()
 */
#define LITE_FIFO_DYNAMIC_ALLOC  (0)
#if LITE_FIFO_DYNAMIC_ALLOC == 1
    #define LITE_FIFO_USER_MALLOC(s)     malloc(s)
    #define LITE_FIFO_USER_FREE(p)       free(p)
#else
    #define LITE_FIFO_USER_MALLOC(s)
    #define LITE_FIFO_USER_FREE(p)
#endif

/**
 * @brief FIFO full behavior
 *   - 0 = reject new data (put fails)
 *   - 1 = overwrite oldest data
 */
#define LITE_FIFO_OVERWRITE      (0)

/**
 * @brief Critical section method
 *   - 0 = none (not safe in interrupt/RTOS context)
 *   - 1 = RTOS taskENTER_CRITICAL/taskEXIT_CRITICAL
 *   - 2 = Disable/Enable IRQ
 */
#define LITE_FIFO_CRITICAL_METHOD (0)
#if LITE_FIFO_CRITICAL_METHOD == 1
    #define LITE_FIFO_USER_LOCK()    do{taskENTER_CRITICAL();} while(0)
    #define LITE_FIFO_USER_UNLOCK()  do{taskEXIT_CRITICAL();} while(0)
#elif LITE_FIFO_CRITICAL_METHOD == 2
    #define LITE_FIFO_USER_LOCK()    do{__disable_irq();} while(0)
    #define LITE_FIFO_USER_UNLOCK()  do{__enable_irq();} while(0)
#else
    #define LITE_FIFO_USER_LOCK()
    #define LITE_FIFO_USER_UNLOCK()
#endif

#endif // __LITE_FIFO_CFG_H__
