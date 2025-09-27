#include <stdio.h>
#include <string.h>
#include "lite_fifo.h"
#include "lite_fifo_cfg.h"

#define FIFO_SIZE   8

static uint8_t fifo_buf[FIFO_SIZE];
static lite_fifo_t fifo;

int main(void)
{
    size_t ret;

    /* 初始化FIFO 静态方式需要先定义数组fifo_buf，动态方式传入NULL即可 */
    if (!lite_fifo_init(&fifo, fifo_buf, FIFO_SIZE)) {
        return -1;
    }

    /* 入栈 */
    uint8_t data1[] = {1,2,3,4,5};
    ret = lite_fifo_put(&fifo, data1, sizeof(data1));

    /* 出栈 */
    uint8_t tmp[16];
    memset(tmp, 0, sizeof(tmp));
    ret = lite_fifo_get(&fifo, tmp, 3);

    /* 反初始化FIFO */
    lite_fifo_deinit(&fifo);

    return 0;
}
