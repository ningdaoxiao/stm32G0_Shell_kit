// -*- coding: utf-8 -*-
/**
 * @file    life.h
 * @author  Chen
 * @brief   Conway's Game of Life implementation using u8g2 on STM32
 * @version 1.0
 * @date    2025-09-29
 *
 * @note    Requires u8g2 library initialized before use.
 */

#ifndef __LIFE_H__
#define __LIFE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "u8g2.h"

// ================= 配置区 =================
#define LIFE_WIDTH      128   // 屏幕宽度
#define LIFE_HEIGHT      64   // 屏幕高度
#define LIFE_CELL_SIZE    1   // 每个细胞显示的像素大小
#define LIFE_REFRESH_MS 100   // 刷新间隔 (ms)
// ==========================================

/**
 * @brief 初始化元胞机，随机生成初始状态
 */
void life_init(void);

/**
 * @brief 更新一代状态
 */
void life_update(void);

/**
 * @brief 绘制当前状态到屏幕
 * @param u8g2 已初始化的 u8g2 对象指针
 */
void life_draw(u8g2_t *u8g2);

/**
 * @brief 自动运行（阻塞循环，每次延时 LIFE_REFRESH_MS ms）
 * @param u8g2 已初始化的 u8g2 对象指针
 */
void life_run(u8g2_t *u8g2);

#ifdef __cplusplus
}
#endif

#endif /* __LIFE_H__ */
