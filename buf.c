#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#define BUF_SIZE 128  // 缓冲区大小

typedef struct {
    uint8_t buffer[BUF_SIZE];  // 缓冲区数组
    uint16_t head;             // 写指针（下一个写入位置）
    uint16_t tail;             // 读指针（下一个读取位置）
} ring_buffer_t;

// 初始化环形缓冲区
void ring_buffer_init(ring_buffer_t *rb) {
    rb->head = 0;
    rb->tail = 0;
}


int printhello()
{
    printf("hello world\n");    
    return 0;
}


// 检查缓冲区是否为空
bool ring_buffer_is_empty(ring_buffer_t *rb) {
    return (rb->head == rb->tail);
}

// 检查缓冲区是否已满  怎么算满？ 写入的下一个位置是读指针  满了就不能写入了
bool ring_buffer_is_full(ring_buffer_t *rb) {
    return ((rb->head + 1) % BUF_SIZE) == rb->tail;
}

// 写入一个字节到缓冲区（返回是否成功）
bool ring_buffer_write(ring_buffer_t *rb, uint8_t data) {
    if (ring_buffer_is_full(rb)) {
        return false;  // 缓冲区已满，写入失败
    }

    rb->buffer[rb->head] = data;// 在当前写指针 写入数据
    rb->head = (rb->head + 1) % BUF_SIZE;  // 循环递增 因为是环形 递增 当到达末尾时回到开头（0）
    return true;
}

// 从缓冲区读取一个字节（返回是否成功）
bool ring_buffer_read(ring_buffer_t *rb, uint8_t *data) {
    if (ring_buffer_is_empty(rb)) {
        return false;  // 缓冲区为空，读取失败
    }

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % BUF_SIZE;  // 循环递增
    return true;
}

// 获取缓冲区当前数据量
uint16_t ring_buffer_available(ring_buffer_t *rb) {
    return (rb->head >= rb->tail) ? 
           (rb->head - rb->tail) : 
           (BUF_SIZE - rb->tail + rb->head);
}

int test()
{
    printf("hello world\n");
    return 0;
}

int main() {
    ring_buffer_t rb;
    ring_buffer_init(&rb);

    //读取
    for (int i = 0; i < 10; i++) {  // 故意多写2个测试溢出
        bool success = ring_buffer_read(&rb, (uint8_t)i);
        printf("Read %d: %s\n", i, success ? "OK" : "FAIL");
    }

    // 写入测试
    for (int i = 0; i < 130; i++) {  // 故意多写2个测试溢出
        bool success = ring_buffer_write(&rb, (uint8_t)i);
        printf("Write %d: %s\n", i, success ? "OK" : "FAIL");
    }
    printf("Available bytes: %u\n", ring_buffer_available(&rb));
    // 读取测试
    uint8_t data;
    while (ring_buffer_read(&rb, &data)) {
        printf("Read: %d\n", data);
    }
    test();
    printf("Available bytes: %u\n", ring_buffer_available(&rb));
    return 0;
}