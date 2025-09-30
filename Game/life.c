// -*- coding: utf-8 -*-
/**
 * @file    life.c
 * @author  Chen
 * @brief   Conway's Game of Life implementation using u8g2 on STM32
 * @version 1.0
 * @date    2025-09-29
 */

#include "life.h"
#include "main.h"
#include <stdlib.h>
#include <stdio.h>

#define GRID_W   (LIFE_WIDTH / LIFE_CELL_SIZE)
#define GRID_H   (LIFE_HEIGHT / LIFE_CELL_SIZE)

static uint8_t grid[GRID_H][GRID_W];
static uint8_t next_grid[GRID_H][GRID_W];
extern u8g2_t u8g2;

// 初始化随机状态
void life_init(void)
{
    srand(HAL_GetTick()); // 用系统tick作为随机种子
    for (int y = 0; y < GRID_H; y++) {
        for (int x = 0; x < GRID_W; x++) {
            grid[y][x] = rand() % 2; // 随机 0/1
        }
    }
}

// 统计邻居
static int count_neighbors(int x, int y)
{
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < GRID_W && ny >= 0 && ny < GRID_H) {
                count += grid[ny][nx];
            }
        }
    }
    return count;
}

// 更新状态
void life_update(void)
{
    for (int y = 0; y < GRID_H; y++) {
        for (int x = 0; x < GRID_W; x++) {
            int neighbors = count_neighbors(x, y);
            if (grid[y][x]) {
                next_grid[y][x] = (neighbors == 2 || neighbors == 3);
            } else {
                next_grid[y][x] = (neighbors == 3);
            }
        }
    }

    // 拷贝
    for (int y = 0; y < GRID_H; y++) {
        for (int x = 0; x < GRID_W; x++) {
            grid[y][x] = next_grid[y][x];
        }
    }
}

// 绘制
void life_draw(u8g2_t *u8g2)
{
    u8g2_ClearBuffer(u8g2);
    for (int y = 0; y < GRID_H; y++) {
        for (int x = 0; x < GRID_W; x++) {
            if (grid[y][x]) {
                u8g2_DrawBox(u8g2, x * LIFE_CELL_SIZE, y * LIFE_CELL_SIZE,
                             LIFE_CELL_SIZE, LIFE_CELL_SIZE);
            }
        }
    }
    u8g2_SendBuffer(u8g2);
}

// 自动运行
void life_run(u8g2_t *u8g2)
{
    life_init();
    while (1) {
        life_update();
        life_draw(u8g2);
        HAL_Delay(LIFE_REFRESH_MS);
    }
}
